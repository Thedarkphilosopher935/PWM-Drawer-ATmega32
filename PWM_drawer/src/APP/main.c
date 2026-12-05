/**
 * @file    main.c
 * @brief   PWM Drawer: mini oscilloscope for PWM signals (ATmega32, 16 MHz, 128x64 KS0108 GLCD)
 *
 * Measures frequency, duty cycle and period of the signal on PD6 (ICP1) and draws the
 * waveform. Source: internal Timer0 PWM on PB3 (wired to PD6) or an external generator.
 *   PD2 (INT0) = HOLD   freeze the display
 *   PD3 (INT1) = SOURCE internal <-> external
 */
#include "../LIB/CONFIG.h"
#include "PWM_ANALYSER.h"

int main(void)
{
    APP_init();
    while (1) {
        APP_process();
    }
    return 0;
}
