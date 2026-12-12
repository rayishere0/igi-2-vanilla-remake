with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    data = f.read()

# .rdata VA=0x68a000, FileOff=0x28a000
# 0x6ba07c - 0x68a000 + 0x28a000 = 0x2ba07c
foff = 0x6ba07c - 0x68a000 + 0x28a000
print(f"File offset: {hex(foff)}")
raw = data[foff-32:foff+200]
print("Raw bytes around 0x6ba07c:")
print(raw[:100])
print(repr(raw[:100]))
