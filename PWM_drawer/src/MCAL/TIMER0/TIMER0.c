#include "../../REGS/REGS.h"
#include "TIMER0.h"

/* Fast PWM non-inverting: high time = (OCR0 + 1) / 256 */
static u8 duty_to_ocr(u8 duty)
{
    u16 t = ((u16)duty * 256U) / 100U;
    return (u8)(t ? t - 1U : 0U);
}
void TIMER0_pwm_set_duty(u8 duty_pct) { OCR0 = duty_to_ocr(duty_pct); }
void TIMER0_pwm_start(u8 duty_pct)
{
    OCR0  = duty_to_ocr(duty_pct);
    TCCR0 = (1 << WGM00) | (1 << WGM01) | (1 << COM01) | (1 << CS01);
}
void TIMER0_pwm_stop(void) { TCCR0 = 0; }
