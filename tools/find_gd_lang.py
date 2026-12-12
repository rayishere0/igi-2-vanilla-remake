import re

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/config.qvm', 'rb') as f:
    qvm = f.read()

print("Matches in config.qvm for GD_:")
for m in re.finditer(rb'GD_[A-Za-z0-9_]*', qvm):
    print(m.group().decode('latin1'))

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

print("Matches in igi2.exe for GD_:")
for m in re.finditer(rb'GD_[A-Za-z0-9_]*', exe):
    print(m.group().decode('latin1'))

print("Matches in igi2.exe for ENGLISH:")
for m in re.finditer(rb'ENGLISH\x00', exe):
    print("foff:", hex(m.start()))
    chunk = exe[m.start()-32:m.start()+128]
    print("strings around ENGLISH:", chunk.split(b'\x00'))
