#include "../../LIB/CONFIG.h"
#include <util/delay.h>
#include "../../MCAL/DIO/DIO.h"
#include "GLCD_config.h"
#include "GLCD.h"

static u8 curX, curPage;

static const char FONT_MAP[] = " .:%-0123456789ACDEFGHILNORTVWXkmsuz";
static const u8 FONT[][5] = {
    {0x00,0x00,0x00,0x00,0x00}, {0x00,0x60,0x60,0x00,0x00}, {0x00,0x36,0x36,0x00,0x00},
    {0x23,0x13,0x08,0x64,0x62}, {0x08,0x08,0x08,0x08,0x08},
    {0x3E,0x51,0x49,0x45,0x3E}, {0x00,0x42,0x7F,0x40,0x00}, {0x42,0x61,0x51,0x49,0x46},
    {0x21,0x41,0x45,0x4B,0x31}, {0x18,0x14,0x12,0x7F,0x10}, {0x27,0x45,0x45,0x45,0x39},
    {0x3C,0x4A,0x49,0x49,0x30}, {0x01,0x71,0x09,0x05,0x03}, {0x36,0x49,0x49,0x49,0x36},
    {0x06,0x49,0x49,0x29,0x1E},
    {0x7E,0x11,0x11,0x11,0x7E}, /* A */ {0x3E,0x41,0x41,0x41,0x22}, /* C */
    {0x7F,0x41,0x41,0x22,0x1C}, /* D */ {0x7F,0x49,0x49,0x49,0x41}, /* E */
    {0x7F,0x09,0x09,0x09,0x01}, /* F */ {0x3E,0x41,0x49,0x49,0x7A}, /* G */
    {0x7F,0x08,0x08,0x08,0x7F}, /* H */ {0x00,0x41,0x7F,0x41,0x00}, /* I */
    {0x7F,0x40,0x40,0x40,0x40}, /* L */ {0x7F,0x04,0x08,0x10,0x7F}, /* N */
    {0x3E,0x41,0x41,0x41,0x3E}, /* O */ {0x7F,0x09,0x19,0x29,0x46}, /* R */
    {0x01,0x01,0x7F,0x01,0x01}, /* T */ {0x1F,0x20,0x40,0x20,0x1F}, /* V */
    {0x3F,0x40,0x38,0x40,0x3F}, /* W */ {0x63,0x14,0x08,0x14,0x63}, /* X */
    {0x7F,0x10,0x28,0x44,0x00}, /* k */ {0x7C,0x04,0x18,0x04,0x78}, /* m */
    {0x48,0x54,0x54,0x54,0x20}, /* s */ {0x3C,0x40,0x40,0x20,0x7C}, /* u */
    {0x44,0x64,0x54,0x4C,0x44}  /* z */
};

static void pulse(void)
{
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_E, HIGH);
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_E, LOW);
}
static void select_half(u8 right)
{
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_CS1, right ? HIGH : LOW);
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_CS2, right ? LOW  : HIGH);
}
static void cmd(u8 c)
{
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_RS, LOW);
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_RW, LOW);
    DIO_write_port(GLCD_DATA_PORT, c);
    pulse();
}
static void dat(u8 d)
{
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_RS, HIGH);
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_RW, LOW);
    DIO_write_port(GLCD_DATA_PORT, d);
    pulse();
}

void GLCD_goto(u8 x, u8 page)
{
    curX = x; curPage = page;
    select_half(x >= 64);
    cmd(0xB8 | (page & 7));
    cmd(0x40 | (x & 63));
}
void GLCD_put(u8 b)
{
    if (curX >= 128) return;
    if (curX == 64) {                       /* crossed into the right half */
        select_half(1);
        cmd(0xB8 | (curPage & 7));
        cmd(0x40);
    }
    dat(b);
    curX++;
}
void GLCD_init(void)
{
    DIO_set_port_dir(GLCD_DATA_PORT, OUTPUT);
    for (u8 p = GLCD_CS1; p <= GLCD_RST; p++) DIO_set_pin_dir(GLCD_CTRL_PORT, p, OUTPUT);
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_RW, LOW);
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_RST, LOW);
    _delay_ms(5);
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_RST, HIGH);
    _delay_ms(5);
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_CS1, HIGH);   /* both halves */
    DIO_write_pin(GLCD_CTRL_PORT, GLCD_CS2, HIGH);
    cmd(0x3F);                                       /* display on   */
    cmd(0xC0);                                       /* start line 0 */
    GLCD_clear();
}
void GLCD_clear(void)
{
    for (u8 p = 0; p < 8; p++) { GLCD_goto(0, p); for (u8 i = 0; i < 128; i++) GLCD_put(0); }
}
void GLCD_draw_page(u8 page, const u8 *buf)
{
    GLCD_goto(0, page);
    for (u8 i = 0; i < 128; i++) GLCD_put(buf[i]);
}
static void draw_char(char c)
{
    u8 idx = 0;                                       /* unknown char -> blank */
    for (u8 i = 0; FONT_MAP[i]; i++) if (FONT_MAP[i] == c) { idx = i; break; }
    for (u8 i = 0; i < 5; i++) GLCD_put(FONT[idx][i]);
    GLCD_put(0);
}
void GLCD_print(u8 x, u8 page, const char *s, u8 field)
{
    u8 n = 0;
    GLCD_goto(x, page);
    while (*s) { draw_char(*s++); n++; }
    while (n < field) { draw_char(' '); n++; }
}

