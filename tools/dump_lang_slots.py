with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

# foff 0x29b920: VA in .rdata (.rdata VA=0x68a000, FileOff=0x28a000)
# VA = 0x68a000 + (0x29b920 - 0x28a000) = 0x69b920
foff = 0x29b920
for i in range(10):
    slot = exe[foff + i*16 : foff + (i+1)*16]
    va = 0x68a000 + (foff + i*16 - 0x28a000)
    s = slot.split(b'\x00')[0].decode('latin1')
    print(f"Slot {i}: foff={hex(foff+i*16)}, VA={hex(va)}: \"{s}\" (raw: {slot})")
