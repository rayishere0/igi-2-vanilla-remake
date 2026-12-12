# Let's inspect bytes at 0x6832f0 and see what function that is
import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    data = f.read()

# 0x6832f0 is in .text:
# .text VA is 0x401000, FileOff is 0x1000
foff = 0x6832f0 - 0x401000 + 0x1000
print(f"File offset of 0x6832f0 is {hex(foff)}")
chunk = data[foff:foff+0x100]
print("Bytes at 0x6832f0:")
print(chunk.hex())
