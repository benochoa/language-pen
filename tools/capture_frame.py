import time
import serial
import os

port = serial.Serial('/dev/ttyACM0', 115200, timeout=5)  # open the serial port with the specified device, speed (bits/sec), and timeout

port.dtr = False
port.rts = True
time.sleep(0.1)  # held in reset for 0.1s
port.rts = False

while True:
    line = port.readline().decode("ascii", errors="replace").strip()
    print("Read line from serial port:", line)

    if line.startswith("FRAME_START"):
        parts = line.split()
        width = int(parts[1])
        height = int(parts[2])
        break
print(width, height)

pixels = bytearray()
while True:
    line = port.readline().decode("ascii", errors="replace").strip()
    if line.startswith("FRAME_END"):
        break
    pixels += bytes.fromhex(line)
print(len(pixels), "of", width * height)

os.makedirs("out", exist_ok=True)
with open("out/frame.pgm", "wb") as f:
    f.write(f"P5\n{width} {height}\n255\n".encode())
    f.write(pixels)