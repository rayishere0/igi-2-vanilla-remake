with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

foff = 0x2c9628
for i in range(10):
    chunk = exe[foff + i*36 : foff + (i+1)*36]
    print(hex(foff + i*36), chunk)
