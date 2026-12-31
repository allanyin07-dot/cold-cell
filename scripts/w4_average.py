import re
import sys

path = sys.argv[1]
text = open(path, encoding="utf-8-sig").read()

for name in ["cell", "amb"]:
    pairs = re.findall(name + r"=(\d+), (-?\d+\.\d+) C", text)
    counts = [int(c) for c, t in pairs]
    temps = [float(t) for c, t in pairs]
    mean = sum(temps) / len(temps)
    print(name, "readings:", len(temps))
    print("  mean:", round(mean, 2), "C")
    print("  lowest:", min(temps), " highest:", max(temps))
    print("  mean counts:", round(sum(counts) / len(counts)))