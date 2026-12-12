import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

foff = 0x29ba28
chunk = exe[foff:foff+40]
print("GfxOptions_atDefaultOptions[3] at 0x69ba28:")
for i in range(10):
    val = struct.unpack_from('<I', chunk, i*4)[0]
    fval = struct.unpack_from('<f', chunk, i*4)[0]
    print(f"[{i}]: int={val} (0x{val:08x}), float={fval}")
