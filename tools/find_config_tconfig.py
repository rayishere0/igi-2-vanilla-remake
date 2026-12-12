import struct
import re

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    data = f.read()

# Search for 0x70cb40 in data
val = struct.pack('<I', 0x70cb40)
for m in re.finditer(re.escape(val), data):
    foff = m.start()
    va = 0x400000 + 0x1000 + (foff - 0x1000)
    print(f"Match for 0x70cb40 at foff={hex(foff)}, va={hex(va)}")
