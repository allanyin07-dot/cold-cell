import sys
import time
import serial

def is_data_line(line):
	parts = line.split(",")
	if len(parts) != 5:
		return False
	try:
		for p in parts:
			float(p)
	except ValueError:
		return False
	return True

path = sys.argv[1]
seconds = float(sys.argv[2])

port = serial.Serial("COM3", 115200, timeout=2)
port.readline()
end = time.time() + seconds
rows = 0

with open(path, "x") as f:
	f.write("t_s,cell_c,amb_c,bus_v,current_ma\n")
	while time.time() < end:
		line = port.readline().decode(errors="ignore").strip()
		if is_data_line(line):
			f.write(line + "\n")
			f.flush()
			print(line)
			rows = rows + 1

port.close()
print("rows saved:", rows)