## R0 — D1 Chapter 1: Circuits you can trust       Date: 2026-11-14
Anomaly:
- Blueprint warm-up estimate (120 mAh) exceeds ideal calculation (68 mAh). This implies about 56% heating efficiency and will be measured in V2." The heater-overhead experiment on Sun Feb 28 (V2) measures the real number.

## S1 — C from Python, Part 1        Date: 2026-11-15        Time: 7:30-9:30
Anomaly:
- `long` is 8 bytes on WSL but 4 on the STM32F401. Use stdint.h fixed-width types (uint16_t, int16_t, uint32_t) in all firmware.
- Integer division trap: `counts / 4095 * 3.3f` = 0 V with no compiler warning. Always make one operand float before dividing (e.g. `counts * 3.3f / 4095`). Check this in ntc.c (Nov 28).

## D3 — The thermistor and the ADC        Date: 2026-11-21
- Divider sensitivity peaks where R_ntc ≈ 1.3 × R_fixed, a few °C colder than the R_ntc = R_fixed rule of thumb (the NTC's own dR/dT grows in the cold). 10 kΩ peaks near 18.5 °C, not 25 °C.

## S7 — The heater loop in Simulink        Date: 2026-12-07
- Integral windup with the Blueprint's separate Saturation block: P = 1, I = 0.005 overshot to 15.80 °C (7.80 °C over target). The heater stayed at 2.16 W for 1,069.6 s, about 523 s after T had already reached +8 °C. Fixed by using the PID block's own output limit (0–2.16 W) with clamping anti-windup: overshoot ≈ 0 °C.
- At R_th = 7.5 K/W (50%) the cell cannot reach +8 °C: holding it needs 18 / 7.5 = 2.4 W, above the 2.16 W duty cap. All three cases level off at 6.2 °C whatever C is. Not fixable by tuning; see ADR-03. W9 (Jan 9) measures the real R_th.
- PID Tuner showed 0% overshoot at every response time (first-order plant, linear model with no power limit), but its gains overshot 1.6–2.5 °C in the full model. Kept hand gains.

## W1 — Multimeter Resistance Readings        Date: 2026-12-24
- Dec 23: 20K range read 0.53 with probes apart (expected OL) and 0.46 on a 10 k resistor (expected about 10).
- Dec 24: one odd reading of 0.03, then OL with probes apart and 10.00 k on two 10 k resistors.
- Cause: not found.
- Action: recheck on a 10 k resistor at the start of W3 and W5 before trusting ohms readings.