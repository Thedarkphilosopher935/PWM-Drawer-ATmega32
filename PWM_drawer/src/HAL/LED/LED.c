#include "../../MCAL/DIO/DIO.h"
#include "LED.h"
static const u8 pins[2] = { DIO_PIN6, DIO_PIN7 };
void LED_init(void)
{
    for (u8 i = 0; i < 2; i++) { DIO_set_pin_dir(DIO_PORTC, pins[i], OUTPUT); DIO_write_pin(DIO_PORTC, pins[i], LOW); }
}
void LED_set(u8 led, u8 on) { DIO_write_pin(DIO_PORTC, pins[led], on ? HIGH : LOW); }
