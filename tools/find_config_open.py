import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    data = f.read()

# Let's inspect bytes starting around 0x4016d0 where Config_Open begins
# VA 0x4016a4 is file offset 0x16a4
foff = 0x16a4
print("Bytes around 0x4016a4:")
for i in range(foff, foff + 0x400, 16):
    va = 0x400000 + 0x1000 + (i - 0x1000)
    chunk = data[i:i+16]
    hex_str = ' '.join(f'{b:02x}' for b in chunk)
    print(f"{hex(va)}: {hex_str}")
