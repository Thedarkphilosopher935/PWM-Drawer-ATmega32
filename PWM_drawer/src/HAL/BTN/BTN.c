#include "../../MCAL/DIO/DIO.h"
#include "BTN.h"
void BTN_init(void)
{
    DIO_set_pin_dir(DIO_PORTD, DIO_PIN2, INPUT); DIO_write_pin(DIO_PORTD, DIO_PIN2, HIGH);
    DIO_set_pin_dir(DIO_PORTD, DIO_PIN3, INPUT); DIO_write_pin(DIO_PORTD, DIO_PIN3, HIGH);
}
