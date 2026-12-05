#ifndef TIMER1_H_
#define TIMER1_H_
#include "../../LIB/STD_TYPE.h"
/* Timer1 normal mode, prescaler /1 (62.5 ns tick @16 MHz). Overflow ISR extends the
 * 16-bit counter to 32 bits, so periods up to ~268 s can be timed.                  */
void TIMER1_init(void);
void TIMER1_icu_reset(void);                        /* forget partial measurement */
u8   TIMER1_icu_get(u32 *period, u32 *high);        /* atomic; 1 = new result     */
u16  TIMER1_get_tick(void);                         /* overflow count, 4.096 ms   */
u16  TIMER1_ticks_since_edge(void);                 /* overflows since last edge  */
#endif
