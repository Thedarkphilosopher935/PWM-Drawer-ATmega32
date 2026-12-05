#include "../../REGS/REGS.h"
#include "../../LIB/BIT_MATH.h"
#include "DIO.h"

static volatile u8 * const PORT_R[4] = { &PORTA, &PORTB, &PORTC, &PORTD };
static volatile u8 * const DDR_R[4]  = { &DDRA,  &DDRB,  &DDRC,  &DDRD  };
static volatile u8 * const PIN_R[4]  = { &PINA,  &PINB,  &PINC,  &PIND  };

void DIO_set_pin_dir(u8 port, u8 pin, u8 dir)
{
    if (dir == OUTPUT) SET_BIT(*DDR_R[port], pin); else CLR_BIT(*DDR_R[port], pin);
}
void DIO_write_pin(u8 port, u8 pin, u8 val)
{
    if (val) SET_BIT(*PORT_R[port], pin); else CLR_BIT(*PORT_R[port], pin);
}
u8 DIO_read_pin(u8 port, u8 pin)
{
    return (u8)GET_BIT(*PIN_R[port], pin);
}
void DIO_set_port_dir(u8 port, u8 dir)
{
    *DDR_R[port] = (dir == OUTPUT) ? 0xFF : 0x00;
}
void DIO_write_port(u8 port, u8 val)
{
    *PORT_R[port] = val;
}
