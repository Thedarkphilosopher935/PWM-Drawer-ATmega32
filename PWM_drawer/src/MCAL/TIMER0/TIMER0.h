#ifndef TIMER0_H_
#define TIMER0_H_
#include "../../LIB/STD_TYPE.h"
/* Fast PWM on OC0 (PB3), prescaler /8 -> 16 MHz/8/256 = 7.8125 kHz (T = 128 us) */
void TIMER0_pwm_start(u8 duty_pct);   /* duty 1..99 */
void TIMER0_pwm_set_duty(u8 duty_pct);
void TIMER0_pwm_stop(void);           /* OC0 disconnected */
#endif
