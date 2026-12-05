#ifndef GLCD_CONFIG_H_
#define GLCD_CONFIG_H_
#include "../../MCAL/DIO/DIO.h"
#define GLCD_DATA_PORT DIO_PORTA
#define GLCD_CTRL_PORT DIO_PORTC
#define GLCD_CS1 DIO_PIN0   /* Proteus AMPIRE128X64: CS1 high + CS2 low = RIGHT half   */
#define GLCD_CS2 DIO_PIN1   /*                       CS1 low + CS2 high = LEFT half    */
#define GLCD_RS  DIO_PIN2
#define GLCD_RW  DIO_PIN3
#define GLCD_E   DIO_PIN4
#define GLCD_RST DIO_PIN5
/* If the two halves of the screen appear swapped, swap the two defines above. */
#endif
