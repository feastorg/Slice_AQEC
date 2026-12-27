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
| J2 | EC PROBE (BNC jack) | Conductivity cell: centre pin is the excitation output (CT_EXC_OUT), the outer contact the sense input (CT_SENS_IN) |

On the schematic the BNC's outer contact is the sense input, not ground;
only its two mounting posts are on GND. So J2 is not like the BNC jacks of the
other water slices:

- Plug in nothing but a two-electrode conductivity cell. A pH, ORP or oxygen
  probe would be driven with ±0.2 V.
- Never connect a voltage to J2. The centre pin is U2A's output with no series
  resistor, so 12 V there reaches the +5 V rail through the chip.
- Keep the shell off ground and off every other slice's BNC shell.

**Probes in one tank.** The probe input is not isolated. Do not share a tank with
an earthed pump or heater unless the Loaf's supply floats and no USB cable is
connected. The excitation runs whenever the board has power, and no Nano pin
stops it: power AQEC off while another slice reads pH or ORP in the same water.
With a grounded probe beside it, AQEC itself can read about 5 % low (an estimate).

Put at most one sensor without isolation in a tank. AQPH, AQOR, AQEC, AQDO and any
grounded-junction thermocouple share the Loaf's ground. For the others use
Slice_ACAR_S2L, Slice_ACAR_L2L or Slice_AOEM, which isolate each probe, and
thermocouples with insulated junctions.

## Nano pin map

| Pin | Net | Purpose |
| --- | --- | --- |
| D2 | ESTOP | E-stop input, LOW = stop: bus pin 6, R13 (1k), R14 (100k) to GND, through the buffer U5 |
| D3 | INT | slot bus INT |
| D4 | SYNC | slot bus SYNC |
| D5 | LED | status LED D1 (WS2812B-4020) |
| A0 | EC_IN | rectified conductivity signal |
| A4 / A5 | I2C_DAT / I2C_CLK | slot bus I2C |

## Status

- Built: not yet built. The silkscreen title reads
  "BREAD Slice / Aqua Electrical / Conductivity Sensor / SLC_AQEC / G3 r1 12-2026".
- Soldered by hand: the Nano (A1), the WS2812B-4020 (D1), the bus socket (J1) and the
  BNC jack (J2).
- Assembly: snap the JLC panel's rails off and sand the edge before soldering the
  hand parts; a break-off tab sits partly in front of D1.
- Tested: no bench records. The front end has a SPICE check (see Use).
- Known issues: [#8](https://github.com/feastorg/Slice_AQEC/issues/8)
  (core v1 follow-ups).

## Use

**Range.** JP1 and JP2 are solder jumpers, open as supplied. **Until one is closed,
U2B has no feedback and A0 means nothing.** The jumper sets the range, and any
cell works with either:

| Jumper | Feedback | A0 per mS/cm | Top with K = 1 | Top with K = 10 |
| --- | --- | --- | --- | --- |
| JP1 | R3, 8.2 kΩ | 1.61 V / K | 2 mS/cm | 20 mS/cm |
| JP2 | R4, 820 Ω | 0.161 V / K | 20 mS/cm | 200 mS/cm |

The tops are at about 3.2 V on A0. JP2 with a K = 1 cell gives 33 ADC counts per
mS/cm, or 0.03 mS/cm a count. For a cell resistance of R ohms, A0 is 160.8 / R
volts with JP2 and ten times that with JP1.

**0 V is not proof of pure water.** With no probe, or a broken wire, A0 also reads
0 V.

**Calibration.** The op-amps' offsets move A0 by an estimated 10 to 20 mV, up or
down. Calibrate with two conductivity standards inside the range and fit a line
through them. A dry cell does not give the zero: a negative offset reads 0 counts,
the same as none. Conductivity rises about 2 % per °C and this board does not
measure temperature: take it from another sensor and correct for it. The ADC count
does not depend on the 5 V rail, since the excitation and the ADC's reference both
follow it.

**Reading A0.** Wait 10 ms after a change, then average at least 16 readings spread
over 5 ms or more.

**Excitation.** U3 makes a square wave of about 1.3 kHz (R2, C5; ±15 % from part
to part, which hardly moves the reading up to 10 mS/cm), ±0.196 V at the cell. R12 and C16
average A0 over 1 ms. Bare metal or graphite electrodes work; platinised ones
are better at the top of the range. Simulated errors with 10 µF of electrode
capacitance, an assumption for about 1 cm² of bare metal:

| K = 1 cell | 28 Hz | 500 Hz | 1.3 kHz |
| --- | --- | --- | --- |
| 0.1 mS/cm | 0 % | 0 % | 0 % |
| 1 mS/cm | -20 % | 0 % | 0 % |
| 10 mS/cm | -89 % | -7 % | -1.4 % |
| 20 mS/cm | -94 % | -27 % | -9 % |

Up to 1 nF of cable, about 10 m, settles in 10 µs with C21 across U2B. Cable adds
to a low reading: +1 % at 0.1 mS/cm for 3 m.

**USB.** The 5 V buck starts at about 7.6 V on the bus (8.1 V at most) and stops at
about 6.7 V (7.4 V at most), so it stays off while only USB feeds the Slice. USB still puts
about 4 V on the bus of an unpowered Loaf: do not plug USB into a Slice there. Unplug it
before you switch the Loaf off: other Slices may lack this protection.

The A0 figures come from the SPICE check in
`hardware/sim/` (`expect.toml`); run `python3 hardware/sim/check.py` from
the repo root with `kicad-cli` and `ngspice` on PATH.

Firmware: only a bench test sketch, a PlatformIO project in `firmware/`. Once a
second it prints the raw A0 counts and the e-stop input on serial, for the steps of
[`docs/testing.md`](docs/testing.md). It computes no conductivity and has not run on hardware.

**D2 is the stack's e-stop.** Never make it an output and never switch its pull-up on:
U5 keeps such a sketch from holding the other Slices at run, but this Slice would no
longer see a stop. Do not run example sketches that use pins 2 to 5: D3, D4 and D5 are
INT, SYNC and the status LED.
([Slice firmware](https://github.com/feastorg/bread-infra/blob/main/spec/slice/firmware.md#e-stop-input))

---

<div align="center">
  <p>
    <img src="https://img.shields.io/badge/Developed_by-UWO--FAST--et--al-orange" alt="Developed by UWO-FAST et al.">
    <img src="https://img.shields.io/badge/Powered_by-Open_Source-blue" alt="Powered by Open Source">
  </p>
</div>
