\# Cold Cell requirements



Updated: Jan 1, 2027, after W6.



Status values: Not started, In progress, Verified, Failed (link the anomaly), Deferred (give the reason).



| ID | Pass criterion | Test | Status | Evidence | Result so far |

|---|---|---|---|---|---|

| R1 | Cell temperature within ±1.0 °C after calibration, −20 to +60 °C; readings outside the valid range flagged as faults | W4 | In progress | W3 and W4 notebook entries, `data/processed/w4\_ice\_steady.txt` | Ice-bath offsets: cell −0.04, amb +0.07 °C. Recheck on Jan 9, then a proper thermometer. A broken A0 wire is not flagged (W6) |

| R2 | Voltage within ±10 mV; current within ±2% or ±5 mA, whichever is larger | W5 | In progress | W5 notebook entry | 4.902 V vs 4.91 V; 50.3 mA vs 50.4 mA. One load tested; recheck at battery voltages |

| R3 | Internal resistance at 0.1 s and 10 s after a load step, with uncertainty | T1–T3 | Not started | | |

| R4 | Log 1 Hz normally and 100 Hz during a load step, CSV plus a metadata file | W6 | In progress | `data/raw/w6\_warm\_cold.csv`, `w6\_warm\_cold\_meta.txt` | 1 Hz and metadata done: 607 rows, no gaps. 100 Hz still to do |

| R5 | Hold within ±1 °C after settling, overshoot ≤ 2 °C, duty never above 0.8 | W11 | Not started | S7 notebook entry (simulation only) | Simulated overshoot ≤ 0.057 °C. Nothing measured |

| R6 | Charging allowed 5–40 °C, blocked below 3 or above 43 °C, with hysteresis; blocked means ≤ 10 mA | W14, T3 | Not started | | The 5 °C limit may change once the battery is identified |

| R7 | Any detected fault turns the heater and charger off within 2 s and latches until reset | W13 | Not started | | |

| R8 | Watchdog stops the heater within 2.5 s; transistor gate defaults off | W13 | In progress | W2 and D5 notebook entries | Watchdog restarts a frozen board (W2). Gate defaults off in simulation (D5). Not tested with the heater |

| R9 | Cell surface never above 45 °C; thermostat opens at its rating | W9, W13 | Not started | | |

| R10 | Capacity to 3.0 V at about 0.2C at −18, 0 and 21 °C; 21 °C repeats within ±3% | T1–T4 | Not started | | |

| R11 | Model matches terminal voltage within 50 mV RMS; thermal model within 1.5 °C | V1 | Not started | | |

| R12 | Every plot regenerates from raw files with one command | V1 | In progress | `scripts/plot\_w6.py` | W6 plot deleted and remade by the script |

| R13 | PCB matches the breadboard: temperature within ±1 °C, current within ±3% | V3 | Not started | | |

