import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

# 1. Config_atDeviceSource (119 or 113 items x 36 bytes)
# Let's inspect starting at foff 0x2c8020 (VA 0x6c8020)
# Wait, let's see if 0x2c8020 is item 0:
print("=== Config_atDeviceSource ===")
# Let's see what is before 0x2c8020
print("Before 0x2c8020:")
for off in range(0x2c8000, 0x2c8020, 4):
    print(hex(off), exe[off:off+4])

print("\nItems of Config_atDeviceSource starting at 0x2c8020:")
for i in range(120):
    chunk = exe[0x2c8020 + i*36 : 0x2c8020 + (i+1)*36]
    name = chunk[:32].split(b'\x00')[0].decode('latin1')
    if not name:
        print(f"End at {i} (foff {hex(0x2c8020 + i*36)})")
        break
    src = struct.unpack_from('<I', chunk, 32)[0]
    print(f"[{i}] name='{name}', src={src}")

print(f"\nAfter DeviceSource: {hex(0x2c8020 + 119*36)} (VA {hex(0x6c8020 + 119*36)})")

# 2. Config_atInputPortDevice (3 items x 36 bytes) at 0x2c8d70
print("\n=== Config_atInputPortDevice ===")
for i in range(3):
    chunk = exe[0x2c8d70 + i*36 : 0x2c8d70 + (i+1)*36]
    name = chunk[:32].split(b'\x00')[0].decode('latin1')
    dev_type = struct.unpack_from('<I', chunk, 32)[0]
    print(f"[{i}] name='{name}', type={dev_type}")

# 3. Config_atInputButton (53 items x 40 bytes) at 0x2c8de0
print("\n=== Config_atInputButton ===")
for i in range(55):
    chunk = exe[0x2c8de0 + i*40 : 0x2c8de0 + (i+1)*40]
    name = chunk[:32].split(b'\x00')[0].decode('latin1')
    if not name:
        print(f"End at {i} (foff {hex(0x2c8de0 + i*40)})")
        break
    mask = struct.unpack_from('<Q', chunk, 32)[0]
    print(f"[{i}] name='{name}', mask={hex(mask)}")

# 4. What comes after Config_atInputButton?
# 0x2c8de0 + 53 * 40 = 0x2c8de0 + 2120 = 0x2c9628
print("\n=== After Config_atInputButton at 0x2c9628 ===")
for i in range(10):
    off = 0x2c9628 + i*16
    print(hex(off), exe[off:off+16].hex())
