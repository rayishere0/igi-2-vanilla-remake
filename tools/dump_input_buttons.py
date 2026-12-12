import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

foff = 0x2c7ff8
print("=== 53 items of Config_atInputButton at 0x2c7ff8 ===")
for i in range(53):
    chunk = exe[foff + i*40 : foff + (i+1)*40]
    # In struct ConfigInputButton_s:
    # Let's check whether name is first or mask is first
    s1 = chunk[:32].split(b'\x00')[0].decode('latin1', 'replace')
    val1 = struct.unpack_from('<Q', chunk, 32)[0]
    val0 = struct.unpack_from('<Q', chunk, 0)[0]
    s2 = chunk[8:].split(b'\x00')[0].decode('latin1', 'replace')
    print(f"[{i}] s1='{s1}', val1={hex(val1)} | val0={hex(val0)}, s2='{s2}'")
