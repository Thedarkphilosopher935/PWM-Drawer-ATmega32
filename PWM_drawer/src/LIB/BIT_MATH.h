#ifndef BIT_MATH_H_
#define BIT_MATH_H_
#define SET_BIT(R,B) ((R) |=  (1U << (B)))
#define CLR_BIT(R,B) ((R) &= ~(1U << (B)))
#define TOG_BIT(R,B) ((R) ^=  (1U << (B)))
#define GET_BIT(R,B) (((R) >> (B)) & 1U)
#endif
