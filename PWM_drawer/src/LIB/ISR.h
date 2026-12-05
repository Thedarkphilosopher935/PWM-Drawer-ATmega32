#ifndef ISR_H_
#define ISR_H_
/* ATmega32 vector numbers (reset = 0) */
#define VEC_INT0        1
#define VEC_INT1        2
#define VEC_TIMER1_CAPT 6
#define VEC_TIMER1_OVF  9

#define ISR_FN(n) void __vector_##n(void) __attribute__((signal, used, externally_visible)); \
                  void __vector_##n(void)
#define ISR(n) ISR_FN(n)

#define sei() __asm__ __volatile__("sei" ::: "memory")
#define cli() __asm__ __volatile__("cli" ::: "memory")
#endif
