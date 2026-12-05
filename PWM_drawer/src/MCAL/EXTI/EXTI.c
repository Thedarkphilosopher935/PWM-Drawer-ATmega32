#include "../../REGS/REGS.h"
#include "../../LIB/ISR.h"
#include "../TIMER1/TIMER1.h"
#include "EXTI.h"

#define DEBOUNCE_TICKS 50u

static void (*cb0)(void), (*cb1)(void);
static u16 last0, last1;

void EXTI_init(u8 line, void (*cb)(void))
{
    if (line == EXTI_LINE0) {
        cb0 = cb;
        MCUCR = (MCUCR & ~((1 << ISC01) | (1 << ISC00))) | (1 << ISC01);   /* falling */
        GICR |= (1 << INT0_BIT);
    } else {
        cb1 = cb;
        MCUCR = (MCUCR & ~((1 << ISC11) | (1 << ISC10))) | (1 << ISC11);
        GICR |= (1 << INT1_BIT);
    }
}

static u8 accept(u16 *last)
{
    u16 now = TIMER1_get_tick();
    if ((u16)(now - *last) < DEBOUNCE_TICKS) return 0;
    *last = now;
    return 1;
}
ISR(VEC_INT0) { if (cb0 && accept(&last0)) cb0(); }
ISR(VEC_INT1) { if (cb1 && accept(&last1)) cb1(); }
