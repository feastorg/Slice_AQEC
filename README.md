# Aqua Electrical Conductivity Sensor (AQEC)

AQEC measures the electrical conductivity of water, for aquaponics and
hydroponics experiments, with a conductivity cell on a BNC
jack (J2). A CD4060 oscillator and divider (U3) makes a square wave that
U2A (TL074) scales and drives into the cell. U2B, a transimpedance
amplifier, turns the cell current into a voltage, and a precision
full-wave rectifier (U2C, U2D) gives a DC level on the Nano's A0. A
TPS60400 charge pump (U4) makes the -5 V rail.

**Board:** S, 70 × 100 mm · **MCU:** Arduino Nano, socketed ·
**Generation:** G3 · details in [`slice.yaml`](slice.yaml)

**Site:** [schematic, board renders, fab outputs and case](https://feastorg.github.io/hardware/Slice_AQEC/)

## Connections

| Ref | Label on the board | What it carries |
| --- | --- | --- |
| J2 | none (BNC jack) | Conductivity cell: centre pin is the excitation output (CT_EXC_OUT), the outer contact the sense input (CT_SENS_IN) |

On the schematic the BNC's outer contact is the sense input, not ground;
only its two mounting posts are on GND.

## Nano pin map

| Pin | Net | Purpose |
| --- | --- | --- |
| D2 | ESTOP | E-stop input, LOW = stop: bus pin 6 through R13 (1k), R14 (100k) to GND |
| D3 | INT | slot bus INT |
| D4 | SYNC | slot bus SYNC |
| D5 | LED | status LED D1 (WS2812B-4020) |
| A0 | EC_IN | rectified conductivity signal |
| A4 / A5 | I2C_DAT / I2C_CLK | slot bus I2C |

## Status

- Built: not yet built. The silkscreen title reads
  "BREAD Slice / Aqua Electrical / Conductivity Sensor / SLC_AQEC / G3 r1 12-2026".
- Assembly: snap the JLC panel's rails off and sand the edge before soldering the
  hand parts; a break-off tab sits partly in front of D1.
- Tested: no bench records. The front end has a SPICE check (see Use).
- Known issues: [#8](https://github.com/feastorg/Slice_AQEC/issues/8)
  (core v1 follow-ups) and [#2](https://github.com/feastorg/Slice_AQEC/issues/2)
  (the -5V vias are out of the pads; its SPICE check is still to be rerun).

## Use

**Cell constant.** JP1 and JP2 are solder jumpers, open as supplied.
Close one of them to give U2B its feedback resistor:

| Jumper | Feedback | Cell (schematic label) |
| --- | --- | --- |
| JP2 | R4, 820 Ω | K = 1 |
| JP1 | R3, 8.2 kΩ | K = 10 |

With JP2 closed, A0 reads about 160.8 / R volts for a cell resistance of
R ohms: 0.161 V at 1 kΩ and 1.61 V at 100 Ω. JP1 gives the same curve at
ten times the resistance. These figures come from the SPICE check in
`hardware/sim/` (`expect.toml`); run `python3 hardware/sim/check.py` from
the repo root with `kicad-cli` and `ngspice` on PATH.

Firmware: none yet. Firmware for this board must read the e-stop (D2)
with no internal pull-up, as [Slice firmware](https://github.com/feastorg/bread-infra/blob/main/spec/slice/firmware.md#e-stop-polarity)
requires of a G3 board.

---

<div align="center">
  <p>
    <img src="https://img.shields.io/badge/Developed_by-UWO--FAST--et--al-orange" alt="Developed by UWO-FAST et al.">
    <img src="https://img.shields.io/badge/Powered_by-Open_Source-blue" alt="Powered by Open Source">
  </p>
</div>
