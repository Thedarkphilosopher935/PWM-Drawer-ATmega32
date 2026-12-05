#include "../../REGS/REGS.h"
#include "../../LIB/ISR.h"
#include "TIMER1.h"

static volatile u16 g_ovf;          /* overflow counter (free running)            */
static volatile u16 g_sinceEdge;    /* overflows since last capture (saturating)  */
static volatile u32 g_period, g_high;
static volatile u8  g_new;
static u32 tRise, tFall;            /* only touched inside the capture ISR        */
static u8  haveRise, haveFall;

void TIMER1_init(void)
{
    TCCR1A = 0;
    TCCR1B = (1 << ICES1) | (1 << CS10);              /* rising edge first, /1 */
    TIFR   = (1 << ICF1) | (1 << TOV1);               /* clear stale flags     */
    TIMSK |= (1 << TICIE1) | (1 << TOIE1);
}

void TIMER1_icu_reset(void)
{
    u8 s = SREG; cli();
    haveRise = 0; haveFall = 0; g_new = 0; g_sinceEdge = 0;
    TCCR1B |= (1 << ICES1);
    TIFR = (1 << ICF1);
    SREG = s;
}

u8 TIMER1_icu_get(u32 *period, u32 *high)
{
    u8 s = SREG, n; cli();
    n = g_new;
    if (n) { *period = g_period; *high = g_high; g_new = 0; }
    SREG = s;
    return n;
}

u16 TIMER1_get_tick(void)
{
    u8 s = SREG; u16 v; cli(); v = g_ovf; SREG = s; return v;
}

u16 TIMER1_ticks_since_edge(void)
{
    u8 s = SREG; u16 v; cli(); v = g_sinceEdge; SREG = s; return v;
}

ISR(VEC_TIMER1_OVF)
{
    g_ovf++;
    if (g_sinceEdge != 0xFFFF) g_sinceEdge++;
}

ISR(VEC_TIMER1_CAPT)
{
    u16 icr = ICR1;
    u16 hi  = g_ovf;
    /* overflow happened but its ISR has not run yet: capture belongs to the new lap */
    if ((TIFR & (1 << TOV1)) && icr < 0x8000U) hi++;
    u32 ts = ((u32)hi << 16) | icr;

    g_sinceEdge = 0;
    if (TCCR1B & (1 << ICES1)) {                      /* rising edge */
        if (haveRise && haveFall) {
            g_period = ts - tRise;
            g_high   = tFall - tRise;
            g_new    = 1;
        }
        tRise = ts; haveRise = 1; haveFall = 0;
        TCCR1B &= ~(1 << ICES1);                      /* next: falling */
    } else {                                          /* falling edge */
        if (haveRise) { tFall = ts; haveFall = 1; }
        TCCR1B |= (1 << ICES1);                       /* next: rising  */
    }
    TIFR = (1 << ICF1);                               /* clear spurious flag from edge change */
}
