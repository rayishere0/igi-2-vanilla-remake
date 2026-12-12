import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

foff = 0x2c8840
print("=== Between 0x2c8840 and 0x2c8d70 ===")
# RemapButton_t is 16 bytes:
# unsigned __int64 bInputButton (8 bytes)
# enum InputPortDevice_e eInputPortDevice (4 bytes)
# unsigned long nDeviceSource (4 bytes)
# (0x2c8d70 - 0x2c8840) = 0x530 = 1328 bytes. 1328 / 16 = 83 items!
print("83 items of RemapButton_t:")
for i in range(83):
    chunk = exe[foff + i*16 : foff + (i+1)*16]
    mask = struct.unpack_from('<Q', chunk, 0)[0]
    dev = struct.unpack_from('<I', chunk, 8)[0]
    src = struct.unpack_from('<I', chunk, 12)[0]
    print(f"[{i}] mask={hex(mask)}, dev={dev}, src={hex(src)}")

# And what is at 0x2c8de0?
# (113 items of Config_atDeviceSource x 36 bytes = 4068 bytes = 0xfe4)
# 0x2c8de0 + 0xfe4 = 0x2c9dc4
print("\n=== Config_atDeviceSource (113 items) at 0x2c8de0 ===")
foff_devsrc = 0x2c8de0
for i in range(113):
    chunk = exe[foff_devsrc + i*36 : foff_devsrc + (i+1)*36]
    s = chunk[:32].split(b'\x00')[0].decode('latin1', 'replace')
    src = struct.unpack_from('<I', chunk, 32)[0]
    print(f"[{i}] name='{s}', src={hex(src)}")
