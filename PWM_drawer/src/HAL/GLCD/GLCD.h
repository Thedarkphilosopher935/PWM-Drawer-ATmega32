#ifndef GLCD_H_
#define GLCD_H_
#include "../../LIB/STD_TYPE.h"
void GLCD_init(void);
void GLCD_clear(void);
void GLCD_goto(u8 x, u8 page);                         /* x 0..127, page 0..7           */
void GLCD_put(u8 column_byte);                         /* writes one 8-pixel column      */
void GLCD_print(u8 x, u8 page, const char *s, u8 field_chars);  /* pads with blanks      */
void GLCD_draw_page(u8 page, const u8 *buf128);        /* raw 128-column page           */
#endif
