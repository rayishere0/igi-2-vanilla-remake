with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

foff = 0x6a0748 - 0x68a000 + 0x28a000
print(f"String at 0x6a0748: '{exe[foff:foff+30].split(b'\x00')[0].decode('latin1')}'")
foff2 = 0x6a0754 - 0x68a000 + 0x28a000
print(f"String at 0x6a0754: '{exe[foff2:foff2+30].split(b'\x00')[0].decode('latin1')}'")
foff3 = 0x6a0768 - 0x68a000 + 0x28a000
print(f"String at 0x6a0768: '{exe[foff3:foff3+30].split(b'\x00')[0].decode('latin1')}'")
foff4 = 0x6a077c - 0x68a000 + 0x28a000
print(f"String at 0x6a077c: '{exe[foff4:foff4+30].split(b'\x00')[0].decode('latin1')}'")
