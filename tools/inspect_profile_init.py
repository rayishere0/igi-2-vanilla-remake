import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

foff = 0x428ea0 - 0x400000
chunk = exe[foff:foff+0xa0]

# Print hex
print("Code at 0x428ea0:")
for i in range(0, len(chunk), 16):
    va = 0x428ea0 + i
    print(f"{hex(va)}: {chunk[i:i+16].hex()}")
