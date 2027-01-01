# Cold Cell Design Notebook
Entries go newest at the bottom.

---

# Session Entry Template
Copy this for every session.

## <Session code> — <title>        Date:        Time: start-end

Goal:

Requirements touched: R__

Predictions (write these BEFORE you start):

Setup: (photo filename, firmware commit)

What I did: (numbered steps, exactly)

What I observed: (numbers with units; data file names)

Results: (computed values with uncertainty)

Did it match my prediction? (by how much, and why not)

Anomalies:

Conclusion (1-2 sentences):

Next action:

Explain-back (3 sentences from memory, no notes):

---
## SETUP — Toolchain and repo        Date: 2026-11-11        Time: 10:00-11:30

Goal: Set up the toolchain and the project repo.

Requirements touched: None (setup session)

Predictions (write these BEFORE you start): None (setup session)

Setup: No photo (software only). Repo commit: [937555a --oneline -1]. No firmware yet.

What I did:
1. Installed Python with numpy, pandas, matplotlib, pyserial.
2. Installed WSL with Ubuntu, then build-essential (gcc), git, and gh.
3. Installed STM32CubeIDE and LTspice.
4. Authenticated GitHub from Ubuntu with gh auth login, entering the device code in my Windows browser because WSL has no browser.
5. Set my git identity (user.name and user.email).
6. In the existing cold-cell repo, created the blueprint folder structure, the five docs files, .gitkeep placeholders, and a .gitignore.
7. Resolved a rebase conflict on docs/notebook.md after a rejected push, then pushed.
8. Reset docs/notebook.md with the session template and pushed again.
9. Built the co-op application tracker with 13 target companies.

What I observed:
- Two pushes were rejected with "fetch first" (GitHub had commits my laptop lacked).
- git pull --rebase stopped on a conflict in docs/notebook.md.
- First successful push: b0d3807..4846450 main -> main.
- Tracker has 13 companies (5 Tier A, 4 Tier B, 4 Tier C).
- No data files today.

Results: Repo synced with GitHub, working tree clean. Toolchain installed and verified. No measured values, so no uncertainty.

Did it match my prediction? No predictions written. The blueprint estimated 40 min for setup; it took 1.5 hours because of WSL, authentication, and merge problems.

Anomalies:
- "sudo: not recognized" because I was in PowerShell, not Ubuntu.
- Browser failed to open during gh auth login (WSL has no browser).
- Stuck in a heredoc after pasting commands together.
- "Author identity unknown" on the first commit.
- Two rejected pushes and one notebook.md merge conflict.
- Ran commands from my home folder instead of the repo several times.

Conclusion: The toolchain and repo are ready for D1 on Saturday. Most of the time went on Git and WSL problems rather than installation.

Next action: Thu Nov 12: check the five Tier A careers pages, set job alerts, and read E1 chapter 1. Verify the careers-page links in the tracker.

Explain-back: sudo and apt only exist in Ubuntu, so PowerShell said "not recognized," and WSL has no browser, so I entered the gh login code manually at github.com/login/device. My pushes were rejected because GitHub already had commits my laptop lacked, and git pull --rebase then stopped on a conflict because notebook.md had changed on both sides, so I chose which version to keep and ran git rebase --continue. I also kept running commands from my home folder instead of cold-cell, so I should check pwd first.

---
## R0 — E1 Chapter 1: Basic concepts of electricity        Date: 2026-11-12

Goal: Refresh charge, voltage, current, and resistance before D1 (Sat Nov 14).

Requirements touched: none (foundation reading, module M1)

Key ideas (one line each, my own words):
- Voltage: Voltage is the amount of energy per unit charge required to move charge from one point to another point.
- Current: Current is the rate of change flow past a point; in wires it is carried by electrons
- Resistance: Resistance is the how strongly a material opposes the flow of electrons, AKA the current
- Closed circuit: A closed circuit is a circuit that has no breaks in it and allows current to flow
- Conventional vs electron flow: Conventional flow is the direction a positive charge would move from + to - and electron flow is the opposite as a negative charge would move from - to +

Project connection:
- The heater path is a closed loop: Cell+ -> fuse -> INA219 -> thermostat -> heater -> MOSFET -> Cell-. Opening the fuse, thermostat, or MOSFET stops the current. This is why each one works as an independent safety layer (Section 2.7).

Anything unclear (re-check before D1):
-Current isn’t used up by resistors; it’s the same all around a series loop.

Explain-back (3 sentences from memory, no notes):
Voltage is the amount of energy per unit charge required to move a charge between two points. Current is the rate of charge flow past a certain point while resistance is how strongly a material opposes the current. These three all relate to each other as passing through a material consumes voltage and decreases the overall current in the circuit. The difference between conventional current and electron flow is that conventional current models the direction of a positive charge moving from + to - while electron flow goes in the direction of electrons which is - to +. In schematics, conventional current is typically utilized. For the cold cell, current only flows in a closed loop so the cell's energy only reaches the heater when the loop is complete, and opening the fuse, thermostat, or MOSFET anywhere in the loop will shut the heater off

---
## R0 — D1 Chapter 1: Circuits you can trust       Date: 2026-11-14

Goal: The goal of today is to build the habit of predicting circuit values by hand, and confirm them in LTspice within 2%."

Requirements touched: None directly. This is foundation work for R1 (temperature measurement), which depends on the thermistor divider.

Predictions (write these BEFORE you start): I believe that my calculations and the results from LTspice will be within 5% of each other because the equations utilized are the same. Furthermore, I think the heater will draw about 0.74A and dissipate around 2.7W at 3.7V. Lastly, I think that warming the cell by 20 degrees celsius will only cost under 5% of the battery capacity.

Setup: (photo filename, firmware commit): No hardware, LTspice v26.1.1

What I did: (numbered steps, exactly):
-Read through Allaboutcircuits chapters 1-6
-Voltage out, the voltage in the node between R1 and R2 = Voltage in x R2/(R1+R2)
-Using LTspice, I calculated the voltage out by hand before comparing the results with the measurement from LTspice
-I calculated how much power a resistor with a 5W rating would take in this circuit
-Finally, I calculated the percentage of power that this heater would take from a normal 18650 cell

What I observed: (numbers with units; data file names):
-Hand Calculations:
| # | V_in (V) | R1 | R2 | V_out (V) | I (mA) |
|---|---|---|---|---|---|
| 1 | 5 | 10 kΩ | 10 kΩ | 2.5 | 0.25 |
| 2 | 3.3 | 10 kΩ | 10 kΩ | 1.65 | 0.165 |
| 3 | 3.3 | 10 kΩ | 4.7 kΩ | 1.06 | 0.224 |
| 4 | 3.3 | 10 kΩ | 22 kΩ | 2.27 | 0.103 |
| 5 | 5 | 1 kΩ | 2.2 kΩ | 3.44 | 1.56 |
| 6 | 12 | 100 kΩ | 15 kΩ | 1.57 | 0.104 |
| 7 | 4.2 | 100 kΩ | 100 kΩ | 2.10 | 0.021 |
| 8 | 3.3 | 220 Ω | 1 kΩ | 2.70 | 2.70 |
| 9 | 3.7 | 15 kΩ | 10 kΩ | 1.48 | 0.148 |
| 10 | 3.3 | 10 kΩ | 33.6 kΩ | 2.54 | 0.0757 |
-LTspice calculations and Hand Calculations: File names: d1_div3, d1_div6, d1_div10
| Divider | Hand V_out (V) | LTspice V(vout) (V) | Error (%) | Within 2%? |
|---|---|---|---|---|
| #3 | 1.0551 | 1.0551 | < 0.01 | Yes |
| #6 | 1.5652 | 1.5652 | < 0.01 | Yes |
| #10 | 2.5431 | 2.5431 | < 0.01 | Yes |

Heater Numbers/Calculations for rating %:
-Using resistors that have a 5W wattage rating, there are two resistors. Each resistor is 10 Ω. 
Parallel Resistance: R = ((1/10) + (1/10))^(-1) = 5Ω
Current: I = V/R = 3.7V/5Ω = 0.74A
Power of Battery: P = IV = 3.7V * 0.74A = 2.738 ≈ 2.7W, P = I^2R = (0.74A)^2 * 5Ω ≈ 2.7W
Since circuits are in parallel, each resistor will only have 0.74/2 = 0.37A going through
-Therefore, power each circuit will receive = (0.37^2)*10 = 1.37W
-Each resistor will only use (1.37/5)*100 = 27.4% of rating

Energy Consumption Calculations:
Q = C(deltaT), C ≈ 45 J/K, deltaT = 20K
Q = 457J/K * 20K = 900J
1 Wh = 3600 J --> 900/3600 = 0.25 Wh
Energy = voltage * charge --> charge = Energy/voltage = 900/3.7 = 243C
1 mAh = 3.6C --> 243C/3.6C = 67.6 mAh
Fraction of cell's power: (67.6/3400)*100 = 2%
Double check: 3.4 Ah * 3.7V = 12.6 Wh --> 0.25/12.6 = 2%

Results: (computed values with uncertainty):
-From calculations, the heater will only draw 2% of the cell's battery power. However, this calculation is based in an ideal scenario
-In real world, heat may leak into the air, causing more power to be drawn.
-In this case, if we double the amount to around 120 mAh, this corresponds to 1600J of energy being drawn from the cell (120 * 3.6 * 3.7)
-This implies that only around 56% of the heater's energy reaches the cell while the rest leaks into the air
-This is more realistic since in a real world, heat will escape

Did it match my prediction? (by how much, and why not):
All predicitions were matched

Anomalies:
None
Conclusion (1-2 sentences): The energy that the heater will take from the battery was successfully calculated to be within a reasonable range. Furthermore, all calculations for the wattage resistor was calculated and found to be below the max threshold.
Next action: S1 tomorrow (Sun Nov 15, 90 min): C types, variables and functions. Then the weekly review.
Explain-back (3 sentences from memory, no notes):
A voltage divider gives V_out = V_in * (R2/(R1+R2)), and this is because it only depends on the ratio of resistors 1 and 2. If both resistor values were doubled, the voltage out would remain the same. My hand calculations and LTspice agreed within 1% for dividers #3, #6 and #10, which makes sense because they utilize the same formula. The heater draws 0.74A and dissipates 1.37 W per resistor, and warming the cell by 20 K costs about 2% of its capacity, though it will likely be greater in a real world scenario

---
## S1 — C from Python, Part 1        Date: 2026-11-15        Time: 7:30-10:30

**Goal:** Write, compile and run five small C programs, and explain how C's types and integer division differ from Python's.

**Requirements touched:** None directly. Foundation for R1 and R2 firmware (ntc.c Nov 28, INA219 driver Dec 29).

**Predictions (write these BEFORE you start):**
- sizeof(int) will print 4
- 5 / 2 will print 2, and 5.0 / 2 will print 2.5
- A uint8_t holding 255, plus 1, will become 0
- Converting 3156 ADC counts with counts / 4095 * 3.3 will print 0.000 V

**Setup:** Laptop only. Compiler: gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0. Route A (WSL). Files: practice/c/s1/p1–p5. Firmware commit: n/a.

**What I did:**
1. Installed gcc in WSL. First attempt at `apt install build-essential` hit 404 errors until I ran `apt update` first. Now on Route A.
2. Beej reading, chapters 2–4, 6 (skim), 14, 37; I read through the textbook about coding in C. Built my Python-vs-C table and type-size table.
3. hello.c; to practice setting stdio.h and print hello world in main function. Typed `studio.h` instead of `stdio.h`; the error at 2:11 caused a knock-on `printf` error. Fixed, prints "Hello, World!".
4. p1_float.c; to practice setting floats and printing them. Heater current and power printed with %f, %.2f and %.1f. Learned `%%` prints a literal %. Used the given printf lines for 3d.
5. p2_sizes.c; to practice printing out sizes of variables. `long` = 8 bytes on WSL (4 on STM32). uint8_t 255 + 1 = 0. 0xFFF6 = 65526 unsigned, −10 as int16_t.
6. p3_divider.c; to practice setting a function and calling it. `divider_vout()` gave #3 = 1.0551 V and #10 = 2.5431 V, both matching D1.
7. p4_loop.c; to practice creating for loops and using the loop and functions to sort through information. Three arrays + a for loop over all ten D1 dividers; all rows match the answer key.
8. p5_division.c; to practice and learn how C reads floats and integer division. `5%%2` failed to compile (%% only works inside quotes); `%d` with 5.0/2 gave a -Wformat warning, fixed with %f. counts/4095*3.3f = 0.000 V vs counts*3.3f/4095 = 2.543 V.

**Notes:**
**How a C program runs (3 steps):**
1. Edit: write or change the `.c` file in VS Code and save it.
2. Compile: `wsl gcc -std=c11 -Wall -Wextra -o hello.out hello.c` turns the source into a program (`hello.out`). You can combine multiple .c files and -std=c11 tells it what C version to run
3. Run: `wsl ./hello.out` runs the compiled program, not the `.c` file.
Recompile after every edit, or I'll run the old version.
4. `#include <stdio.h>`: pulls in the standard input/output library so I can use `printf`. Roughly like `import` in Python. (Typing `studio.h` broke it today.)
5. `int main(void)`: where the program starts running. Python runs a script top to bottom; C always starts at `main`. `return 0;` at the end means "finished OK".
6. In C, setting variables requires you to identify the type of variable first before defining it
- Eg. int A = 1, float B = 2.5f (if the float has a decimal, it needs an f suffix at the end), char C = 'c', char * D = "Hello"
- Booleans are the same as python like 0 is false except anything else is true; bool needs #include <stdbool.h>
- If i is a variable, i ++ adds 1 to i and i -- subtracts 1 from i
- To print the size of a variable or expression, use %zu then sizeof()
- If and else statements --> if (condition) { code }
- Python: for i in range(10): → C for (int i = 0; i < 10; i++). This is the same as: while (i < 10)
7. C copies each argument into the parameter, so the function only changes its own copy.
8. C reads top to bottom, so a function must be defined or declared (with a prototype) above the line that calls it.
9. Empty parameter lists: write `(void)` for "no arguments", e.g. `int main(void)`. Before C23 we use C11, `()` means "unknown arguments" and the compiler won't check calls.
10. Function defining example in C: float heater_power(float v, float r)
11. Signed int vs Unsigned int: signed types hold negatives and positives; unsigned types hold only 0 and up, but reach twice as high. Going past an unsigned type's max wraps around to 0.
12. short / long: C doesn't fix their sizes; they depend on the machine. `long` is 8 bytes on my laptop (WSL) but 4 on the STM32.
13. Fixed-width types (`#include <stdint.h>`): `uint8_t`, `uint16_t`, `int16_t`, `uint32_t`. The number is the number of bits (8 bits = 1 byte); `u` = unsigned. Same size on every machine, which is why firmware uses them.
### Python vs C Table
| Concept | Python | C |
| --- | --- | --- |
| Declare a variable | `x = 5` | `int x = 5;` |
| Decimal number | `b = 2.4` | `float b = 2.4f` |
| Divide two whole numbers | `7 / 2` → 3.5 | `7 / 2` → 3 |
| Floor division | `7 // 2` → 3 |  N/A It starts a comment |
| Remainder | `7 % 2` → 1 | `7 % 2` → 1 |
| Counting loop | `for i in range(10):` | `for (int i = 0; i < 10; i++)` |
| Print with 2 decimals | `print(f"{v:.2f}")` | `printf("%.2f\n", v);` |
| Comment | `# text` | `// text` |
| Function changes its argument? | No (for numbers) | No — it gets a copy |
| Print signed whole number | `print(n)` | `printf("%d\n", n);` |
| Print unsigned whole number | `print(n)` | `printf("%u\n", n);` |
| Print float | `print(f"{v:.2f}")` | `printf("%.2f\n", v);` |
| Print a sizeof result | `print(len(x))` | `printf("%zu\n", sizeof(x));` |
| Print hex | `print(hex(n))` | `printf("%X\n", n);` |
### Type sizes
| Type | Predicted bytes | Measured bytes (WSL) | Range |
| --- | --- | --- | --- |
| `char` | 1 | 1 | - |
| `int` | 1 | 4 | −2,147,483,648 to 2,147,483,647 |
| `long` | 8 (WSL) / 4 (STM32) | 4 | depends on the machine |
| `float` | 4 | 4 | about 7 sig figs |
| `double` | 8 | 8 | about 15 sig figs |
| `uint8_t` | 1 | 1 | 0 to 255 |
| `uint16_t` | 2 | 2 | 0 to 65,535  |
| `int16_t` | 2 | 2 | −32,768 to 32,767 |
| `uint32_t` | 4 | 4 | 0 to 4,294,967,295 |
**Predictions:**
- Wraparound: a `uint8_t` at 255, plus 1, will print **0** (it passes its max of 255 and wraps to 0). Max is 2^bits − 1 (2^8 − 1 = 255)
- Sign test: `uint16_t raw = 0xFFF6` will print 65526 as unsigned and −10 as `(int16_t)raw`.
- 5/2 = 2
- 5%2 = 1
- 5.0/2 = 2.5
- (float)5 = 2 = 2.5
- (float)(5/2) = 2.0
- uint16_t counts = 3156;: counts / 4095 * 3.3f -> 0
- same counts: counts * 3.3f / 4095 -> 2.5432
**What I observed:**
- Heater: R = 5.0 ohm, I = 0.74 A
- P (%f)   = 2.738000 W
- P (%.2f) = 2.74 W
- P (%.1f) = 2.7 W
- Divider #3 = 1.0551 V, Divider #10 = 2.5431 V.

Program 2 (p2_sizes.c):
```
char:     1 bytes
int:      4 bytes
long:     8 bytes
float:    4 bytes
double:   8 bytes
uint8_t:  1 bytes
uint16_t: 2 bytes
int16_t:  2 bytes
uint32_t: 4 bytes
u: 0
raw: 65526
int16_t raw: -10
```

Program 5 (p5_division.c):
```
2
1
2.500000
2.500000
2.000000
0.000 Vbad, 2.543 Vgood
```

**Results:**
- All 9 measured sizes matched my predictions; `long` is 8 bytes on WSL (vs 4 on STM32).
- p3: #3 = 1.0551 V, #10 = 2.5431 V, both exact matches with D1.
- p4 reproduced all ten D1 dividers; largest difference from the answer key: none (all rows matched).
- p5: integer division gave 0.000 V for the ADC conversion; reordering to multiply by 3.3f first gave the correct 2.543 V.
**Anomalies:**
- gcc wasn't installed in WSL. `apt install build-essential` failed with 404 errors (stale package list); fixed by running `apt update` first.
- hello.c: typed `studio.h` instead of `stdio.h`. The first error (line 2, col 11) caused a knock-on "implicit declaration of printf" error. Lesson: fix the first error first.
- p2: ran `./p2.out` before compiling → "No such file or directory". Must compile before running, and recompile after every edit.
- p2: `long` measured 8 bytes on WSL, but it's 4 on the STM32. Code that assumes a size can work on the laptop and break on the board → use stdint.h types in firmware.
- p5: wrote `5%%2` in code; `%%` only works inside a format string, so it didn't compile. Fixed to `5%2`.
- p5: used `%d` for `5.0/2` (a double) → -Wformat warning. Fixed with `%f`. -Wall caught it before it printed garbage.
- p5: `counts / 4095 * 3.3f` silently gives 0.000 V with no warning from gcc. Real firmware risk for the ADC conversion.
- Session ran well past the 90-minute limit (setup and compiler install took most of the extra time).
**Checkpoint:**
- Explained why 5/2 is 2 in C and how to get 2.5: PASS
- Why 2: 5 and 2 are both integers, so C does integer division and truncates the decimal.
- How to get 2.5: make one operand a decimal: `5.0/2`, `5/2.0` or `(float)5/2`.
- Why `(float)(5/2)` gives 2.0: the brackets run first, so 5/2 is already 2 before the cast turns it into 2.0.

**Conclusion:**
- C makes number types explicit, unlike Python. Integer division and type sizes are the traps that matter for firmware: ordering the ADC conversion wrong silently gives 0 V.

**Next Action:** 
- Weekday career slots Mon–Fri. D2 Thu Nov 19 (datasheets, 30 min). D3 Sat Nov 21 (thermistor and ADC, 2 h). S2 Sun Nov 22 (C part 2, 90 min).

**Explain-back:**
- In C, 5/2 is 2 because they are both integers, and to get 2.5, one of them has to be a float. On my laptop int is 4 bytes and long is 8 (but long is 4 on the STM32), which is why firmware uses fixed-width types like uint16_t and int16_t: they're the same size on every machine.Converting ADC counts with counts / 4095 * 3.3 gives 0 because counts / 4095 is integer division and truncates to 0 first, so the fix is to multiply by 3.3f first (counts * 3.3f / 4095).

## Weekly review — week of Nov 11–15        Date: 2026-11-15
Done: D1 (PASS), S1 (PASS), gcc installed; Everything Done
Slipped (and where it moved): Nothing
Next week's sessions: D3 Sat Nov 21 (2 h), S2 Sun Nov 22 (90 min)
Conflicts next week: Midterm Wednesday
One thing I learned this week: integer division silently zeroes the ADC conversion; type order matters.
Reminder set: Google Task for Wed Nov 18, book co-op coordinator meeting.

## D2 · How to read a datasheet: Fri Nov 20, 11:10–11:45

### Video notes (A3)

**Source:** <EEVblog / Phil's Lab — video title>, watched 11:12–11:22

**Usual section order (TI-style datasheet):**
Features → Applications → Description → Pin configuration → Specifications
(Absolute max → ESD → Recommended operating conditions → Thermal → Electrical
characteristics → Typical characteristics graphs) → Detailed description
(block diagram, functional modes, programming, register map) → Application and
implementation → Power supply recommendations → Layout → Package/mechanical

**Absolute Maximum Ratings vs Recommended Operating Conditions:**
- Absolute max = limits where the part may be *damaged*. Not a place to operate;
  nothing is guaranteed there.
- Recommended operating conditions = the range where the part is *guaranteed* to
  meet its electrical characteristics. Design inside this range, with margin.

**How to read a spec table:**
- Only MIN/MAX values are guaranteed. TYP is "usually", so never design to TYP.
- Every number is only valid under the test conditions in its column
  (supply voltage, temperature, load). Check them before quoting a value.
- Typical-characteristics graphs show trends, not guarantees.
- Read the footnotes: they often change what a number means.

**How I'll use a datasheet:** go in with a specific question, use Ctrl+F to find
the section, record the number *with its conditions and units*, and cite the
page/table in the notebook.

### Overview:
**What it is:** The INA219 is a current and power monitor that talks over I²C.
It measures the small voltage across a shunt resistor (to get current) and the
bus supply voltage, then calculates power internally.

**Key facts from page 1:**
- Senses buses from 0 to 26 V; the chip itself runs on a 3.0–5.5 V supply
- Reports shunt voltage, bus voltage, current and power over I²C
- 12-bit ADC, with a programmable gain on the shunt input
  (full-scale ±40, ±80, ±160 or ±320 mV)
- 16 selectable I²C addresses (set by the A0/A1 pins)
- Works high-side or low-side
- Current and power only read correctly once the Calibration register is set

**Why it's in Cold Cell:** 
-It measures the cell's current and voltage
through a shunt (tiny resistor), so the firmware can track charge/discharge and calculate
capacity lost in the cold.
**Shunt:** 
-Small precise resistor in the current path; INA219 reads the voltage across it and uses V = IR to get current
**Bus voltage:** 
-Voltage of the monitored supply line to ground
  (in Cold Cell ≈ the cell voltage)
### Register Map:
Source: INA219 datasheet p.21–23 (register descriptions)

| Addr | Register      | Access     | LSB                    |
|------|---------------|------------|------------------------|
| 00h  | Configuration | Read/write | —                      |
| 01h  | Shunt voltage | Read-only  | 10 µV (signed)         |
| 02h  | Bus voltage   | Read-only  | 4 mV (shift right 3)   |
| 03h  | Power         | Read-only  | 20 × Current_LSB       |
| 04h  | Current       | Read-only  | Current_LSB (I set it) |
| 05h  | Calibration   | Read/write | —                      |

**LSB = value of one count; real value = raw × LSB**
- Bus voltage value sits in bits 15–3; low bits are flags
  (CNVR = conversion ready, OVF = math overflow)
- I only write two registers: Configuration and Calibration
- Config and Calibration are written once at startup (Config first, then Cal),
and again after any reset, since Cal resets to 0 and Current/Power read 0**
### Calibration Equation:
Source: INA219 datasheet p.12, Programming the Calibration Register (Eq. 1–3)

1. Current_LSB = Max Expected Current / 2^15            [A/bit]
2. Cal = trunc( 0.04096 / (Current_LSB × R_shunt) )     [R_shunt in Ω]
3. Power_LSB = 20 × Current_LSB                          [W/bit]

- Round Current_LSB *up* to a convenient number to make conversion easier
- The Calibration register scales the shunt reading into the Current register;
  without it, Current and Power read 0
- Worked example on p.26: 15 A max → 457.78 µA/bit → rounded to 1 mA/bit

### Accuracy:
Source: INA219 datasheet p.5, Electrical Characteristics
(at 25 °C, VS = 3.3 V, PGA /1 unless noted). Design to MAX, not TYP.

| Parameter                   | INA219A MAX | INA219B MAX | Over −25 to 85 °C |
|-----------------------------|-------------|-------------|-------------------|
| Shunt offset (PGA /1)       | ±100 µV     | ±50 µV      | drift 0.1 µV/°C   |
| Current measurement error   | ±0.5%       | ±0.3%       | A ±1%, B ±0.5%    |
| Bus voltage error           | ±0.5%       | ±0.5%       | ±1% (both)        |

- Shunt offset grows with gain: PGA /8 → A ±200 µV, B ±100 µV
- Recommended operating temp: −25 to 85 °C. Cold Cell's −18 °C test is inside
  this range, so the INA219 itself stays within spec in the cold.
- Absolute max: supply 6 V, inputs 26 V

### Explain-Back:
1. The INA219's current reading depends on the Calibration register, which I
   calculate from the Current_LSB (max expected current / 2^15) and the shunt
   resistance (resistance of the tiny resistor on path). LSB (least significant bit) is the real-world value of one
   count, so real value = raw counts × LSB.
2. Absolute Maximum ratings differ from recommended operating conditions because those are the ratings at which the device can break or have a reduced lifespan whereas recommended operating conditions are the range where the part is guaranteed to meet its electrical characteristics, so I design inside those.
3. To find a part's accuracy, I go to the electrical characteristics page on the data sheet and check the values at the specific voltage and temperature

## D3 — The thermistor and the ADC        Date: 2026-11-21        Time: 18:00-19:30

Goal: Build a table of thermistor resistance and ADC counts from -20 to +60 °C, check it by hand, and use a sensitivity plot to justify the fixed-resistor value.

Requirements touched: R1 (cell temperature within ±1.0 °C over -20 to +60 °C; out-of-range readings flagged as faults)

Constants: T0 = 298.15 K, R0 = 10 kΩ, B = 3950, 12-bit ADC (0-4095), NTC on the bottom of the divider.

Predictions (written BEFORE computing):

| Question | Prediction | Actual | Match? |
| --- | --- | --- | --- |
| Counts at 25 °C | 2048 (first guess 4095) | 2047.5 | ✓ after correcting |
| Counts at 0 °C | 3000 | 3156.2 | ✓ close (5% low) |
| Counts at -20 °C | 4000 | 3740.1 | ~ 7% high; counts flatten near 4095 |
| Colder → counts up or down? | Up (first guess Down) | Up | ✓ after correcting |
| Most sensitive R_fixed, -20 to +10 °C | 47 k | 47 k (mean 53 counts/°C); 22 k 48; 10 k 33 | ✓ |
| Unplugged thermistor reads | 0 | 4095 | ✗ (0 = shorted, not open) |

Setup: Laptop only, no hardware. Script: sim/ntc_table.py. Outputs: data/processed/ntc_table.csv, data/processed/ntc_sensitivity.png. Firmware commit: n/a.

What I did:
1. Learned the Beta equation and solved it for R: R = R0 · exp[B·(1/T - 1/T0)], T in kelvin.
2. Divider to counts (NTC on the bottom): counts = 4095 × R_ntc / (R_fixed + R_ntc).
3. Wrote sim/ntc_table.py: ntc_resistance() and adc_counts(), applied to -20…60 °C in 5 °C steps, printed and saved to CSV.
4. Hand-checked 0, 25 and -20 °C on a calculator: all within 1 count of the script.
5. Sensitivity for 4.7 k, 10 k, 22 k, 47 k: np.gradient of counts vs temperature on a 0.5 °C grid, plotted and saved.
6. Fixes along the way: typo 'pands' → 'pandas'; numpy missing, installed with python -m pip; VS Code used a different interpreter than PowerShell, so ran from PowerShell.

What I observed (data/processed/ntc_table.csv):

| T (°C) | R_ntc (Ω) | Counts |
| --- | --- | --- |
| -20 | 105385 | 3740.1 |
| -15 | 77898 | 3629.1 |
| -10 | 58246 | 3495.0 |
| -5 | 44026 | 3337.0 |
| 0 | 33621 | 3156.2 |
| 5 | 25925 | 2955.1 |
| 10 | 20175 | 2737.9 |
| 15 | 15837 | 2510.1 |
| 20 | 12535 | 2277.9 |
| 25 | 10000 | 2047.5 |
| 30 | 8037 | 1824.7 |
| 35 | 6506 | 1614.0 |
| 40 | 5301 | 1418.8 |
| 45 | 4348 | 1241.0 |
| 50 | 3588 | 1081.4 |
| 55 | 2978 | 939.8 |
| 60 | 2486 | 815.4 |

Hand check: 0 °C 33621 Ω / 3156.2; 25 °C 10000 Ω / 2047.5; -20 °C 105385 Ω / 3740.1. Difference from script: 0 counts.

Sensitivity (counts per °C, simulated):

| R_fixed | -20 °C | 0 °C | 25 °C | 60 °C | Best region |
| --- | --- | --- | --- | --- | --- |
| 4.7 kΩ | 10.4 | 23.3 | 39.6 | 33.1 | Warm, peak near 35 °C |
| 10 kΩ | 20.2 | 38.3 | 45.5 | 23.4 | Room temp, peak near 18.5 °C |
| 22 kΩ | 36.4 | 51.8 | 39.1 | 13.4 | Near 0 °C, peak near 2.5 °C |
| 47 kΩ | 54.0 | 52.7 | 26.3 | 7.0 | Cold, peak near -11 °C |

Results: Checkpoint 3156.2 counts at 0 °C and 2047.5 at 25 °C. 10 kΩ's worst case in range is 20 counts/°C (about 0.05 °C per count), 20× finer than R1 needs.

Did it match my prediction? Mostly after correcting the divider direction before computing. Wrong first: counts fall when colder (the NTC is the bottom resistor, so more resistance gives more counts), and unplugged reads 0 (it reads 4095; 0 means a short).

Anomalies: sensitivity peaks sit where R_ntc ≈ 1.3 × R_fixed, a few °C colder than the R_ntc = R_fixed rule of thumb, because the thermistor itself changes faster in the cold.

M2 exit test: An unplugged thermistor reads near 4095 because, with no thermistor, no current flows through the fixed resistor, so it drops 0 volts and the pin sits at the full 3.3 V. It must be a fault because 4095 is what an infinitely cold thermistor would read, which never happens in real use, and if the firmware believed it, it would heat the cell forever.

Checkpoint: PASS (3156.2 and 2047.5).

Conclusion: The divider model gives about 3156 counts at 0 °C and 2048 at 25 °C, confirmed by hand. 10 kΩ isn't the most sensitive choice in the cold, but at 0.05 °C per count it is far finer than R1 needs, so it stays (provisional, see decisions.md ADR-02).

Next action: S2 · C from Python, part 2, Sun Nov 22 (90 min) + weekly review. ntc.c on Sat Nov 28 uses this table as test data.

Explain-back (3 sentences):
1. The thermistor's resistance follows the Beta equation, R = R0·exp[B·(1/T - 1/T0)] with T in kelvin. It sits at the bottom of a divider with a 10 kΩ fixed resistor, so the ADC reads counts = 4095 × R_ntc / (R_fixed + R_ntc): about 2048 at 25 °C and 3156 at 0 °C.
2. An NTC's resistance rises as it cools, and as the bottom resistor it takes a bigger share of the 3.3 V, so colder means higher counts. The curve flattens toward 4095, which is why sensitivity drops in the deep cold.
3. An unplugged thermistor reads 4095 (no current, so the pin sits at 3.3 V) and a shorted one reads 0. Both are outside the real range and must be flagged as faults, or the firmware would heat forever. A larger fixed resistor would be more sensitive in the cold, but 10 kΩ already resolves about 0.05 °C per count, far finer than R1's ±1 °C.
4. Definitions: a thermistor (NTC) is a resistor whose resistance rises as it gets colder; the fixed resistor is a normal 10 kΩ resistor that never changes; together they form a voltage divider that turns the thermistor's resistance into a voltage on the ADC pin.
5. The ADC (analog-to-digital converter) measures that pin voltage and reports it as counts, a whole number from 0 (0 V) to 4095 (3.3 V), so the full chain is: colder cell → more thermistor resistance → higher divider voltage → more counts, and the firmware later runs it backwards to get temperature.

## Cell choice (M6 / Dec 1 order)        Date: 2026-11-27

Decision: protected LG INR18650 MJ1 (genuine LG cell, reseller protection board, button top).

Limits from the manufacturer datasheets:

| Value | LG INR18650 MJ1 (chosen) | Samsung INR18650-35E |
| --- | --- | --- |
| Charge temperature | 0 to 45 °C | 0 to 45 °C |
| Discharge temperature | -20 to 60 °C | -10 to 60 °C |
| Max charge current | 3.35 A (1C) | 2.0 A (not for cycle life) |
| Max discharge current | 10 A (cell); 5 A on the protected version | 8 A continuous |
| Minimum capacity | 3350 mAh (3500 nominal) | 3350 mAh |
| Cut-off voltage | 2.5 V | 2.65 V |
| Capacity at -10 °C (datasheet) | 70% | about 40% (table unclear) |

Why the MJ1: the -18 °C discharge test is inside the MJ1's rating (-20 °C) but 8 °C outside the 35E's (-10 °C), and the MJ1 keeps more capacity in the cold. Charge window, current needs (heater about 0.74 A) and capacity don't separate the two.

Why protected: on a breadboard with a heater, the protection board cuts out on a short or over-discharge. Trade-offs: about 70 mm long (needs a holder that fits protected button-top cells) and a 5 A limit (far above what Cold Cell draws).

Firmware limits vs datasheet: charging allowed 5–40 °C and blocked below 3 °C sits inside the 0–45 °C charge window; the -18 °C test sits inside the -20 to 60 °C discharge window.

Next action: Tier A order on Tue Dec 1 (cell + holder for protected cells).

## M6 reading: BU-410 + BU-502        Date: 2026-11-27

Read Battery University BU-410 (charging at high and low temperatures) and BU-502 (discharging at high and low temperatures), then checked against Blueprint Section 2.5.

Q1. Why does Cold Cell block charging below 3 °C when the datasheet allows 0 °C?
Charging is blocked below 3 °C (and allowed again at 5 °C) because the thermistor is only accurate to about ±1 °C (R1) and measures the cell surface, while the core can be colder. Charging below 0 °C plates metallic lithium on the anode, which permanently degrades the cell and makes it less safe. The 3–5 °C gap is hysteresis so the charger doesn't toggle at the boundary, and 5 °C matches where BU-410 says normal charging can resume (below 5 °C the charge current should be reduced).

Q2. Why does the voltage sag more at -18 °C than at room temperature for the same current?
At -18 °C the electrochemical reactions and ion movement slow down, so internal resistance rises. For the same current, more voltage is lost across that resistance (V_terminal = OCV - I x R_internal), so the terminal voltage sags further. (Lithium plating is a charging problem, not a discharging one.)

Q3. Is the capacity lost in the cold gone for good?
No. It is temporary. The charge is still in the cell, but the voltage sag makes it reach Cold Cell's 3.0 V cutoff early and leaves charge behind that can't be reached at that temperature. Slow diffusion near the end of discharge adds to the loss beyond what resistance alone explains (Blueprint 2.5: record this gap, don't tune it away). The capacity comes back once the cell warms up. Permanent damage comes from charging cold (plating), not discharging cold.

Expected values (Blueprint 2.5, assumed; mine will differ):

| Cell temp | Internal resistance | Sag at 0.74 A |
| --- | --- | --- |
| 21 °C | about 0.075 ohm | about 56 mV |
| 0 °C | about 0.16 ohm | about 122 mV |
| -18 °C | about 0.36 ohm | about 264 mV |

Did it match my prediction? Partly. First attempt got Q1 and Q3 wrong (thought self-heating explained the 3 °C margin, and that cold capacity loss was permanent) and wrongly linked plating to discharge.

Next action: S2 · C from Python part 2, Sat Nov 28, 10:00 am.

## D5 — Transistors as switches        Date: 2026-12-02        Time: 3:45–5:15

**Goal:** Predict and simulate both Cold Cell power switches (heater IRLZ44N low-side; charger AO3401A high-side driven by a BSS138) and show that both fail to OFF when the control wire is disconnected.

**Requirements touched:** R7 (fail safe), R8 (gate defaults off)

**Predictions (write these BEFORE you start):**

Placeholder Rds(on) used for predictions: 0.03 Ω (correct it after the datasheets)

*Circuit A — heater switch (cell 3.7 V → 5 Ω heater → IRLZ44N → GND; PA6 → 100 Ω → gate; 100 kΩ gate → GND)*

| Quantity | ON (PA6 = 3.3 V) | OFF (PA6 = 0 V) | Wire disconnected |
| --- | --- | --- | --- |
| V(gate) | 3.297 | 0 | 0 V (pulled down by 100 kΩ) |
| Vgs | 3.297 | 0 | 0 V |
| MOSFET state | ON | OFF | OFF |
| Heater current I | 0.7356 | 0 | 0 A |
| V(drain) | 0.0221 | 3.7 | 3.7 V |
| Voltage across heater | 3.678 | 0 | 0 V |
| Heater power | 2.706 | 0 | 0 W |
| MOSFET power | 0.0162 | 0 | 0 W |

Working (ON state): I = 3.7 / (5 + 0.03) = 0.7356 A ; V(drain) = I × Rds(on) = 0.0221 V ; P\_heater = I² × 5 = 2.706 W ; P\_FET = I² × Rds(on) = 0.0162 W

*Circuit B — charger switch (USB 5 V → AO3401A source; drain → 100 Ω dummy load → GND; 100 kΩ pull-up pgate → 5 V; BSS138 drain on pgate, source GND; PB0 → 100 Ω → ngate; 100 kΩ ngate → GND)*

| Quantity | ON (PB0 = 3.3 V) | OFF (PB0 = 0 V) | Wire disconnected |
| --- | --- | --- | --- |
| V(ngate) | 3.30 V | 0 V | 0 V (held by 100 kΩ pull-down) |
| BSS138 state | ON | OFF | OFF |
| V(pgate) | ≈ 0 V (BSS138 connects it to ground) | 5 V (held by 100 kΩ pull-up) | 5 V (held by 100 kΩ pull-up) |
| P-FET Vgs (= pgate − 5 V) | ≈ −5 V | 0 V | 0 V |
| AO3401A state | ON | OFF | OFF |
| V(chg\_in) | ≈ 5.00 V (about 4.997 V) | 0 V | 0 V |
| Load current (chg\_in / 100 Ω) | ≈ 50 mA | 0 mA | 0 mA |
| Pull-up current (100 kΩ) | 50 µA (5 V / 100 kΩ) | 0 µA (5 V at both ends) | 0 µA |

Bonus: chg\_in in the OFF state if the P-FET's source and drain were swapped: ≈ 4.3–4.4 V, about 43 mA (why: the AO3401A's body diode points drain → source; swapped, it is forward-biased from the 5 V rail, so current bypasses the switch even when the MOSFET is off)

Circuit A, wire off, is OFF because: the 100 kΩ pull-down is the only connection left on the IRLZ44N gate. With no current through it, it holds the gate at 0 V, so Vgs = 0 (below the 1–2 V threshold), no channel forms, and no current flows through the heater.

Circuit B, wire off, is OFF because: the 100 kΩ pull-down holds the BSS138 gate at 0 V, so the BSS138 is off. With nothing pulling pgate down, the 100 kΩ pull-up holds it at 5 V, so the AO3401A has Vgs = 0, stays off, and the charger gets 0 V.

**Setup:** No hardware. Files: sim/d5\_heater.asc, sim/d5\_heater\_floating.asc, sim/d5\_charger.asc, sim/d5\_charger\_floating.asc. Datasheets: IRLZ44N, AO3401A (A2). Part models used (or substitutions): IRLZ44N → IRLZ\_SIM (generic VDMOS, Vto 1.5 V) ; AO3401A → AO\_SIM (generic p-channel VDMOS, Vto −0.9 V) ; BSS138 → BSS\_SIM (generic VDMOS, Vto 1.2 V). Firmware commit: n/a (no firmware yet).

**Datasheet notes (A3 method):**

| Find | IRLZ44N | AO3401A |
| --- | --- | --- |
| Vgs(th) min / max | 1.0 V min / 2.0 V max | −0.5 V min / −0.9 V typ / −1.3 V max |
| Rds(on) at the Vgs I'll use (3.3 V / −5 V) | 22 mΩ @ 10 V, 25 mΩ @ 5 V, 35 mΩ @ 4 V (table). Not specified at 3.3 V: estimate \~40–60 mΩ | 47 mΩ typ / 60 mΩ max @ Vgs = −4.5 V (table; closest row to my −5 V) |
| Max continuous drain current | 47 A (at T\_C = 25 °C, i.e. with heatsink; my 0.74 A is far below) | −4 A (my 50 mA test load is far below) |
| Max Vds | 55 V (circuit sees 3.7 V) | −30 V (circuit sees 5 V) |
| Max Vgs | ±16 V (gate sees 3.3 V) | ±12 V (gate sees −5 V) |

Updated ON-state V(drain) prediction with the real Rds(on): V(drain) = 0.736 A × \~0.05 Ω (IRLZ44N estimate at 3.3 V) ≈ 0.037 V. Still tiny, so the IRLZ44N works as a switch at 3.3 V.

**What I did:**

1. Learned M5 (gate, source, drain, Vgs, threshold, pull-down/pull-up) and worked through all six switch scenarios step by step.
2. Predicted every node voltage on paper for both circuits in three states: ON, OFF, control wire disconnected.
3. Read the IRLZ44N and AO3401A datasheets (A3 method) and updated the ON-state drain prediction with the real Rds(on).
4. Simulated Circuit A in LTspice (.op): ON, OFF, and wire off (d5\_heater\_floating.asc).
5. Simulated Circuit B in LTspice (.op): ON, OFF, and wire off (d5\_charger\_floating.asc), and compared every value with the predictions.

**What I observed:**

*Circuit A (LTspice .op)*

| Quantity | ON | OFF | Wire disconnected |
| --- | --- | --- | --- |
| V(gate) | 3.2967 | 0 | 0 |
| V(drain) | 0.0351739 | 3.7 | 3.7 |
| I(R\_heater) | 0.732965 | 7.40998e-12 | 7.40998e-12 |

*Circuit B (LTspice .op)*

| Quantity | ON | OFF | Wire disconnected |
| --- | --- | --- | --- |
| V(ngate) | 3.2967 | 0 | 0 |
| V(pgate) | 4.7694e-05 | 5 | 5 |
| V(chg\_in) | 4.99728 | 1.001e-09 | 1.001e-09 |
| I(R\_load) | 0.0499728 | 1.001e-11 | 1.001e-11 |

**Results:** Heater ON current 0.733 A, heater power 0.733² × 5 ≈ 2.69 W, FET dissipation 0.733 × 0.0352 ≈ 0.026 W (sim Rds(on) = 0.0352 / 0.733 ≈ 0.048 Ω). Charger ON load current 49.97 mA at chg\_in = 4.997 V. Both circuits OFF with the wire disconnected: yes (heater 3.7 V on drain, 7.4 pA; charger pgate 5 V, chg\_in 1 nV).

**Did it match my prediction?** Yes. Every state matched; ON values were within 0.5% (gate 3.2967 vs 3.297 V, charger 4.997 V and 49.97 mA as predicted). Heater current was 0.733 A vs 0.736 A predicted because the sim Rds(on) is about 0.048 Ω, not my 0.03 Ω placeholder; the datasheet-updated drain prediction (≈ 0.037 V) was close to the sim (0.035 V).

**Anomalies:** OFF-state currents were not exactly 0: 7.4 pA (heater) and 10 pA (charger), with chg\_in at 1 nV. This is the simulator's tiny leakage/conductance, effectively zero. ON-state heater current (0.733 A) was slightly below my placeholder prediction (0.736 A) because the sim Rds(on) is about 0.048 Ω, not 0.03 Ω; it sits inside my 40–60 mΩ datasheet estimate. Generic VDMOS models were used in place of IRLZ44N, AO3401A and BSS138. P-FET orientation was correct (no 4.3 V body-diode leak).

**Conclusion (1–2 sentences):** Both switches behave as predicted and fail to OFF: in Circuit A the 100 kΩ pull-down holds the IRLZ44N gate at 0 V, and in Circuit B the pull-down keeps the BSS138 off so the pull-up holds the AO3401A gate at 5 V. The IRLZ44N still switches the heater well at 3.3 V (about 35 mV drop), even though the datasheet only specifies Rds(on) down to 4 V.

**Next action:** S2 (C from Python pt 2) Thu Dec 3, 5:15–7:15 pm. When the Tier A parts arrive, measure the real IRLZ44N drain voltage at a 3.3 V gate and compare with 0.035 V.

**Explain-back (3 sentences from memory, no notes):**

1. A MOSFET is a switch controlled by the voltage between its gate and its source (called Vgs). In an N-channel MOSFET, when that voltage is above the threshold voltage, a channel forms between the drain and the source and current can flow.
2. In the heater circuit, if the control wire falls off, the 100 kΩ pull-down resistor is the only thing connected to the gate. With no current flowing through it, there is no voltage across it, so it holds the gate at 0 V, the MOSFET stays off, and the drain sits at 3.7 V.
3. The charger switch needs a BSS138 because a 3.3 V pin on the AO3401A's gate would give a Vgs of only −1.7 V, which would leave it partly on. Instead, the BSS138 pulls the gate to 0 V to turn it on, and when the BSS138 is off, the 100 kΩ pull-up resistor holds the gate at 5 V, so Vgs = 0 and the charger gets 0 V.

Checkpoint (both circuits OFF by default in simulation, and I can say why): **PASS**


## S2 — C from Python, part 2        Date: 2026-12-04 (setup + predictions Thu Dec 3)        Time: 4:36 pm-12:20 am

Goal: Use arrays, structs, enums, header/source files and `static`; build a two-file C program and get the laptop test harness printing ALL TESTS PASSED.

Requirements touched: None directly. Foundation for R1 firmware (ntc.c tested with this harness in D4) and the state machine (SystemState enum).

Predictions (written BEFORE starting):
- sizeof of an array of 5 floats will print: 20 bytes
- sizeof(temps) for 3 floats will print: 15 bytes
- 5/2 in C prints: 2
- Reading temps[3] (past the end) will: read the 4th value
- Calling a `static` function from another file will: result in an error
- c_to_k(25.0f) will print: 298.15

Setup: Laptop only. Compiler: wsl gcc (Route A). Files: firmware/logic/arrays.c, types_demo.c, mathutil.h, mathutil.c, main.c; firmware/tests/harness.h, test_mathutil.c. Firmware commit: 1ad98a3

What I did:
1. Arrays: wrote arrays.c, looped over 3 temps, printed the element count (sizeof(temps)/sizeof(temps[0])) and sizeof(temps).
2. struct + enum: wrote types_demo.c with a Reading struct (designated initializer) and a SystemState switch; changed s to STATE_FAULT to test, then back to STATE_HEATING.
3. Header + source + static: wrote mathutil.h (include guard), mathutil.c (static helper offset_k + public c_to_k), main.c; compiled both .c files together.
4. Test harness: typed harness.h from Appendix C, wrote test_mathutil.c, ran it, broke one value on purpose (255.15 -> 250.0), restored it.
5. Added the four build outputs to .gitignore, committed and pushed.

What I observed:
- arrays output: 21.0, 0.0, -18.0, count = 3, sizeof = 12 bytes
- temps[3] printed: a garbage value, with no error or crash
- types_demo output: "Temperature is: -10.0, Volts is: 3.70, Current in (mA): -500", then HEATING
- State changed to STATE_FAULT printed: FAULT
- main output: 298.15
- Calling offset_k() from main.c gave error: "implicit declaration of function 'offset_k'". main.c can't see it because it's static in mathutil.c and not in the header.
- test_mathutil (correct values): ALL TESTS PASSED
- test_mathutil (broken value): "FAIL line 6: got 255.150002, wanted 250.000000", then SOME TESTS FAILED

Results: Checkpoint (two-file program compiles and runs; harness prints ALL TESTS PASSED): PASS

Did it match my prediction?
- sizeof of 3 floats: predicted 15, actual 12. Each float is 4 bytes (3 x 4 = 12); I didn't use the 4-byte size.
- sizeof of 5 floats: predicted 20. Matches 5 x 4 bytes.
- 5/2 = 2: matches integer division from S1.
- temps[3]: partly right. C did read a "4th value" with no error, but it's whatever memory sits past the array, not real data. Python would raise an IndexError.
- static function from another file: matched; the build failed.
- c_to_k(25.0f): matched; printed 298.15 with %.2f (the float itself is 298.149994).

Anomalies:
- arrays.c, first attempt (Python habits):
  - Loop variable `i` not declared. C needs a type, so it became `for (int i = 0; ...)`.
  - Double brackets in `printf(("%.1f\n", temps[i]))` made the comma operator pass `temps[i]` as the format string. Fixed with a single pair of brackets.
  - Missing semicolons after two `printf` calls.
  - Printed the element count with `%.1f`. `sizeof` returns `size_t`, so it needs `%zu`.
  - Last `printf` had no `%zu` placeholder, so the size was never printed.
- types_demo.c, first attempt:
  - Wrote `struct Reading r`. The typedef already names the type, so it's just `Reading r`; `struct Reading` refers to a struct that doesn't exist.
  - Initializer `{r.temp_c = -10.0f, ...}` assigned into r while creating it. Fixed with a designated initializer `{.temp_c = -10.0f, ...}`.
  - printf used `temps_c, volts, current_ma` on their own. They live inside the struct: `r.temp_c, r.volts, r.current_ma`.
  - Step 11: changed `switch (s)` to `switch (STATE_FAULT)` instead of changing s. Printed FAULT, but -Wall flagged s as unused, and the switch no longer tested the real state. Fixed by setting `s = STATE_FAULT`.
- Two-file build: "gcc: fatal error: no input files". The command was cut short, so no .c files reached gcc. Rerunning it as one full line fixed it.
- Session slipped from Thu Dec 3 (5:15-7:15 pm) to Fri Dec 4 evening, running past midnight.

Conclusion (1-2 sentences): I can split C code into a header and source file, keep helpers private with static, and build a multi-file program from the command line. The laptop test harness works and catches a wrong value with the line number, so it's ready for ntc.c in D4.

Next action: D4 · pointers + ntc.c (uses this harness); reschedule before the Dec 8 finals freeze.

Explain-back (3 sentences from memory, no notes):
1. A header file is the promise of what functions a module offers, so other files can call them without seeing the code, and the include guard stops it being pasted in twice.
2. Marking a function static makes it private to its own .c file, so other files can't call it and internal helpers stay hidden behind the public functions.
3. A C array can't grow because its size is fixed when it's declared and the memory is set aside once, and unlike Python, reading past the end gives garbage instead of an error.

## M4 (first half) — GPIO + UART videos        Date: 2026-12-06        Time: 2:45 pm-3:17 pm

Goal: Watch the Controllers Tech GPIO and UART lessons so I can configure PB0 (output), PB1 (input) and USART2 at 115200 in S5.

Requirements touched: None directly. Groundwork for S5 (CubeIDE project + pin config) and W2 (blink + serial printing).

Predictions (written before watching):
- A function that turns an LED on needs: the state of the LED and the pin number
- Time to send 10 characters at 115200 baud: no idea
- PWM frequency = timer clock ÷ ((prescaler + 1) × (period + 1))
= 84,000,000 ÷ (84 × 1000) = 1,000 Hz (1 kHz).
The prescaler divides 84 MHz down to 1 MHz (1 tick = 1 µs). The counter counts 0–999, so one PWM cycle = 1000 µs = 1 ms. Duty cycle resolution = 1000 steps (0.1% each).

Setup: Laptop only, no board. Resources: Controllers Tech "STM32 Blink LED — First Project with CubeMX and CubeIDE" (Nucleo-F446RE) and "STM32 UART #1: Configure & Transmit Data in Blocking Mode". Worksheet: Claude Doc "Cold Cell M4 · GPIO + UART Videos Worksheet". No code, no commit.

What I did:
1. Wrote predictions P1–P2.
2. Watched the GPIO / LED-blink lesson.
3. Watched UART Part 1 only (skipped interrupt/DMA parts).
4. Explain-back from memory (E1–E4), then checked against the answer key and fixed gaps.

What I observed (video question answers filled in by Claude from the lessons; I reviewed them):
- Output pin: click the pin in the CubeMX Pinout view → GPIO_Output; CubeMX writes the setup into `MX_GPIO_Init()`.
- Input pin (not in the video): click the pin → GPIO_Input, pick pull-up / pull-down / no pull under System Core → GPIO.
- `HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET)`: port, pin, state. `GPIO_PIN_RESET` = off.
- `HAL_GPIO_TogglePin(port, pin)` flips the output (video uses it + `HAL_Delay()` for equal on/off). `HAL_GPIO_ReadPin(port, pin)` returns `GPIO_PIN_SET` or `GPIO_PIN_RESET`.
- PA5 = port A, pin 5 = the Nucleo's green user LED (LD2).
- Baud rate: Connectivity → USART2 → Asynchronous → Parameter Settings → 115200, 8 bits, no parity, 1 stop.
- `HAL_UART_Transmit(&huart2, msg, strlen((char *)msg), 1000)`: handle, data pointer, number of bytes, timeout in ms.
- Blocking = the call doesn't return until every byte is sent or the timeout runs out; timeout stops it hanging forever (`HAL_TIMEOUT`).
- USART2 (PA2/PA3) goes through the on-board ST-LINK as a virtual COM port over the same USB cable.

Results: Checkpoint (both videos watched, notes written, explain-back checked): PASS. Explain-back score: 2 right (E1, E4), 2 partly right (E2, E3).

Did it match my prediction? P1 mostly: pin and state were right, but WritePin also needs the port (`GPIOA`), because the same pin number exists on several ports. P2: 10 characters = 100 bits at 115200 bits/s ≈ 0.87 ms.

Anomalies:
- The video uses a Nucleo-F446RE, so the clock screens won't match my F401RE exactly; the GPIO steps are the same.
- A UART string needs `\r\n` at the end or the terminal won't start a new line.
- Numbers must be turned into text (e.g. `sprintf`) before transmitting.

Conclusion: I know how to set up an output, an input and USART2 in CubeMX and what WritePin/TogglePin/ReadPin and blocking Transmit do. The gaps were the 8N1 byte-rate maths and the reason for the USER CODE markers.

Next action: S5 · first firmware (CubeIDE project, configure Section 2.4 pins, build with no board), Sun Dec 6, 3:15–5:15 pm. Questions to bring: which pull setting for PB1 given the circuit's own resistors; how to print a float over UART (W2 "Use float with printf").

Explain-back (from memory, no notes; corrections after the check):
1. `HAL_GPIO_WritePin` needs: the port, pin, and state. ✔
2. "115200 baud, 8N1" means: how many bits it can send and how fast. → Correction: 115200 bits/s; 8 data bits, no parity, 1 stop bit + 1 start bit = 10 bits per byte ≈ 11,520 bytes/s.
3. Code goes between `USER CODE BEGIN`/`END` because: it must go between the beginning and ending of code. → Correction: CubeMX regenerates the files whenever the config changes; only code between the markers survives.
4. While `HAL_UART_Transmit` runs, the program is doing: nothing. ✔ (It waits until all bytes are sent or the timeout, then returns `HAL_OK` / `HAL_TIMEOUT`.)

## S5 — Your first firmware, on your laptop        Date: 2026-12-06        Time: 3:25 pm-5:10 pm

Goal: Create a STM32CubeIDE project for the NUCLEO-F401RE, configure every Section 2.4 pin (two analog inputs, TIM3 CH1 PWM on PA6, USART2 at 115200, PB0 output, PB1 input, I2C1, watchdog), generate the code and build it with no board attached.

Requirements touched: Foundation for all firmware: R1 (thermistor inputs PA0/PA1), heater PWM (PA6), charge lockout default-off (PB0 low), INA219 over I2C1, watchdog (fault handling).

Predictions (before opening CubeMX):
- Errors on the first build: forget to set pin number
- My code will live in: `stm32f4xx_hal_msp.c`
- Section 2.4 pins that will clash with a board default: none
- PWM frequency with prescaler 83, period 999: no idea

Setup: Laptop only, no board. STM32CubeIDE 2.x + standalone STM32CubeMX 6.18.1, STM32Cube FW_F4 V1.28.3. Workspace `C:\Users\allan\cold-cell\firmware`, project `cold_cell_fw`. Firmware commit: 55dbcfd

What I did:
1. Created the project from the Board Selector (NUCLEO-F401RE), default peripherals on, in standalone STM32CubeMX (CubeIDE 2.x no longer includes it); imported into CubeIDE to build.
2. Clock: HCLK = 84 MHz (APB1 timer clock also 84 MHz).
3. PB0 GPIO_Output, initial level Low, label CHG_EN. PB1 GPIO_Input, no pull, label USB_PRESENT.
4. PA0/PA1 as ADC1_IN0/IN1; ADC1 scans 2 conversions (IN0 then IN1), 84-cycle sampling.
5. TIM3 CH1 PWM on PA6, prescaler 83, period 999: 84 MHz ÷ (84 × 1000) = 1 kHz.
6. USART2 asynchronous, 115200 8N1 on PA2/PA3 (board default).
7. I2C1 on PB6 (SCL) / PB7 (SDA), 100 kHz.
8. IWDG activated (prescaler 4, reload 4095 ≈ 0.5 s timeout); `HAL_IWDG_Refresh(&hiwdg)` in the main loop.
9. Generated code, built, read the USER CODE markers, did the regenerate test, rebuilt after the fixes.

What I observed:
- Pins that landed somewhere else at first and had to be moved: 0
- Build console last line: Build Finished. 0 errors, 0 warnings (first build and rebuild after fixes)
- `.elf`: firmware/cold_cell_fw/Debug/cold_cell_fw.elf, 919,256 bytes (mostly debug info)
- PB0 in `MX_GPIO_Init()`: `HAL_GPIO_WritePin(CHG_EN_GPIO_Port, CHG_EN_Pin, GPIO_PIN_RESET)`, push-pull, no pull → charger OFF at power-up
- USER CODE markers in `main.c`: `Includes` = my #include lines · `PV` = my global variables · `BEGIN 2` = runs once after setup · `BEGIN WHILE` / `BEGIN 3` = runs forever in the main loop · also `BEGIN 0` / `BEGIN 4` for helper functions and an Init 0/1/2 pair inside every `MX_..._Init()` (33 BEGIN markers)
- Regenerate test: the comment inside BEGIN 2/END 2 survived; the comment just above BEGIN 2 was deleted when CubeMX regenerated `main.c`

Results: Checkpoint (0 errors; pin table matches Section 2.4): PASS

Did it match my prediction? Errors: expected a mistake like a forgotten pin; got 0 errors, 0 warnings. File: guessed `stm32f4xx_hal_msp.c`, but my code goes in `main.c`; the msp file holds CubeMX's low-level pin and clock setup per peripheral. Clashes: predicted none, correct. PWM: no idea beforehand; it's 1 kHz.

Anomalies:
- PB1 (USB_PRESENT) set to no pull for now. Revisit when the USB-present circuit is wired.
- STM32CubeIDE 2.x has no "STM32 Project" wizard: CubeMX is a separate app. Created/generated in CubeMX, imported into CubeIDE.
- CubeMX Toolchain / IDE defaulted to EWARM (IAR); changed to STM32CubeIDE before generating.
- TIM3 period first left at default (65535, ~15 Hz); set to 999 for 1 kHz.
- ADC1 first converted only IN0. FIXED same session: scan mode, 2 conversions (Rank 1 = IN0/PA0, Rank 2 = IN1/PA1), sampling raised from 3 to 84 cycles (3 is too short for a 10 kΩ divider).
- IWDG was on with no refresh. FIXED same session: `HAL_IWDG_Refresh(&hiwdg)` added inside USER CODE BEGIN 3. Rebuilt after both fixes: 0 errors.
- CubeIDE created `firmware/.metadata/`; it and `Debug/`/`Release/` are now in `.gitignore`.

Conclusion: The NUCLEO-F401RE project is configured with every Section 2.4 pin, reads both thermistor channels, refreshes the watchdog, and builds with 0 errors and 0 warnings, so the firmware skeleton is ready for W2. Main lessons: the new CubeMX-then-CubeIDE workflow, and checking generated settings (toolchain, timer period, ADC sampling) instead of trusting defaults.

Next action: Mon Dec 7: S7 heater loop in Simulink + résumé v2, 6:15–7:55 pm. Firmware next: W2 (flash blink + serial printing) Wed Dec 23.

Explain-back (from memory; corrections after the check):
1. CubeMX generates the setup code for the clock, pins and peripherals (the `MX_..._Init()` functions), and my code must go between the USER CODE markers because CubeMX rewrites everything outside them when it regenerates. (Drafted by Claude.)
2. PB0 starts Low because that is when the LED turns on. → Correction: PB0 is CHG_EN, not the LED (that's PA5). It starts Low so the charger stays OFF until the firmware has checked the cell is warm enough.
3. The watchdog will reset the board unless I say so, which protects the cell because no clue. → Correction: it resets unless the main loop calls `HAL_IWDG_Refresh()` about every 0.5 s. If the program freezes, the reset puts PB0 back to Low (charger OFF) and stops the heater instead of leaving them stuck on.

## S7 — The heater loop in Simulink        Date: 2026-12-07        Time: 5:20 pm-8:15 pm

Goal: Model the cell + heater as a first-order thermal plant in Simulink (Blueprint Appendix B), tune a PI controller, and confirm overshoot under 2 °C with C and R_th each at 50% and 150%.

Requirements touched: R5 (±1 °C hold, overshoot ≤ 2 °C): simulation only; hardware verification is W11.

Predictions (before building; P4–P7 worked through with Claude):

| # | Quantity | Prediction | Simulink result | Match? |
|---|---|---|---|---|
| P1 | τ = R_th × C | 675 s (11.25 min) | Open-loop T(675 s) = 10.48 °C, the 63% point | ✓ |
| P2 | Power to hold +8 °C | 1.2 W (44% duty of 2.7 W) | Heater settles at 1.2 W | ✓ |
| P3 | Ceiling at 2.16 W | 22.4 °C | Open-loop final T 22.40 °C | ✓ |
| P4 | Time to +8 °C at full power | ≈ 547 s (9.1 min) | Crossed +8 °C at ≈ 550 s (windup run) | ✓ |
| P5 | Cases that can't reach +8 °C | The three R_th = 7.5 cases (2.4 W > 2.16 W), level off at 6.2 °C; C only sets speed | All three settle at 6.2 °C, whatever C | ✓ |
| P6 | Overshoot, separate Saturation | More than 2 °C | 7.80 °C | ✓ |
| P7 | τ range, stop time | 169–1,519 s; 8,000 s | Slowest case settled well before 8,000 s | ✓ |

Setup: MATLAB/Simulink, laptop only. Models `sim/s7_heater_loop.slx` (closed loop, fixed-step ode4, 1 s) and `sim/s7_heater_open_loop.slx` (verified plant) · parameters `sim/s7_params.m` · sweep script `sim/s7_sweep.m` · plots `sim/s7_windup.png`, `sim/s7_sweep.png` · commit 10dc13f

Parameters: C = 45 J/K · R_th = 15 K/W · P_max = 2.16 W (0.8 × 2.7 W) · T_amb = −10 °C · T_set = +8 °C · T(0) = −10 °C · stop time 8,000 s

What I did:
1. Watched T1: "What is PID Control? Understanding PID Control, Part 1" (MATLAB Tech Talks, Brian Douglas).
2. Hand predictions P1–P7.
3. Wrote `s7_params.m` and built the Appendix B plant: Pmax constant → Sum → 1/C → Integrator (IC = Tamb), with (T − Tamb) → 1/Rth fed back. Open-loop check at 2.16 W.
4. Closed the loop the Blueprint way: Tset − T → PI (P = 1, I = 0.005) → separate Saturation (0–Pmax) → plant. Logged heater power.
5. Removed the separate Saturation; used the PID block's own 0–Pmax output limit with clamping anti-windup; re-ran with the same gains.
6. Tried the PID Tuner at two response times and compared each in the full model; kept the hand gains.
7. Switched the solver to fixed-step ode4, 1 s (variable-step runs were very slow near the power limits).
8. Ran the 3 × 3 sweep with `s7_sweep.m` (written with Claude), exported plots, logged anomalies and ADR-03, committed 10dc13f.

What I observed:
- Open-loop check: T(675 s) = 10.4805 °C (hand 10.4807) · final 22.3998 °C (hand 22.4): within 0.001 °C.
- Windup run (separate Saturation, P = 1, I = 0.005): heater at 2.16 W for 1,069.6 s, about 523 s after T passed +8 °C · peak 15.80 °C at ≈ 1,080 s · overshoot 7.80 °C · power then dipped to ≈ 0.3 W near 1,200 s before settling at 1.2 W.
- Clamping, same gains: overshoot −2.2×10⁻¹⁴ ≈ 0 °C · reaches 8 ± 0.1 °C in ≈ 838 s · no oscillation · steady 8.000 °C with 1.2 W.
- PID Tuner: 0% overshoot at every response time (linear first-order plant). Full model: run 1 P = 0.0695, I = 0.000309 → 2.49 °C, 720 s; run 2 P = 0.154, I = 0.000796 → 1.59 °C, 577 s.

Results: final gains (port to C in W10, Jan 10):

| Kp (W/K) | Ki (W/(K·s)) | Kd | Form | Output limits | Anti-windup | Source |
|---|---|---|---|---|---|---|
| 1 | 0.005 | 0 | Parallel PI | 0 – 2.16 W | Clamping | Hand gains (tuner gains rejected) |

Sweep (final gains):

| C (J/K) | R_th (K/W) | τ (s) | Power to hold +8 °C (W) | Reaches +8 °C? | Overshoot (°C) | Time to +8 °C ± 0.1 (min) | Final T (°C) |
|---|---|---|---|---|---|---|---|
| 22.5 | 7.5 | 168.75 | 2.4 | No | None (peaks 1.8 below) | Never | 6.2 |
| 22.5 | 15 | 337.5 | 1.2 | Yes | ≈ 0 | 11.28 | 8.0 |
| 22.5 | 22.5 | 506.25 | 0.8 | Yes | ≈ 0 | 8.85 | 8.0 |
| 45 | 7.5 | 337.5 | 2.4 | No | None (peaks 1.8 below) | Never | 6.2 |
| 45 | 15 | 675 | 1.2 | Yes | ≈ 0 | 13.82 | 8.0 |
| 45 | 22.5 | 1012.5 | 0.8 | Yes | ≈ 0 | 10.40 | 8.0 |
| 67.5 | 7.5 | 506.25 | 2.4 | No | None (peaks 1.8 below) | Never | 6.2 |
| 67.5 | 15 | 1012.5 | 1.2 | Yes | 0.007 | 16.55 | 8.0 |
| 67.5 | 22.5 | 1518.75 | 0.8 | Yes | 0.057 | 13.52 | 8.0 |

Results: Checkpoint (stable, overshoot under 2 °C in all 9 cases, plot exported): PASS with anomaly (max overshoot 0.057 °C; the three R_th = 7.5 cases can't reach +8 °C because of the 2.16 W cap; see ADR-03)

Did it match my prediction? All seven ✓. P6 was the big one: the separate Saturation block overshot 7.80 °C, and the heater stayed maxed out for about 523 s after T had already passed +8 °C, which I didn't expect.

Anomalies:
- Windup with the Blueprint's separate Saturation block: 7.80 °C overshoot; fixed by the PID block's own 0–2.16 W limit with clamping (≈ 0 °C).
- R_th = 7.5 K/W: needs 2.4 W vs the 2.16 W cap; levels off at 6.2 °C. Not fixable by tuning (ADR-03).
- PID Tuner showed 0% overshoot at every response time, but its gains overshot 1.6–2.5 °C in the full model: it designs for the linear plant and ignores the power limit.
- Variable-step solver crawled near the power limits; fixed-step ode4 at 1 s (the firmware tick) runs in seconds with no loss of accuracy (τ ≥ 169 s).

Decision: ADR-03 (heater power vs worst-case R_th) in `docs/decisions.md`. Chose (e): defer until W9 (Jan 9); keep the 0.8 duty cap and current foam, re-run the sweep with measured C and R_th, then pick a higher duty cap or more insulation only if the worst case still can't reach +8 °C.

M7 exit test (from the guide's answer key):
- Too much gain: T oscillates around +8 °C and heater power flips between 0 and 2.16 W.
- Too little integral: T settles below +8 °C or creeps up very slowly.
- Windup: power stuck at the limit long after the target, then a big overshoot and slow return (my Task 4 run).

Conclusion: The plant model matches hand calculations to within 0.001 °C, and a PI controller (P = 1, I = 0.005) with clamping anti-windup keeps overshoot under 0.06 °C across ±50% in C and R_th. Main lessons: the actuator limit must live inside the PID so the integrator knows about it, and a linear tuner can't be trusted once the heater saturates.

Next action: D5 concepts review Tue Dec 8, 10:15 am · résumé v2 bullet · D4 + W1 Tue Dec 22 (M1 completes with D4) · W9 (Jan 9): measured C and R_th into `s7_params.m`, re-run `s7_sweep.m`, close ADR-03 · W10 (Jan 10): port P = 1, I = 0.005 with clamping to `pid.c`.

Explain-back:
1. The cell behaves like an RC circuit with τ = R_th × C = 675 s, so it warms along a capacitor-charging curve, 63% of the way to its ceiling (T_amb + P × R_th = 22.4 °C) after one τ, and holding +8 °C takes a steady 1.2 W just to replace the heat leaking out.
2. Integral windup happened because the separate Saturation block hid the 2.16 W limit from the PID, so the integrator kept adding up error for the whole warm-up and kept the heater maxed out long after T passed +8 °C; clamping fixes it by freezing the integral whenever the output is at its limit and the error would push it further.
3. Across the ±50% sweep, overshoot stayed under 0.06 °C, except the three R_th = 7.5 K/W cases couldn't reach +8 °C because holding it needs 2.4 W and the duty cap only allows 2.16 W, so they level off at 6.2 °C.


## W1 — Meet your hardware        Date: 2026-12-24        Time: 14:08-16:05

Goal: Check every part, prove the multimeter works, and confirm that a 10 k / 10 k divider gives about half the supply.

Requirements touched: None directly. Groundwork for R1 (temperature) and R2 (voltage and current).

Predictions (written before measuring):

| Quantity | Prediction |
|---|---|
| 3.3 V pin | 3.3 V |
| 10 k / 10 k divider output | 1.65 V |
| Divider current | 0.165 mA |
| Good 1% 10 k resistor | 9.90 to 10.10 k |

Setup: NUCLEO-F401RE on laptop USB, breadboard, M3800 multimeter. No battery, no soldering, no firmware written. Photo: `docs/photos/w1_divider.jpg`

DigiKey order: sales order 103682254, Web ID 380643056, C$78.10, FedEx International Priority, arrived 2026-12-22.

What I did:

1. Set up the bench, re-read the safety rules and wrote predictions.
2. Counted all parts against Appendix A.
3. Tested the multimeter on open probes, touching probes and a new AA battery.
4. Read the colour bands on six resistors, then measured them.
5. Checked for a short with the power off, then measured the Nucleo 3.3 V pin.
6. Built a 10 k / 10 k divider on the breadboard and measured it.

What I observed:

Parts: all DigiKey, AliExpress and Canadian Tire parts present, none damaged. Heater transistor is marked IRLZ44N. INA219 shunt is marked R100; its header pins are loose and need soldering.

| Multimeter test | Reading |
|---|---|
| 20K ohm range, probes apart | OL |
| 200 ohm range, probes together | 0.4 Ω |
| New AA battery | 1.63 V |
| AA battery, probes swapped | -1.63 V |

| Resistor | Measured | Error |
|---|---|---|
| 100 Ω | 98.9 Ω (99.3 on screen - 0.4 leads) | -1.1% |
| 220 Ω | 219 Ω | -0.45% |
| 1 k | 987 Ω | -1.3% |
| 10 k (R1) | 10.00 k | 0% |
| 10 k (R2) | 10.00 k | 0% |
| 100 k | 100.4 k | +0.4% |

| Circuit reading | Value |
|---|---|
| Steady beep between 3V3 and GND, power off | No |
| 3V3 to GND | 3.31 V |
| Across R1 | 1.64 V |
| Divider output, 20 V range | 1.66 V |
| Divider output, 2 V range | 1.659 V |

Results:

- Updated prediction from measured values: 3.31 V x 10,000 / 20,000 = 1.655 V
- Measured output: 1.659 V, error +0.24%
- Kirchhoff check: 1.64 V + 1.66 V = 3.30 V against a 3.31 V supply (difference is rounding)
- Divider current, calculated and not measured: 3.31 V / 20 kΩ = 0.166 mA

**Checkpoint (within 2% of prediction): PASS**

Main sources of error: resistor tolerance (up to about ±1% on the output); meter resolution (0.01 V on the 20 V range, 0.001 V on the 2 V range); meter loading (about 0.05-0.5% low, assuming a 1-10 MΩ meter). Meter accuracy not looked up for this model.

Did it match my prediction? Yes. The supply was 3.31 V (+0.3%). The divider was +0.5% from my first prediction of 1.65 V and +0.24% from the updated 1.655 V. Most of the first gap came from the supply being 3.31 V instead of 3.30 V.

Anomalies:

1. On Dec 23 the meter read 0.53 with probes apart and 0.46 on a 10 k resistor (20K range). Today it gave one odd 0.03, then read correctly. Cause not found.
2. A test jumper joined the 3.3 V row to the GND row, which is a short. Found from a photo and fixed before the USB was plugged in.
3. The first 3V3 reading was 0.01 V because the probes were not touching the wire tips properly. With good contact it read 3.31 V.
4. The 100 Ω and 1 k resistors read 1.1% and 1.3% low, just outside their 1% rating. Meter error could explain it.

Conclusion: All parts are here and the multimeter now reads volts and ohms correctly. The divider gave 1.659 V, within 0.24% of prediction, so W1 passes.

Next action: W2, First light (Dec 26). Get a heatproof tile before W3 (Dec 27). Solder the INA219 header pins before W5 (Dec 29). Recheck the meter on a 10 k resistor at the start of W3 and W5.

Explain-back:

1. The output is half because the two equal resistors in series add up to 20,000 ohms and carry the same current, so by V = IR each 10,000 ohm resistor takes half of the voltage.
2. I check with the power off first because if a wire accidentally connects 3.3 V to ground, the current would be super big and fry the parts.
3. On Dec 23 my meter read 0.46 on a 10 k resistor, which was wrong, but today it read 10.00 k on a 10 k resistor and 1.63 V on a new AA battery, so I could trust its volts and ohms readings for the rest of the session.

Help from Claude: session guide, finding CN6, breadboard layout, spotting the jumper short in my photo, checks for the 0.01 V reading, error calculations, and drafting the reflection notes from my readings. Claude edited explain-back sentence 1, gave a fill-in frame for sentence 2 and wrote sentence 3. The measurements are mine.



## W2 — First light        Date: 2026-12-26        Time: 12:10-16:00

Goal: Get my own firmware running on the Nucleo: blink the LED, then print a counter and a float to my laptop once a second.

Requirements touched: None directly. Groundwork for R4 (logging) and R8 (watchdog).

Predictions (all guessed, written before the test):

| # | Question | My prediction |
|---|---|---|
| P1 | Blinks per second with a 500 ms toggle | 10 |
| P2 | Blinks in 30 s | 10 |
| P3 | Time for one character at 115200 baud | 100 µs |
| P4 | Time for the 18-character line | 100 ms |
| P5 | What the terminal shows at 9600 baud | Error |
| P6 | What `%.3f` prints with float support off | Number with three decimal places |
| P7 | Counter rise in 60 s | 300 |
| P8 | Loop stops for 2 s with the watchdog on | IDK |

Setup: NUCLEO-F401RE on laptop USB (COM3, 115200 baud), project `cold_cell_fw`, pyserial miniterm in PowerShell. No battery, breadboard or soldering.

What I did:

1. Wrote predictions, then built the unchanged S5 project.
2. Blinked LD2 (PA5) with `HAL_GPIO_TogglePin` and `HAL_Delay(100)`.
3. Replaced the delay with a `HAL_GetTick()` check every 500 ms, so the loop never stops.
4. Wrote `__io_putchar` so that `printf` sends text over USART2, and printed a start-up message.
5. Printed a counter and the running time once a second, first with float support off, then on.
6. Checked the counter against my phone's stopwatch.
7. Added `HAL_Delay(2000)` on purpose to trigger the watchdog, then removed it.

What I observed:

| Test | Result |
|---|---|
| LD2 before flashing | Already blinking (not my code) |
| `HAL_Delay(100)` version | About 5 blinks per second |
| 500 ms `HAL_GetTick()` version | 30 blinks in 30 s |
| Restarted after RESET and after a replug | Yes, both times |
| Start-up message at 115200 baud | `Cold Cell W2 boot` |
| Same message at 9600 baud | `E` |
| Counter rise in 60 s | 60, none skipped |
| Start-up messages in 10 s with the loop frozen | 19 |

Terminal output, float support off:

```
n=54, t= s
```

Terminal output, float support on:

```
n=62, t=62.000 s
n=63, t=63.000 s
n=64, t=64.000 s
```

| Build | Program size (`text`, bytes) |
|---|---|
| S5 project, unchanged | 13592 |
| Counter and float, float support off | 19732 |
| Counter and float, float support on | 29020 |

Results:

- Delay for a chosen blink rate: delay in ms = 1000 / (2 x blinks per second), so 5 per second needs 100 ms.
- Float printing costs 29020 - 19732 = 9288 bytes of flash.
- Watchdog limit, calculated: 4096 x 4 / 32000 Hz = 0.512 s, or 19.5 restarts in 10 s. Measured 19, which is about 0.53 s each.

**Checkpoint (LED blinks and numbers appear on my laptop): PASS**

Main sources of error: counting blinks and messages by eye; starting and stopping the stopwatch by hand (about ±1 count); the watchdog's own clock is not very accurate.

Did it match my prediction?

| # | Result | Why |
|---|---|---|
| P1 | Wrong | One blink needs two toggles: 500 + 500 ms = 1 s, so 1 per second |
| P2 | Wrong | 1 per second x 30 s = 30. Measured 30 |
| P3 | Close | 10 bits / 115200 = 86.8 µs. Calculated, not measured |
| P4 | Wrong | 18 x 86.8 µs = 1.56 ms. Calculated, not measured |
| P5 | Partly right | The output was wrong, but there was no error message |
| P6 | Wrong | The number was missing until float support was turned on |
| P7 | Wrong | The counter adds 1 per second, so 60. Measured 60 |
| P8 | Not answered | The chip restarted about every 0.5 s |

Anomalies:

1. The first Task 3 build failed because I typed the placeholder words `port`, `pin` and `milliseconds` as they were. Fixed by using `LD2_GPIO_Port`, `LD2_Pin` and 100.
2. I deleted the `while` loop's closing brace by accident, which gave 8 errors and 14 warnings. Adding one `}` fixed it.
3. I misspelled `printf` as `prinf`, which gave an "implicit declaration" error.
4. My first draft of the print `if` reused `last_blink` and `BLINK_MS`, so the counter would have stayed at 0. Caught before building. Each job needs its own timer.
5. Windows Security appeared to block STM32CubeIDE. I fixed it, but did not record the message or the fix.
6. CubeIDE showed an update page the first time I clicked Run.

Conclusion: My own firmware now runs on the Nucleo and reports to my laptop over USB, with 30 blinks in 30 s and 60 counts in 60 s. Freezing the loop on purpose made the watchdog restart the chip 19 times in 10 s, close to the 19.5 calculated.

Next action: D4, pointers and `ntc.c` (Sun Dec 27, 7:45 am), then W3, Reading temperature (10:00 am). Get a heatproof tile, ice and a small zip-top bag before W3. Recheck the meter on a 10 k resistor at the start of W3. Solder the INA219 header pins before W5 (Dec 29).

Explain-back (corrections after the check):

1. A character goes from `printf` in my C file to PowerShell on my laptop screen, sent bit by bit. → Added: `printf` hands each character to `__io_putchar`, which sends it out of USART2 to the ST-LINK chip, then over USB to COM3.
2. `HAL_GetTick()` is better because it lets my microcontroller run other things, while `HAL_Delay()` would lock my STM32 in place until the time is up.
3. I didn't know what the watchdog does. My guess was a gate that makes sure I do not meet something. → Correction: it is a countdown timer of about 0.5 s that restarts the chip if it reaches zero. My loop must call `HAL_IWDG_Refresh()` before then to reset it.

Help from Claude: Guided the process and explained concepts and code to me

## D4 — Pointers and the thermistor module
Date: Sun Dec 27, 2026    Time: 2:07 pm – about 6:00 pm

**Goal:** Learn how pointers let a function change my variable, then write and test ntc.c so it turns ADC counts into °C and flags a shorted or unplugged thermistor.

**Requirements touched:** R1 (temperature measurement and out-of-range faults)

**Predictions**

| Question | First guess | After the lesson | Result |
|---|---|---|---|
| n = 5 after broken(n) | 10 | 5 | 5 |
| n = 5 after double_it(&n) | 25? | 10 | 10 |
| 2048 counts | 25 °C | 25.84 °C | 24.99 °C |
| 3156 counts | 0 °C | -0.25 °C | within 0.1 of 0 °C |
| Unplugged thermistor | 0 counts | 0 counts | Not measured yet; expect about 4095, check in W3 |

**Setup:** Laptop only, gcc in WSL. No hardware.

**What I did**
1. Wrote pointers.c to compare passing a copy with passing an address.
2. Created ntc.h and ntc.c with ntc_valid and ntc_to_celsius.
3. Chose fault limits of 500 and 3900 counts. Both are outside the required range (815 to 3740), with room for noise.
4. Ran seven checks in test_ntc.c, then broke one on purpose.

**What I observed**
- pointers.c: 5 after broken, 10 after double_it
- test_ntc: ALL TESTS PASSED
- With a wrong expected value: FAIL line 7: got 24.989014, wanted 30.000000. It passed again after I changed it back.

**Results:** 2048 counts gives 24.99 °C. Hand calculation at 3156 counts: R is about 33,610 Ω.

**Checkpoint:** PASS

**Did it match my prediction?** Both pointer answers were right after the lesson. My temperature estimates were off by about 0.8 °C and 0.3 °C. I had the unplugged reading wrong.

**Anomalies:** The first compile of ntc.c could not find ntc.h. It compiled after I fixed that.

**Conclusion:** The thermistor code works on my laptop for known values and rejects both fault cases. It has not been tested on hardware yet.

**Next action:** W3, run ntc.c on the Nucleo with real thermistors.

**Explain-back:** & gives the address of a variable. double_it changed n because it changed the value at the original address, while broken only made a copy and changed the copy. ntc_valid has to run first to check that the reading can be trusted, because at 4095 the formula divides by zero.

**Help from Claude:** Explained the concepts and code, corrected my code for pointers.c, ntc.h, ntc_valid and test_ntc.c, and guided me through each line of ntc_to_celsius.

## W3: Reading temperature    Date: Dec 29, 2026    Time: about 3:15 pm to 12:35 am, with breaks

**Goal:** Read real temperatures from two thermistors and prove the code catches a broken sensor.

**Requirements touched:** R1 (temperature accuracy). In progress: needs the W4 calibration and a check against a proper thermometer.

**Predictions**

| # | Prediction | Result |
|---|---|---|
| P1 | Pot in the middle: 1.65 V, 2048 counts | 1.67 V, 2072 counts |
| P2 | Thermistor at 21 °C: 2234 counts | 2245 (cell) and 2235 (amb) |
| P3 | Pinched bead: first guess up, after the lesson down | Down, 2245 to 1832 |
| P4 | Wire out: 4095, FAULT | 4093, FAULT |
| P5 | Shorted: 0, FAULT | 1 to 2, FAULT |
| P6 | Averaging 16 readings leaves about 2 counts of jump | 1 to 3 counts over three readings |
| P7 | Without a watchdog, a frozen program could leave the heater on | Not tested in W3 |

**Setup:** NUCLEO-F401RE at 115200 baud. Two Eaton 10 kΩ thermistors (Beta 3950), each with a 10 kΩ resistor to 3V3 and a 100 nF capacitor to GND. Cell sensor on A0, ambient sensor on A1. Photos in `docs/photos`: `w3_wiring.jpg`, `w3_thermistor.jpg`, `w3_ina219_pins.jpg`, `w3_tinned_wires.jpg`.

**What I did**
1. Soldered 22 AWG leads to both thermistors and insulated the joints with heat-shrink.
2. Soldered the INA219 header pins for W5 and checked them for shorts.
3. Read a potentiometer with the ADC and compared it with my multimeter.
4. Wired both thermistor dividers and linked my tested `ntc.c` into the CubeIDE project.
5. Pinched, cooled, unplugged and shorted thermistor 1.

**What I observed**

Thermistor resistances, measured together: 11.57 kΩ and 11.97 kΩ. Both stayed steady when I bent the wires.

| Potentiometer | Counts | Nucleo (V) | Meter (V) | Difference (V) |
|---|---|---|---|---|
| Near one end | 1 | 0.001 | 0 | 0.001 |
| Middle | 2072 | 1.67 | 1.67 | 0.00 |
| Near the other end | 4093 | 3.298 | 3.31 | 0.012 |

| Test | Cell counts | Printed |
|---|---|---|
| Room (thermostat 21 °C) | 2245 | 20.71 °C (amb 2235, 20.92 °C) |
| Pinched | 1832 | 29.83 °C |
| Cold (no ice available) | 2738 | 10 °C |
| Wire out | 4093 | FAULT |
| Shorted | 1 to 2 | FAULT (amb did not change) |
| Back to normal | not recorded | 21 °C |

**Results:** The ADC agrees with the multimeter within 0.012 V. The two sensors agree within 0.21 °C, and both are within 0.3 °C of the house thermostat, which is only a rough reference.

**Checkpoint: PASS.** Sensible temperatures, and both fault cases caught.

**Did it match my predictions?** Yes, apart from my first guess on P3. A warmer thermistor has less resistance, so the counts go down.

**Anomalies:** CubeIDE could not start its GDB server ("TCP port 61234 not available"). Changing the port to 3333 in Run Configurations fixed it.

**Conclusion:** Both sensors read believable temperatures, and the code prints FAULT for a broken wire or a short.

**Next action:** W4, ice-bath calibration.

**Explain-back**
- `read_counts` takes addresses because it has to change the original variable, not a copy of it.
- `print_temp` calls `ntc_valid` first because it has to check that the value is in range.
- The watchdog restarts the chip in case the code freezes, and the heater needs it so that it doesn't overheat.
- Soldering requires patience and time, and sometimes the smaller the amount the better.

**Help from Claude:** Taught the lessons behind the predictions, coached the soldering and wiring from my photos, and helped creat the structure for my code for `read_counts` and `print_temp`. I wrote the lines for the second sensor and for FAULT, with corrections. Claude checked my code, found the port fix, typed my answers into the guide and drafted this entry.

## W4: Calibration    Date: Dec 30, 2026    Time: 4:45 pm to about 7:05 pm

**Goal:** Measure how far off each thermistor is in an ice bath, and correct it in the code so both read 0 °C within ±0.5 °C.

**Requirements touched:** R1 (temperature accuracy). In progress: needs the Task 5 recheck and a check against a proper thermometer.

**Predictions**

| # | Prediction | Result |
|---|---|---|
| P1 | 33.6 kΩ at 0 °C: 3156 counts | 3155 (cell) and 3159 (amb) |
| P2 | Bead on the bottom, not stirred: above 0 °C | Not recorded |
| P3 | Reads −0.8 °C, offset: first guess −0.8, corrected to +0.8 °C | Calculation only |
| P4 | 20.5 °C with that offset: first guess 19.7, corrected to 21.3 °C | Calculation only |
| P5 | 0.4 °C high with ±0.2 °C jumps, after averaging: 0.4 °C left | Calculation only |

**Setup:** Same breadboard as W3. Both beads side by side in a zip-top bag in an ice bath. Reference: melting ice, 0 °C, about ±0.2 °C.

**What I did**
1. Recorded both sensors in the ice bath and improved the bath until the readings were flat.
2. Averaged the flat 50 seconds with `scripts/w4_average.py`.
3. Worked out one offset per sensor (0 − mean) and added them to `main.c`.
4. Flashed the W4 firmware and tried the ice check again.

**What I observed**

Room, before ice: cell 20.41 °C, amb 20.49 °C, house thermostat 21 °C.

| Sensor | Readings | Mean counts | Mean (°C) | Lowest to highest (°C) | Offset (°C) |
|---|---|---|---|---|---|
| cell | 50 | 3155 | 0.04 | −0.05 to 0.11 | −0.04 |
| amb | 50 | 3159 | −0.07 | −0.12 to 0.01 | +0.07 |

Data: `data/raw/w4_ice_before.txt` (159 lines) and `data/processed/w4_ice_steady.txt` (lines 54–103, the flat part).

**Results:** Before calibration, both sensors were within 0.1 °C of 0 °C. Both offsets are smaller than the ice bath's own uncertainty of about ±0.2 °C.

**Checkpoint: PENDING.** The check after calibration did not hold a steady 0 °C (`data/raw/w4_ice_after_trial1.txt`). I will redo it on Jan 9, 2027.

**Did it match my predictions?** P1 yes, within 1 count for cell. P3 and P4 had the wrong sign at first.

**Anomalies**
- The first ice baths hovered between 1.5 and 4 °C, so I did not use them.
- In the check after calibration, on a big block of ice, the readings drifted from about 1 °C to −0.9 °C and back.
- Both sensors printed FAULT briefly (amb in an early run, cell in the last run), probably from loose wires.
- I left old lines in `main.c`, so `print_temp` was in the file twice. Fixed before flashing.

**Conclusion:** In the ice bath, both sensors read within 0.5 °C of 0 before calibration. I still need to redo Task 5 on Jan 9.

**Next action:** W5, current and voltage. W4 Task 5 redo on Jan 9.

**Explain-back**
- An ice bath is a good reference because it mimics a constant 0 °C environment.
- Each thermistor needs its own offset because they read out different values.
- Averaging removes the jumps but leaves the steady error, and the calibration offset removes that.

**Help from Claude:** Wrote the session guide and `w4_average.py`, identified the flat part of the recording, saved the data files, worked through the offsets with me, checked my code and found the duplicate lines, typed answers into the guide and drafted this entry.

## W5: Current and voltage    Date: Dec 31, 2026    Time: 9:02 pm to 11:52 pm

**Goal:** Read voltage and current from the INA219 within ±2% of my multimeter, and show that the current goes negative when I swap the input wires.

**Predictions**

| # | Prediction | Result |
|---|---|---|
| P1 | 5.0 V across 100 Ω: 50 mA | 50.3 mA at 4.902 V (resistor measured 97.2 Ω) |
| P2 | Shunt voltage: 5 mV | Not measured |
| P3 | Current register: 500 | About 503, worked back from 50.3 mA |
| P4 | Raw 10000 on the bus register: 5 V | Calculation only |
| P5 | Raw 65036 on the current register: −50 mA | Calculation only |
| P6 | After the swap, bus voltage does not go negative | Correct: 4.998 V |

**Setup:** INA219 on I2C1 (SCL to D10/PB6, SDA to PB7), powered from 3.3 V. Load: Nucleo 5 V through the INA219 and a 100 Ω 1 W resistor to GND. Thermistors left wired from W4. Meter read 9.96 k on a 10 k resistor.

**What I did**
1. Wired the INA219 and scanned the I2C bus: found 0x40.
2. Wrote the driver, `ina219.h` and `ina219.c`, and used it in `main.c`.
3. Checked for shorts (98 Ω from VIN+ to GND), then measured the load with the INA219 and the multimeter.
4. Swapped the two input wires for the sign test.

**Results**

| Quantity | INA219 (average of 55) | Multimeter | Error |
|---|---|---|---|
| Bus voltage | 4.902 V | 4.91 V | −0.2% |
| Current | 50.3 mA | 50.4 mA (4.9 V / 97.2 Ω) | −0.2% |

No load: −0.2 to 0.2 mA. After the swap: −51.4 mA at 4.998 V (average of 15).

Photos: `docs/photos/w5_wiring.jpg` and `docs/photos/w5_load.jpg` (wires back in their normal positions, about +51 mA).

**Checkpoint: PASS.** Both readings are within ±2% of the multimeter, and the sign test passes.

**Did it match my predictions?** Yes. The current was slightly different from 50 mA because the resistor is 97.2 Ω and the supply was not exactly 5 V.

**Anomalies**
- The INA219 first read 0.06 V between VCC and GND, because the breadboard's side strips are split in the middle. Fixed: 3.31 V.
- The loop check first read 0, then 98 Ω, probably because of the meter's range.
- The 97.2 Ω reading was taken a few minutes after unplugging, so the resistor had partly cooled.

**Conclusion:** My driver reads voltage and current within 2% of the multimeter and shows the direction of the current.

**Next action:** W6, logging.

**Explain-back**
- The INA219 measures the voltage across a known 0.1 Ω shunt and uses Ohm's law to get the current.
- `int16_t` is needed because the current can be negative, and without it the current could look huge.
- The bus voltage needs `>> 3` because it is stored three places to the left; the lowest 3 bits are status flags.

**Help from Claude:** Wrote the session guide and the I2C scan, taught each part of the driver with examples and fill-in lines, and checked my code. I filled in the driver code, with corrections to the inputs, types and unit numbers. Claude also helped find the wiring problem, worked out the averages and errors, corrected two explain-back answers and drafted this entry.


## W6: Logging    Date: Jan 1, 2027    Time: 2:00 pm to 4:45 pm

**Goal:** Make my board send one line of time, temperatures, voltage and current every second, save ten minutes of it with my own Python logger, and plot it with a script I can run again.

**Requirements touched:** R4 (1 Hz and a metadata note done; 100 Hz still to do), R12

**Predictions**

| # | Prediction | Result |
|---|---|---|
| P1 | 600 rows in 10 minutes | 607 rows |
| P2 | 12900 / 1000 is 12; 12900 / 1000.0f is 12.9 | Calculation only |
| P3 | 2.604 ms to send a 30-character line | Not measured |
| P4 | Pinched bead levels off at 37 °C | Peaked at 25.37 °C, then fell to about 24.1 °C |
| P5 | nan leaves a blank; 0 would plot at 0 | nan seen with the thermistor wire out; no gap in the run |
| P6 | 50 mA for 10 minutes is 8.33 mAh | 8.52 mAh |

**Setup:** Same wiring as W5, moved indoors. Two bare thermistors, INA219, 100 Ω load on the 5 V pin.

**What I did**
1. Wrote `temp_or_nan` in `main.c` and changed the output to CSV: `t_s,cell_c,amb_c,bus_v,current_ma`.
2. Pulled wires out to check that a failed sensor shows `nan`.
3. Wrote `scripts/log_serial.py`. It skips lines that aren't data and won't overwrite an old file.
4. Recorded 10 minutes: pinched the cell bead (about 2.1 to 5.1 min), then held it on an ice pack (about 6.1 to 9.2 min). Left amb alone.
5. Wrote `scripts/plot_w6.py`, deleted the plot and remade it.

**Results**

| Quantity | Value |
|---|---|
| Rows | 607, no gaps, no nan |
| Cell, highest / lowest | 25.37 °C / 5.63 °C |
| Amb range | 20.13 to 21.47 °C |
| Charge | 8.52 mAh |
| Fastest warming (pinch) | 0.74 °C/s |
| Fastest cooling (ice pack) | 0.72 °C/s |

Data: `data/raw/w6_warm_cold.csv`, with a note in `w6_warm_cold_meta.txt`. Plot: `data/processed/w6_warm_cold.png`.

**Checkpoint: PASS.** The temperature plot is saved, and the script remade it after I deleted it.

**Did it match my predictions?** Mostly. The row count and charge were close. P4 was wrong: the bead stayed far below 37 °C.

**Anomalies**
- In the garage, amb swung from 22.05 to 25.30 °C because of the fan heater, so I moved inside.
- With the wire to Nucleo A0 out, the cell read 28.65 to 33.57 °C instead of nan, because the pin was floating. My fault check does not catch this. Fix before W12/W13.
- At about 5.5 min, bus voltage fell 0.06 V, current 0.6 mA and both temperatures about 0.7 °C together. Suspected loose ground wire, not confirmed. Temperatures after that are probably 0.5 to 0.8 °C low.

**Conclusion:** My board and scripts can record and plot ten minutes of data without losing a reading, but the A0 wire and the ground connection need attention.

**Next action:** Check the ground wire, then W7.

**Explain-back**
- Cooling was fast at first because the temperature difference was greater, and it slowed as the bead got closer to the ice pack's temperature.
- NaN is used instead of 0 because 0 is a possible value, while NaN means the sensor failed.
- A plotting script can be used on any raw file, and keeping the raw file unchanged means the plot can be checked.
- The current needs `int16_t` because it can flow the other way. Unsigned, that would look like a massive current.

**Help from Claude:** Wrote the session guide, explained each part and gave the structure for the code, checked my saved files and code and pointed out mistakes, and analysed the recording. Also drafted this entry. I filled in the code, ran the tests and made the recording.