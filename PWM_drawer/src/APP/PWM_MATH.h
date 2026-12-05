#ifndef PWM_MATH_H_
#define PWM_MATH_H_
#include "../LIB/STD_TYPE.h"

/* All times are Timer1 ticks (1 tick = 1/F_CPU = 62.5 ns at 16 MHz). */
u8   PWM_duty_pct(u32 high, u32 period);      /* rounded, 0..100            */
u32  PWM_freq_x10(u32 period);                /* frequency in 0.1 Hz units  */
void PWM_fmt_freq(char *dst, u32 f10);        /* "7.81kHz", "123.4Hz"       */
void PWM_fmt_period(char *dst, u32 period);   /* "128.0us", "1.0ms", "1.0s" */
void PWM_fmt_duty(char *dst, u8 duty);        /* "50%"                      */

#endif
