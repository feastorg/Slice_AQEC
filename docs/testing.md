---
title: "Testing"
description: "First power-up and results."
---

# Testing

The board is not built, so nothing has been measured. Values marked "calculated" are mine. If a step
fails, switch off, do what it says, and repeat it before you go on. The simulation of the front end:
[README](../README.md#use).

- **You need** a Nano with the test sketch; a bench supply for 12 V with a current limit and an output
  switch; a meter; an oscilloscope; four plug wires for the bus socket J1; 1 kΩ on two clip leads, the
  **stop lead**; solder and an iron for JP2; a BNC lead with two clips; 100 Ω and another 1 kΩ, both 1 %;
  and for the last section a conductivity cell with a BNC plug, K = 1, a conductivity standard of 12.88
  mS/cm in a beaker, and a thermometer.
- **The test sketch** is in `firmware/`. Load it with the Nano on the desk, from the repo's root:
  `pio run -d firmware -t upload`, then `pio device monitor -d firmware`, 115200 baud. It takes no
  commands. Once a second it prints a line such as `A0:329 D2:0`: one raw reading of A0 in ADC counts, not
  averaged, and the Nano's D2, where 0 is stop. On the desk both inputs are open, so any values are right
  there. On the board D1 is blue for a second after a reset, then red while the Nano's D2 is 0 and green
  while it is 1. **Without the stop lead `D2:0` and red are right.** Opening the monitor usually resets
  the Nano. It has not run on a board.
- **What can hurt.** This board has no dangerous voltage and no hot part. The board itself can be
  destroyed: nothing protects U1 against reversed polarity, and 12 V on a signal pin destroys the Nano.
  Plug wires into J1 only with everything off.
- **The cell goes on last,** in a beaker. No step here puts it in a tank, least of all in one with fish:
  the input is not isolated, and the board drives the water with ±0.2 V as long as it has power.
- **"Switch off"** means: take the USB cable out, switch the 12 V off, and wait until +5V reads under 0.5
  V. **If something smokes or gets hot: the 12 V first, at the supply's output switch, then USB.**
- **Where to clip.** Ground is the end of C16 nearer the board's title, "A0" its other end. On the bench,
  a plug wire in J1 pin 5 ("GND") is the ground to clip to, for the oscilloscope and the meter's black
  lead. **J2's shell is not ground here:** the oscilloscope's ground never goes on it. An earthed
  oscilloscope or a PC earths the board, which is harmless until a cell stands in earthed water. "+12V" is
  the bare pad of D5, which is not fitted, nearer the bus socket J1, "+5V" the Nano's 5V pin (with the
  Nano out: the 4th hole from the end away from "USB", on the side away from the bus socket), "−5V" the
  end of C14 nearer the board's title.

## Before power

1. **Look.** Lay the board on something that does not conduct, with the Nano out and J2 empty. D5, C19 and
   C20 stay empty. Close JP2 with solder, for 0 to 20 mS/cm with a K = 1 cell. JP1 stays open: with
   neither closed A0 means nothing.
2. **Measure,** meter on ohms. A climbing reading can take a minute.

   | Red lead | Black lead | Good | If not |
   | --- | --- | --- | --- |
   | +12V | GND | climbs above 10 kΩ | near 0: a short, or C1 |
   | +5V (socket, 5V) | GND | climbs above 1 kΩ | near 0: a short near U1, L1 or D1 |
   | GND | −5V | climbs above 1 kΩ | near 0: a short near U4, C8 or C13 |
   | U1 pin 1 (back, at `*`), on the pin itself | +5V | under 1 Ω | open: solder it. Without it +5V follows the 12 V and destroys D1 and U2 to U4 |
   | J2's shell | GND | above 1 kΩ | near 0: solder between the shell's pin and ground |
   | J2's centre | J2's shell | above 1 kΩ | near 0: a short at J2 |
   | the end of R4 nearer JP2 | J2's shell | under 1 Ω | JP2 is not closed |
   | the end of R3 nearer JP1 | J2's shell | about 9 kΩ | near 0: JP1 is closed too |

## First power

A plug wire from the supply's minus in J1 pin 1 ("GND", at the end toward the gear logo), one from its
plus in J1 pin 2 ("12V"), **limit 0.2 A**. Check the polarity at the wire ends with the meter first. Pin
3, beside the plus, is the bus clock SCL: 12 V must not touch it. Use the output switch, not a live plug.
J2 empty.

3. Nano out. Set 6 V and switch on: +5V stays near 0 V. Raise it slowly to 12 V: +5V comes at 7.1 to 8.1 V
   and reads 4.95 to 5.10 V, −5V reads −4.6 to −5.1 V (calculated), and under 0.05 A flows. Lower the
   supply: +5V goes at 6.1 to 7.4 V.
   - +5V above 5.2 V: the 12 V off at once, then check U1's pin 1. From 5.1 to 5.2 V: write it down and go
     on. Supply at its limit: back to step 2.
   - +5V missing, or at other voltages: check R15, R16, U1 and L1. −5V missing: U4 and C15.

## USB and 12 V together

4. Switch off and put the Nano in, its USB socket over the word "USB". No Loaf, limit 0.3 A. USB in, 12 V
   off: +5V reads 4.3 to 4.9 V (calculated), and +12V about 4 V, or less with the supply connected. D1 is
   blue for a second, then red: the stop line is open.
   - +5V outside 4 to 5.3 V: USB out, back to step 2. D1 dark: check D1, and that the sketch runs.
5. Oscilloscope on +5V, single shot, trigger at 5.3 V. Switch the 12 V on with USB in: the peak stays
   under 5.5 V, and +5V then reads 4.95 to 5.10 V. This once: normally the 12 V comes first. Switch the 12
   V off, wait 10 s, and repeat with the trigger halfway between the two readings of +5V: it must fire, or
   the first result proves nothing.
   - Above 5.5 V: check R15 and R16, and until then never have USB and 12 V on together.

## The front end, without a cell

From here on: 12 V on first, then USB. J2's centre is an output with nothing to limit it, and J2's shell
is an input: neither may touch ground, +5V or 12 V.

6. **The drive.** J2 empty, oscilloscope tip on the end of R11 nearer J2, the same net as J2's centre, its
   ground on GND, not on the shell: a square wave of 0.36 to 0.41 V peak to peak around 0 V, 1.1 to 1.5
   kHz (calculated). It never stops while the board has power.
   - Nothing: check U3, R2, C5 and −5V. Right shape, wrong height: check R10 and R11. Then take the
     oscilloscope off.
7. **J2 empty.** Meter on A0 and GND: between −25 and +25 mV, and the sketch prints `A0:0` to `A0:5`. So 0
   is not a proof of pure water.
   - Outside: check JP2 and U2.
8. **Resistors for water.** The BNC lead in J2, its clips on a resistor. 100 Ω: A0 reads 1.45 to 1.70 V.
   Switch off before you change the resistor. 1 kΩ: 0.13 to 0.19 V (both calculated, the op-amps' offsets
   included). Write the first down as **A**. The sketch prints 1023 × A0 / (+5V) after `A0:`, with A0 and
   +5V as the meter reads them. It does not average, and a little of the square wave is left on A0, so
   single lines scatter, at 100 Ω by up to 4 counts either way (calculated). Take the middle of ten lines:
   it is within 5 counts.
   - 0 V with both: check the lead, its clips and J2's joints. Above 4 V with both: JP2 or R4 is open. 0.5
     to 0.9 V at 100 Ω but 1 kΩ right: D4 is turned round. About half with both: check D2, D3 and R5 to
     R9. Right at A0 but the counts are wrong: the Nano's seat, or its A0.
   - Only if you will use JP1: switch off, open JP2, close JP1, and 1 kΩ gives 1.45 to 1.70 V. Then switch
     off, open JP1 and close JP2 again.
   - The lines scatter by 8 counts or more either way: check −5V, then C16 and its joints.

## E-stop

This Slice goes on driving the cell with ±0.2 V in a stop, which is harmless. It must read the line.

9. Nothing in J1 pin 6 ("ESTOP"): the sketch prints `D2:0`, which is stop, and D1 is red. Switch off, put
   the third plug wire in pin 6, clip the stop lead's 1 kΩ from it to the Nano's 5V pin, and check that it
   touches nothing else. Never leave the 1 kΩ out. Switch on: the wire reads about 4.9 V, the sketch
   prints `D2:1`, and D1 is green.
   - Always `D2:0`: check R13, R17 and U5. Always `D2:1`: check R14 and U5. In both cases switch off and
     take the stop lead and its wire off before you go on.
10. **On a Loaf** with its e-stop wired and no other Slice in it. Switch off and take all plug wires out
    of J1. The BNC lead in J2 with 100 Ω on its clips. Seat the Slice with the Loaf off. Loaf on, then
    USB: A0 is A, within 2 %. Stop released: `D2:1`, green. Pressed: `D2:0`, red. Released: `D2:1`, green.
    Then USB out **first**, and the Loaf off.
    - Wrong only here: check the Slice's seat and the Loaf's e-stop.

## An hour in the case

11. Back on the bench supply: everything off, plug wires as under First power, polarity checked with the
    meter again, limit 0.3 A. 100 Ω on the BNC lead, the case closed as far as the leads allow. Note A0,
    +5V and −5V at the start and after one hour. Read them with the case open, then close it. In between,
    watch the count after `A0:`. A0 has moved by less than 2 % (my own limit), and nothing on the board is
    too hot to touch.
    - If it moved more, together with +5V or −5V: look at U1 and U4. If not: at U2 and the clips.

## Cell

Only a two-electrode conductivity cell. Never a pH, ORP or oxygen probe: they fit J2, and the drive would
act on them. The beaker stands on wood or plastic, with no earthed heater, stirrer or thermocouple and no
other probe in it.

12. Slice out of the case, on the bench supply. Switch off, take the BNC lead out, put the cell in, its
    electrodes covered by the standard, no bubbles. Switch on, wait until A0 stands still. With a standard
    of 12.88 mS/cm at 25 °C and a K = 1 cell, A0 reads 1.8 to 2.4 V (calculated for a cell constant within
    10 %; another K divides it). Conductivity falls about 2 % for each °C below 25: at 20 °C expect 1.6 to
    2.2 V. Write the temperature down. In air A0 falls under 25 mV again.
    - 0 V in the standard: the cell or its cable is open. Near 3.2 V or above: it is shorted, or K is
      below 1. Too low: bubbles, a dirty cell, or not enough standard.
13. Back in the standard, pull the USB cable out: A0 moves by less than 2 % (my own limit). If it moves
    more, a current flows through the cell to earth: find what earths the beaker. In both cases switch
    off, take the cell out, rinse it, and store it as its maker says.

**A board that passes this page is still not ready for** a tank: read "Probes in one tank" in the README
first. The test sketch has no calibration and no temperature correction, and the bus lines SDA, SCL, INT
and SYNC have not been tested.

## Results

| What | Expected | Read | Date |
| --- | --- | --- | --- |
| Board number, sketch, instruments, cell, standard | | | |
| 3: +5V comes, reads, goes | 7.1 to 8.1 V, 4.95 to 5.10 V, 6.1 to 7.4 V | | |
| 3: −5V | −4.6 to −5.1 V | | |
| 5: peak on +5V | under 5.5 V | | |
| 6: height, frequency | 0.36 to 0.41 V, 1.1 to 1.5 kHz | | |
| 7: A0, J2 empty | −25 to +25 mV | | |
| 8: A0 at 100 Ω (A), at 1 kΩ | 1.45 to 1.70 V, 0.13 to 0.19 V | | |
| 11: A0 after an hour | within 2 % | | |
| 12: A0 in the standard, temperature | 1.8 to 2.4 V at 25 °C, 12.88 mS/cm, K = 1 | | |
| 9, 10 and 13: as written | yes | | |
