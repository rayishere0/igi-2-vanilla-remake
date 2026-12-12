import struct
import re

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    data = f.read()

# Let's find references to 0x6a15b4 (GOStart) in .text
ptr = struct.pack('<I', 0x6a15b4)
for m in re.finditer(re.escape(ptr), data):
    foff = m.start()
    va = 0x400000 + 0x1000 + (foff - 0x1000)
    print(f"Reference to GOStart (0x6a15b4) at foff={hex(foff)}, va={hex(va)}")
