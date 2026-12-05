#ifndef REGS_H
#define REGS_H
#include <stdint.h>

/* GPIO: output latch, direction, input */
#define PORTA (*(volatile uint8_t *)0x3B)
#define DDRA  (*(volatile uint8_t *)0x3A)
#define PINA  (*(volatile uint8_t *)0x39)
#define PORTB (*(volatile uint8_t *)0x38)
#define DDRB  (*(volatile uint8_t *)0x37)
#define PINB  (*(volatile uint8_t *)0x36)
#define PORTC (*(volatile uint8_t *)0x35)
#define DDRC  (*(volatile uint8_t *)0x34)
#define PINC  (*(volatile uint8_t *)0x33)
#define PORTD (*(volatile uint8_t *)0x32)
#define DDRD  (*(volatile uint8_t *)0x31)
#define PIND  (*(volatile uint8_t *)0x30)

/* CPU / interrupts */
#define SREG   (*(volatile uint8_t  *)0x5F)
#define GICR   (*(volatile uint8_t  *)0x5B)
#define MCUCR  (*(volatile uint8_t  *)0x55)
#define TIMSK  (*(volatile uint8_t  *)0x59)
#define TIFR   (*(volatile uint8_t  *)0x58)

/* Timer0 */
#define TCCR0  (*(volatile uint8_t  *)0x53)
#define OCR0   (*(volatile uint8_t  *)0x5C)

/* Timer1 */
#define TCCR1A (*(volatile uint8_t  *)0x4F)
#define TCCR1B (*(volatile uint8_t  *)0x4E)
#define ICR1   (*(volatile uint16_t *)0x46)

/* bit positions */
#define CS10   0
#define CS01   1
#define WGM01  3
#define COM01  5
#define WGM00  6
#define ICES1  6
#define TOV1   2
#define ICF1   5
#define TOIE1  2
#define TICIE1 5
#define ISC00  0
#define ISC01  1
#define ISC10  2
#define ISC11  3
#define INT1_BIT 7
#define INT0_BIT 6
#endif
