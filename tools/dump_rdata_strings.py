with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    data = f.read()

# .rdata VA=0x68a000, FileOff=0x28a000
start_va = 0x6a0b00
end_va = 0x6a1650

def va_to_foff(va):
    return va - 0x68a000 + 0x28a000

foff = va_to_foff(start_va)
end_foff = va_to_foff(end_va)
chunk = data[foff:end_foff]

cur_va = start_va
for part in chunk.split(b'\x00'):
    if part:
        print(f"{hex(cur_va)}: \"{part.decode('latin1', 'replace')}\"")
        cur_va += len(part) + 1
    else:
        cur_va += 1
