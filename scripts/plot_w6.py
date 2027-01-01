import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("data/raw/w6_warm_cold.csv")
minutes = (df["t_s"] - df["t_s"].iloc[0]) / 60

plt.plot(minutes, df["cell_c"], label="cell")
plt.plot(minutes, df["amb_c"], label="amb")
plt.xlabel("time (min)")
plt.ylabel("temperature (C)")
plt.title("W6: warming and cooling the cell thermistor")
plt.legend()
plt.grid(True)
plt.savefig("data/processed/w6_warm_cold.png", dpi=150)

good = df.dropna(subset=["current_ma"])
charge_mah = np.trapezoid(good["current_ma"], good["t_s"]) / 3600

print("rows:", len(df))
print("highest cell:", df["cell_c"].max(), "C")
print("lowest cell:", df["cell_c"].min(), "C")
print("charge:", round(charge_mah, 2), "mAh")

plt.show()