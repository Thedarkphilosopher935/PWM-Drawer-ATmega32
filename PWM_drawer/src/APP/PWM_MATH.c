#include "../LIB/CONFIG.h"
#include "PWM_MATH.h"

static char *put_u(char *d, u32 v)
{
    char t[10];
    u8 n = 0;
    do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (n) *d++ = t[--n];
    return d;
}

static char *put_s(char *d, const char *s)
{
    while (*s) *d++ = *s++;
    return d;
}

u8 PWM_duty_pct(u32 high, u32 period)
{
    u32 d = (high * 100UL + period / 2UL) / period;
    return (u8)(d > 100UL ? 100UL : d);
}

u32 PWM_freq_x10(u32 period)
{
    return (F_CPU * 10UL) / period;
}

void PWM_fmt_freq(char *dst, u32 f10)
{
    char *p = dst;
    if (f10 < 10000UL) {                          /* below 1000.0 Hz: one decimal */
        p = put_u(p, f10 / 10);
        *p++ = '.';
        p = put_u(p, f10 % 10);
        p = put_s(p, "Hz");
    } else {                                      /* kHz with two decimals */
        u32 k = f10 / 100UL;                      /* kHz x 100 */
        p = put_u(p, k / 100);
        *p++ = '.';
        *p++ = (char)('0' + (k % 100) / 10);
        *p++ = (char)('0' + k % 10);
        p = put_s(p, "kHz");
    }
    *p = 0;
}

void PWM_fmt_period(char *dst, u32 period)
{
    char *p = dst;
    u32 t = (period * 5UL) / 8UL;                 /* 0.1 us units (1 tick = 0.625) */
    if (t < 10000UL) {                            /* below 1 ms */
        p = put_u(p, t / 10);
        *p++ = '.';
        p = put_u(p, t % 10);
        p = put_s(p, "us");
    } else if (t < 10000000UL) {                  /* below 1 s */
        p = put_u(p, t / 10000UL);
        *p++ = '.';
        p = put_u(p, (t / 1000UL) % 10);
        p = put_s(p, "ms");
    } else {
        p = put_u(p, t / 10000000UL);
        *p++ = '.';
        p = put_u(p, (t / 1000000UL) % 10);
        p = put_s(p, "s");
    }
    *p = 0;
}

void PWM_fmt_duty(char *dst, u8 duty)
{
    char *p = put_u(dst, duty);
    *p++ = '%';
    *p = 0;
}
