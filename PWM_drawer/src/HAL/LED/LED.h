#ifndef LED_H_
#define LED_H_
#include "../../LIB/STD_TYPE.h"
#define LED_SRC  0   /* PC6: on = internal source */
#define LED_HOLD 1   /* PC7: on = display frozen  */
void LED_init(void);
void LED_set(u8 led, u8 on);
#endif
