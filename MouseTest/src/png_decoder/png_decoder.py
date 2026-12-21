import serial
import struct
import sys
from pathlib import Path

path = Path("screenshot.png")
i = 1

while path.exists():
    path = Path(f"screenshot_{i}.png")
    i += 1

port = sys.argv[1]

ser = serial.Serial(
    port,
    115200,
    timeout=120
)

signature = b"\x89PNG\r\n\x1a\n"
window = bytearray()

def read_exact(n):
    data = ser.read(n)
    if len(data) != n:
        print(f"Expected: {n}, received: {len(data)}")
        raise TimeoutError("Incomplete PNG data")
    return data

print("Waiting for MouseOS screenshot...")

# 等待 PNG 文件签名
while True:
    byte = ser.read(1)

    if not byte:
        continue

    window.extend(byte)
    window = window[-8:]

    if window == signature:
        break

# 逐个接收 PNG Chunk
with open(path, "wb") as f:
    f.write(signature)

    while True:
        header = read_exact(8)
        length, chunk_type = struct.unpack(">I4s", header)

        print(chunk_type, length)

        if length > 1024 * 1024:
            raise ValueError("Invalid chunk length")

        data = read_exact(length + 4)  # Data + CRC

        f.write(header)
        f.write(data)

        if chunk_type == b"IEND":
            break

ser.close()
print("Screenshot saved!")