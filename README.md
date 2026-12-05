# PWM Drawer: ATmega32 PWM analyser with graphical LCD

AMIT Embedded Systems final project (solo): a mini oscilloscope that measures the
frequency, duty cycle and period of a PWM signal and draws its waveform on a
128x64 KS0108 GLCD. Simulated in Proteus 8.

**Author:** Ahmed Fadi

## Features
- Timer1 input capture (PD6/ICP1) with overflow counting: 1 Hz to about 50 kHz
- Internal Timer0 PWM source (PB3) or external generator (SOURCE button)
- HOLD button freezes the display; DC / no-signal detection; debounced buttons
- Layered MCAL / HAL / APP code

## Open and run
1. Open `PWM_drawer.atsln` in Microchip Studio, build with F7 (ATmega32, F_CPU=16000000UL).
2. Open `PWM_drawer.pdsprj` in Proteus 8 and load `release/PWM_drawer.hex` into U1 (16 MHz).

## Wiring
GLCD data PA0-PA7; control PC0-PC5 (CS1, CS2, RS, RW, E, RST); signal in PD6;
PB3 to PD6 for the internal source; HOLD on PD2, SOURCE on PD3; LEDs on PC6 / PC7.

Report: `docs/PWM_Drawer_Report_Ahmed_Fadi.pdf`
