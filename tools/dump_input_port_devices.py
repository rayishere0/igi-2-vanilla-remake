import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

def read_str(ptr):
    if 0x68a000 <= ptr < 0x68a000 + 0x39000:
        foff = ptr - 0x68a000 + 0x28a000
        return exe[foff:foff+100].split(b'\x00')[0].decode('latin1', 'replace')
    if 0x6c3000 <= ptr < 0x6c3000 + 0x12000:
        foff = ptr - 0x6c3000 + 0x2c3000
        return exe[foff:foff+100].split(b'\x00')[0].decode('latin1', 'replace')
    return f'<{hex(ptr)}>'

# In igi2_types.h:
# struct ConfigInputButton_s:
#   const char *zButton;
#   int bInputButton; (or similar)
# Let's check sizeof and fields from igi2_types.h

print("--- Inspecting around 0x6c8d70 (INPUTPORT_DEVICE_KEYBOARD) ---")
# foff 0x2c8d70:
foff = 0x2c8d70
# struct ConfigInputPortDevice_s: 3 items
# Let's see what is stored here
for i in range(10):
    val = struct.unpack_from('<I', exe, foff + i*4)[0]
    print(f"{hex(0x6c8d70 + i*4)}: {hex(val)} -> {read_str(val)}")
