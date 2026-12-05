#ifndef EXTI_H_
#define EXTI_H_
#include "../../LIB/STD_TYPE.h"
#define EXTI_LINE0 0   /* PD2 */
#define EXTI_LINE1 1   /* PD3 */
/* Falling-edge interrupt; the callback runs in ISR context, presses closer than
 * ~205 ms apart (50 Timer1 ticks) are ignored (debounce).                         */
void EXTI_init(u8 line, void (*cb)(void));
#endif
