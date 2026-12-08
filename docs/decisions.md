

ADR-02 (D3, 2026-11-21): NTC divider fixed resistor = 10 kΩ (provisional)
- Forced by: R1 needs ±1 °C from -20 to +60 °C; the critical range is -20 to +10 °C (charge lockout at 3 °C), and the 40 °C over-temperature cutoff also needs good resolution.
- Options: 4.7 k, 10 k, 22 k, 47 kΩ (simulated sensitivity in the D3 notebook entry and data/processed/ntc_sensitivity.png).
- Chose: 10 kΩ. Worst case 20 counts/°C at -20 °C (0.05 °C per count), 20× finer than R1. Matches R0; keeps 37 counts/°C at 40 °C vs 15 for 47 k. 22 k is the strongest alternative (36-52 cold, 26 at 40 °C).
- Makes harder: about 40% less cold-range resolution than 22 k. Revisit if W3 (Dec 26) shows ADC noise above a few counts.

ADR-03 (S7, 2026-12-07): Heater power vs worst-case thermal resistance
- Forced by: the S7 sweep shows that at R_th = 7.5 K/W the heater needs 2.4 W to hold +8 °C at −10 °C ambient, but the 0.8 duty cap limits it to 2.16 W (levels off at 6.2 °C).
- Options: (a) raise the duty cap to about 0.9 (2.43 W); (b) more insulation to raise R_th; (c) accept about +6 °C in the worst case; (d) lower the target; (e) defer until W9 (Jan 9) measures the real R_th.
- Chose: (e) defer until W9 (Jan 9). R_th = 7.5 K/W is a ±50% guess, not a measurement. Keep the 0.8 duty cap (2.16 W) and the current foam for now; re-run the S7 sweep with the measured C and R_th after W9 and pick (a) or (b) then if the worst case still can't reach +8 °C.
- Makes harder: the worst-case gap stays open until January, and the firmware duty cap (or the insulation) may have to change after W9, which means re-checking the heater temperature limits and fuse rating if the cap goes up.