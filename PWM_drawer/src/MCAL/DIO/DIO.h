#ifndef DIO_H_
#define DIO_H_
#include "../../LIB/STD_TYPE.h"

#define DIO_PORTA 0
#define DIO_PORTB 1
#define DIO_PORTC 2
#define DIO_PORTD 3
#define DIO_PIN0 0
#define DIO_PIN1 1
#define DIO_PIN2 2
#define DIO_PIN3 3
#define DIO_PIN4 4
#define DIO_PIN5 5
#define DIO_PIN6 6
#define DIO_PIN7 7
#define INPUT  0
#define OUTPUT 1
#define LOW    0
#define HIGH   1

void DIO_set_pin_dir(u8 port, u8 pin, u8 dir);
void DIO_write_pin(u8 port, u8 pin, u8 val);   /* on an input pin: HIGH = pull-up */
u8   DIO_read_pin(u8 port, u8 pin);
void DIO_set_port_dir(u8 port, u8 dir);        /* OUTPUT = all 8 pins */
void DIO_write_port(u8 port, u8 val);
#endif
