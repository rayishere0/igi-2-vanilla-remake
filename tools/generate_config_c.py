import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

out = []
out.append("/* Generated retail config tables for Android ARM64 */")
out.append('#include "igi2.h"')
out.append("")

# 1. Config_atInputPortDevice (3 items)
out.append("const struct ConfigInputPortDevice_s g_Config_atInputPortDevice[3] = {")
foff_port = 0x2c8d70
for i in range(3):
    chunk = exe[foff_port + i*36 : foff_port + (i+1)*36]
    name = chunk[:32].split(b'\x00')[0].decode('latin1')
    dev_type = struct.unpack_from('<I', chunk, 32)[0]
    out.append(f'    {{"{name}", {dev_type}}},')
out.append("};")
out.append("")

# 2. Config_atInputButton (53 items)
out.append("const struct ConfigInputButton_s g_Config_atInputButton[53] = {")
foff_btn = 0x2c7ff8
for i in range(53):
    chunk = exe[foff_btn + i*40 : foff_btn + (i+1)*40]
    name = chunk[:32].split(b'\x00')[0].decode('latin1')
    mask = struct.unpack_from('<Q', chunk, 32)[0]
    out.append(f'    {{"{name}", 0x{mask:x}ULL}},')
out.append("};")
out.append("")

# 3. Config_atDeviceSource (113 items)
out.append("const struct ConfigDeviceSource_s g_Config_atDeviceSource[113] = {")
foff_devsrc = 0x2c8de0
for i in range(113):
    chunk = exe[foff_devsrc + i*36 : foff_devsrc + (i+1)*36]
    name = chunk[:32].split(b'\x00')[0].decode('latin1')
    src = struct.unpack_from('<I', chunk, 32)[0]
    out.append(f'    {{"{name}", 0x{src:x}UL}},')
out.append("};")
out.append("")

# 4. Config_atDefaultRemapButtonTable (83 items)
out.append("const struct RemapButton_t g_Config_atDefaultRemapButtonTable[83] = {")
foff_remap = 0x2c8840
for i in range(83):
    chunk = exe[foff_remap + i*16 : foff_remap + (i+1)*16]
    mask = struct.unpack_from('<Q', chunk, 0)[0]
    dev = struct.unpack_from('<I', chunk, 8)[0]
    src = struct.unpack_from('<I', chunk, 12)[0]
    out.append(f'    {{0x{mask:x}ULL, {dev}, 0x{src:x}UL}},')
out.append("};")
out.append("")

# 5. Config_azGameLanguage (6 items of 16 bytes)
out.append('const char g_Config_azGameLanguage[6][16] = {')
out.append('    "ENGLISH", "USA", "GERMAN", "FRENCH", "SPANISH", "ITALIAN"')
out.append('};')
out.append("")

# 6. Config_azGameDifficulty (3 items of 16 bytes)
out.append('const char g_Config_azGameDifficulty[3][16] = {')
out.append('    "GD_1", "GD_2", "GD_3"')
out.append('};')
out.append("")

# 7. GfxOptions_atDefaultOptions[4] (each 40 bytes)
out.append("const struct GfxOptions_s g_GfxOptions_atDefaultOptions[4] = {")
foff_gfx = 0x29b9b0
for i in range(4):
    chunk = exe[foff_gfx + i*40 : foff_gfx + (i+1)*40]
    # GfxOptions_s has 10 DWORDs
    vals = [struct.unpack_from('<I', chunk, j*4)[0] for j in range(10)]
    out.append(f"    /* Detail {i} */ {{")
    out.append(f"        (enum GfxOptDetail_e){vals[0]}, {vals[1]}, {vals[2]}, {vals[3]}, {vals[4]},")
    out.append(f"        {vals[5]}, {vals[6]}, {vals[7]}, {vals[8]}, *(float *)&((unsigned int){{{hex(vals[9])}}})")
    out.append(f"    }},")
out.append("};")

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/tools/generated_config_tables.c', 'w') as f:
    f.write('\n'.join(out))

print("Wrote tools/generated_config_tables.c successfully!")
