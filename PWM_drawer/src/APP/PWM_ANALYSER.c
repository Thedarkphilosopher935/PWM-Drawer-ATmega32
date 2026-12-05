#include "../LIB/CONFIG.h"
#include "../LIB/STD_TYPE.h"
#include "../LIB/ISR.h"
#include "../MCAL/DIO/DIO.h"
#include "../MCAL/TIMER0/TIMER0.h"
#include "../MCAL/TIMER1/TIMER1.h"
#include "../MCAL/EXTI/EXTI.h"
#include "../HAL/GLCD/GLCD.h"
#include "../HAL/LED/LED.h"
#include "../HAL/BTN/BTN.h"
#include "PWM_MATH.h"
#include "PWM_ANALYSER.h"

/* ---- tunables ------------------------------------------------------------ */
#define SRC_INT           0
#define SRC_EXT           1
#define STEP_TICKS        488u      /* internal duty step every ~2 s (488 x 4.096 ms) */
#define NO_SIGNAL_TICKS   320u      /* no edge for ~1.3 s -> treat as DC level        */
#define MIN_PERIOD_TICKS  320UL     /* 320 x 62.5 ns = 20 us -> 50 kHz upper limit    */
#define WAVE_W            40        /* pixels per drawn period (about 3 cycles)       */
#define WAVE_PAGE         3         /* waveform occupies pages 3 and 4                */
#define Y_HIGH            2
#define Y_LOW             13

/* display modes (what is currently shown) */
enum { M_NONE = 0, M_MEAS, M_DC_HIGH, M_DC_LOW, M_OVER };

static u8  src = SRC_INT;
static u8  hold = 0;
static u8  intDuty = 50;
static u16 lastStep = 0;

static u8  lastMode = 0xFF;                 /* 0xFF forces a full redraw   */
static u8  lastDuty = 0xFF;
static u32 lastF10  = 0xFFFFFFFFUL;

static volatile u8 evHold, evSrc;           /* set by button ISRs          */
static u8 wbuf[2][128];                     /* waveform band (2 pages)     */

/* ---- button callbacks (ISR context: only set flags) ------------------------ */
static void on_hold(void) { evHold = 1; }
static void on_src(void)  { evSrc = 1; }

/* ---- screen helpers -------------------------------------------------------- */
static void draw_status(void)
{
    GLCD_print(78, 1, src == SRC_INT ? "INT" : "EXT", 4);
    GLCD_print(104, 1, hold ? "HOLD" : "", 4);
}

static void show(const char *f, const char *d, const char *t)
{
    GLCD_print(12, 0, f, 10);
    GLCD_print(90, 0, d, 6);
    GLCD_print(12, 1, t, 10);
}

static void wave_clear(void)
{
    for (u8 i = 0; i < 128; i++) { wbuf[0][i] = 0; wbuf[1][i] = 0; }
}
static void wpx(u8 x, u8 y) { wbuf[y >> 3][x] |= (u8)(1u << (y & 7)); }

/* flat: 0 = square wave with the given duty, 1 = DC high, 2 = DC low, 3 = blank */
static void wave_render(u8 duty, u8 flat)
{
    wave_clear();
    if (flat == 1 || flat == 2) {
        for (u8 x = 0; x < 128; x++) wpx(x, flat == 1 ? Y_HIGH : Y_LOW);
    } else if (flat == 0) {
        u8 hw = (u8)(((u16)duty * WAVE_W + 50u) / 100u);
        if (hw < 1) hw = 1;                             /* always show both levels */
        if (hw > WAVE_W - 1) hw = WAVE_W - 1;
        u8 prev = 1;                                    /* wave starts high        */
        for (u8 x = 0; x < 128; x++) {
            u8 hi = ((x % WAVE_W) < hw);
            wpx(x, hi ? Y_HIGH : Y_LOW);
            if (x && hi != prev)
                for (u8 y = Y_HIGH; y <= Y_LOW; y++) wpx(x, y);   /* vertical edge */
            prev = hi;
        }
    }
    GLCD_draw_page(WAVE_PAGE,     wbuf[0]);
    GLCD_draw_page(WAVE_PAGE + 1, wbuf[1]);
}

/* ---- input source ---------------------------------------------------------- */
static void apply_source(void)
{
    if (src == SRC_INT) {
        DIO_set_pin_dir(DIO_PORTB, DIO_PIN3, OUTPUT);
        TIMER0_pwm_start(intDuty);
        lastStep = TIMER1_get_tick();
    } else {
        TIMER0_pwm_stop();
        DIO_write_pin(DIO_PORTB, DIO_PIN3, LOW);
        DIO_set_pin_dir(DIO_PORTB, DIO_PIN3, INPUT);   /* release the SIG net */
    }
    LED_set(LED_SRC, src == SRC_INT);
    TIMER1_icu_reset();
    lastMode = 0xFF;
}

/* ---- measurement results --------------------------------------------------- */
static void on_measurement(u32 period, u32 high)
{
    char f[12], t[12], d[8];

    if (period < MIN_PERIOD_TICKS) {
        if (lastMode != M_OVER) {
            show("OVER RANGE", "--", "--");
            wave_render(0, 3);
            lastMode = M_OVER;
        }
        return;
    }
    u32 f10  = PWM_freq_x10(period);
    u8  duty = PWM_duty_pct(high, period);
    if (lastMode == M_MEAS && f10 == lastF10 && duty == lastDuty) return;  /* redraw only on change */

    PWM_fmt_freq(f, f10);
    PWM_fmt_period(t, period);
    PWM_fmt_duty(d, duty);
    show(f, d, t);
    wave_render(duty, 0);
    lastMode = M_MEAS; lastF10 = f10; lastDuty = duty;
}

static void on_no_signal(void)
{
    u8 level = DIO_read_pin(DIO_PORTD, DIO_PIN6);
    u8 mode  = level ? M_DC_HIGH : M_DC_LOW;
    if (lastMode == mode) return;
    show("0.0Hz", level ? "100%" : "0%", "--");
    wave_render(0, level ? 1 : 2);
    lastMode = mode;
}

/* ---- public ----------------------------------------------------------------- */
void APP_init(void)
{
    LED_init();
    BTN_init();
    GLCD_init();
    DIO_set_pin_dir(DIO_PORTD, DIO_PIN6, INPUT);          /* ICP1 */

    GLCD_print(0, 0, "F:", 2);
    GLCD_print(78, 0, "D:", 2);
    GLCD_print(0, 1, "T:", 2);

    TIMER1_init();
    EXTI_init(EXTI_LINE0, on_hold);
    EXTI_init(EXTI_LINE1, on_src);
    apply_source();
    draw_status();
    sei();
}

void APP_process(void)
{
    u32 period, high;

    if (evHold) { evHold = 0; hold ^= 1; LED_set(LED_HOLD, hold); draw_status(); }
    if (evSrc)  { evSrc  = 0; src  ^= 1; apply_source();           draw_status(); }

    if (src == SRC_INT && (u16)(TIMER1_get_tick() - lastStep) >= STEP_TICKS) {
        lastStep = TIMER1_get_tick();
        intDuty += 10;
        if (intDuty > 90) intDuty = 10;
        TIMER0_pwm_set_duty(intDuty);
    }

    if (TIMER1_icu_get(&period, &high)) {
        if (!hold) on_measurement(period, high);          /* HOLD discards new data */
    } else if (!hold && TIMER1_ticks_since_edge() >= NO_SIGNAL_TICKS) {
        on_no_signal();
    }
}
