with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

foff = 0x428470 - 0x400000
chunk = exe[foff:foff+30]
print(chunk.hex())
