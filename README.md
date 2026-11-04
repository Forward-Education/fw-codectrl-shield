# CodeCTRL shield firmware

Firmware for the STM32F030C6 on Forward Education's **CodeCTRL**, the MakeCode Arcade
display shield for the micro:bit V2. The micro:bit runs the student's program; this
firmware drives the 320x240 ILI9341 screen over an 8-bit parallel bus, reads the buttons,
and talks to the micro:bit over SPI using the Arcade smart shield protocol (Jacdac over SPI).

This is Forward Education's fork of Microsoft's
[pxt-arcade-smart-shield](https://github.com/microsoft/pxt-arcade-smart-shield)
reference firmware. The V1 changes come from Joe Finney's plasma firmware in
[plasma-controller](https://github.com/Forward-Education/plasma-controller).

## Boards

| Target | Board | Hardware repo | Buttons |
|---|---|---|---|
| `codectrl-v2` | CodeCTRL V2 (KiCad, 2026) | [hw-codectrlv2](https://github.com/Forward-Education/hw-codectrlv2) | D-pad, A, B and Start as carbon-pill pads to GND |
| `codectrl-v2-test` | CodeCTRL V2, bring-up only | same | none: shows vertical stripes on the screen and stops |
| `codectrl-v1` | CodeCTRL V1, "InkSmith Plasma V1.2" | [plasma-controller](https://github.com/Forward-Education/plasma-controller) | Analog joystick on PA3/PA4, A, B, Menu |
| `f030`, `g030`, `g031` | Microsoft reference designs (upstream) | | |

**Do not put V1 firmware on a V2 board.** The screen works, but the buttons move: V1 reads
PF0 and PF1 as A and B (on V2 they are Up and Left), and its joystick inputs on PA3/PA4 are
not connected on V2, so they float and produce phantom direction presses.

## Pin map

Both CodeCTRL boards use the reference `PROTO_V2` layout, with these differences:

| Signal | Reference `PROTO_V2` | CodeCTRL V1 | CodeCTRL V2 |
|---|---|---|---|
| Display DC | PA4 | PB4 | PB4 |
| FLOW (to micro:bit P8) | PA3 | PB3 | PB3 |
| Left | PB5 | PA3 joystick | PF1 |
| Up | PB3 | PA4 joystick | PF0 |
| Right | PB4 | PA3 joystick | PC15 |
| Down | PB6 | PA4 joystick | PC14 |
| A | PF0 | PF0 | PF6 |
| B | PF1 | PF1 | PF7 |
| Menu | PB7 | PB7 | PB15 |

Unchanged from the reference: LCD data PA0 to PA2 and PA8 to PA12, RD PB11, WR PA15,
CS PB10, backlight PB0 (PWM), reset PB1, SPI from the micro:bit on PA5/PA6/PA7
(P13/P14/P15), debug pins LOG0 to LOG2 on PB12 to PB14. The micro:bit's P16 drives the
STM32's NRST.

## Building

You need `arm-none-eabi-gcc` (tested with 10-2020-q4-major), GNU Make and OpenOCD 0.12.

```bash
git clone --recursive https://github.com/Forward-Education/fw-codectrl-shield.git
cd fw-codectrl-shield
make TARGET=codectrl-v2
```

The output is `built/<target>/binary.hex` (and `binary.elf`). The first `make` creates
`Makefile.user` from `sample-Makefile.user`; you can set your default `TARGET` there.

Flash usage is about 8.4 KB of the F030C6's 32 KB, and RAM about 3.9 KB of 4 KB, so there
is little room for new RAM buffers.

## Flashing

The CodeCTRL targets use an **ST-LINK** (V2 or V3) through the 5-pad ISP1 footprint
(1 = 3.3 V, 2 = SWDIO, 3 = GND, 4 = SWCLK, 5 = NRST), with connect under reset:

```bash
make TARGET=codectrl-v2 run
```

To use another probe, set `OPENOCD` in `Makefile.user` (CMSIS-DAP and Black Magic Probe
examples are in `sample-Makefile.user`).

Flash with **no micro:bit in the socket**: the micro:bit's P16 is wired to the STM32's
reset and can hold it in reset.

## First power-up on a new board

1. Flash `codectrl-v2-test`. The screen should show vertical colour stripes. If it stays
   white or black, check the LCD is an ILI9341 strapped for 8-bit parallel, and the FPC
   is seated.
2. Flash `codectrl-v2`, plug in a micro:bit V2 running a MakeCode Arcade game, and power
   the shield. The game should start within a few seconds.
3. If the picture is upside down, change `DISPLAY_CFG0` in `src/ili9341.c`
   (`0x08` = connector on the right of the screen, `0xC8` = on the left).

The full test procedure for built boards is in hw-codectrlv2 under `docs/`.

## Changes from upstream

All CodeCTRL changes are behind `CODECTRL_V1` and `CODECTRL_V2`, so the upstream targets
build as before:

- pin overrides for display DC, FLOW and the buttons (`src/ili9341.c`, `src/jdspi.c`,
  `src/jdcontrols.c`); PF6 and PF7 added to `src/pinnames.h`
- V1 only: the analog joystick read (`adc_init`, `adc_read` in `src/adc.c`,
  `pin_setup_analog_in` in `src/pins.c`)
- functions that run from RAM go in a `.ramtext` section, which the CodeCTRL linker
  scripts copy into RAM with `.data` (from the V1 firmware)
- `SHOW_TEST_SCREEN` build switch for the stripe test (`src/main.c`)
- CodeCTRL targets in `targets/codectrl-*` (same F030 startup and linker files as `f030`,
  plus the `.ramtext` section)

The V1 target builds from the same source as the plasma-controller firmware and produces
the same set of functions. Its hex is not byte-identical to the shipped V1 file because of
the compiler version (V1 was built with GCC 10.3).

## Upstream

Pull Microsoft's changes with:

```bash
git fetch upstream
git merge upstream/master
```

Microsoft's original notes, the Arcade shield spec and the reference schematic are at
[microsoft/pxt-arcade-smart-shield](https://github.com/microsoft/pxt-arcade-smart-shield) and
[pxt-arcade-hardware-designs](https://github.com/microsoft/pxt-arcade-hardware-designs/tree/master/microbit-shield#smart-shield).

## License and notices

MIT, as upstream (see [LICENSE](LICENSE)). Copyright (c) Microsoft Corporation for the
original code.

Microsoft, Windows, Microsoft Azure and/or other Microsoft products and services referenced
in the documentation may be either trademarks or registered trademarks of Microsoft in the
United States and/or other countries. The licenses for this project do not grant you rights
to use any Microsoft names, logos, or trademarks. Microsoft's general trademark guidelines
can be found at http://go.microsoft.com/fwlink/?LinkID=254653.
