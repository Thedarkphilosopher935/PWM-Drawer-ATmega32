# PWM Drawer: ATmega32 PWM analyser with a graphic LCD

A mini oscilloscope for PWM signals. It measures the **frequency, period and duty cycle** of the
signal on PD6 (ICP1) and draws the waveform on a 128 × 64 KS0108 graphic LCD.
Final project of the AMIT D111 Embedded Systems course, built and simulated in Proteus 8.

**Author:** Ahmed Fadi · **Report:** [`docs/PWM_Drawer_Report_Ahmed_Fadi.pdf`](docs/PWM_Drawer_Report_Ahmed_Fadi.pdf)

## Features
- Timer1 input capture time-stamps every edge at 62.5 ns; an overflow counter extends it to 32 bits
- Period, high time, frequency and duty cycle from three edges, integer arithmetic only (no floats, no printf)
- Internal test source: Timer0 fast PWM on PB3, 7.8125 kHz, duty stepping 10-90 % every 2 s
- **HOLD** button freezes the screen; **SOURCE** button switches between the internal and an external generator
- No edge for 1.31 s shows a DC level; periods under 20 µs (above 50 kHz) show OVER RANGE
- Layered firmware: APP / HAL / MCAL / LIB, register-level drivers, no `avr/io.h`

## Repository layout
```
PWM_drawer.atsln                 Microchip (Atmel) Studio 7 solution
PWM_drawer.pdsprj                Proteus 8 design
PWM_drawer/
  src/                           firmware source: APP, HAL, MCAL, LIB, REGS (25 files)
  Debug/PWM_drawer.hex           compiled firmware (the Proteus design loads this exact path)
docs/                            report (PDF) and presentation
```

## Run it
1. Open `PWM_drawer.pdsprj` in Proteus 8. The ATmega32 loads `PWM_drawer/Debug/PWM_drawer.hex` (16 MHz). Press Play.
2. Internal source (default): the screen shows `F:7.81kHz`, `T:128.0us`, label `INT`, and the duty stepping 10-90 %.
3. **PD2 (HOLD):** freezes the display; the PC7 LED lights.
4. **PD3 (SOURCE):** switches to `EXT` and releases PB3. Close SW1 and set the Proteus signal generator (unipolar, 5 V).

To rebuild: open `PWM_drawer.atsln` in Microchip Studio 7 and press F7 (ATmega32, `F_CPU=16000000UL`, `-Os`,
AVR 8-bit GNU toolchain 3.6.2 / GCC 5.4.0).

## Pin map
| Function | Pin |
|---|---|
| Signal in (Timer1 capture, ICP1) | PD6 |
| Internal test PWM (OC0) | PB3, wired to the signal net |
| HOLD button (INT0), SOURCE button (INT1) | PD2, PD3 (to GND, pull-ups) |
| GLCD data D0-D7 | PA0-PA7 |
| GLCD CS1, CS2, RS, RW, E, RST | PC0, PC1, PC2, PC3, PC4, PC5 |
| LEDs: source / hold | PC6 / PC7 |

## Firmware size (Studio build)
Flash 4,578 B of 32 KB (14.0 %) · static RAM 603 B of 2 KB (29.4 %).

## Results
Measured by running the compiled binary in the simavr AVR simulator (details in report section 4).

| Input | Displayed |
|---|---|
| 1 Hz, 50 % | 1.0 / 0.9 Hz, 50 %, 1.0 s |
| 490 Hz, 50 % | 490.0 Hz, 50 %, 2.0 ms |
| 10 kHz, 50 % | 10.00 / 9.99 kHz, 50 %, 100.0 µs |
| 52 kHz | OVER RANGE |
| DC high | 0.0 Hz, 100 % |

Frequency, period and duty cycle read correctly from 1 Hz to 50 kHz, and duty cycle from 1 % to 99 % at 1 kHz.
Where the last digit alternates, both values are listed (the display truncates).

## Known limits
- Pulses shorter than about 8.4 µs (high) or 5.1 µs (low) are missed, because the capture ISR needs that
  long to re-arm. A 60 kHz input reads 30 kHz instead of OVER RANGE.
- The last digit is truncated, so a 1 Hz input can read 0.9 Hz.
- A phase longer than 1.31 s is shown as DC.
- Frequencies below 1 kHz are shown in Hz, above in kHz.

## Future work
Re-arm the capture edge at the top of the ISR and flag missed edges, round and average several periods,
move the font to PROGMEM. On a real board, disable the JTAG fuse (PC2-PC5 are JTAG pins) and read the
KS0108 busy flag.
