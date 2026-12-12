import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

hdr_lines = []
hdr_lines.append("#undef Config_atInputPortDevice")
hdr_lines.append("extern igi2_g_Config_atInputPortDevice Config_atInputPortDevice;")
hdr_lines.append("#undef Config_atInputButton")
hdr_lines.append("extern igi2_g_Config_atInputButton Config_atInputButton;")
hdr_lines.append("#undef Config_atDeviceSource")
hdr_lines.append("extern igi2_g_Config_atDeviceSource Config_atDeviceSource;")
hdr_lines.append("#undef Config_atDefaultRemapButtonTable")
hdr_lines.append("extern igi2_g_Config_atDefaultRemapButtonTable Config_atDefaultRemapButtonTable;")
hdr_lines.append("#undef Config_azGameLanguage")
hdr_lines.append("extern igi2_g_Config_azGameLanguage Config_azGameLanguage;")
hdr_lines.append("#undef Config_azGameDifficulty")
hdr_lines.append("extern igi2_g_Config_azGameDifficulty Config_azGameDifficulty;")
hdr_lines.append("#undef GfxOptions_atDefaultOptions")
hdr_lines.append("extern igi2_g_GfxOptions_atDefaultOptions GfxOptions_atDefaultOptions;")

opt_names = [
    "Config_zGameOptionsStart",
    "Config_zGameOptionsPlayer",
    "Config_zGameOptionsPlayerMissionStats",
    "Config_zGameOptionsInputRemapButton",
    "Config_zGameOptionsInputInvertMouse",
    "Config_zGameOptionsInputMouseSentivity",
    "Config_zGameOptionsGraphicDisplay",
    "Config_zGameOptionsGraphicDevice",
    "Config_zGameOptionsGraphicGamma",
    "Config_zGameOptionsGameLanguage",
    "Config_zGameOptionsGameDifficultyLevel",
    "Config_zGameOptionsGameBlood",
    "Config_zGameOptionsGameIsHideInventory",
    "Config_zGameOptionsSoundSpeech",
    "Config_zGameOptionsSoundMusic",
    "Config_zGameOptionsSoundFX",
    "Config_zGameOptions3DProvider",
    "off_6BA0C4",
    "Config_zGameOptionsActiveMission",
    "Config_zGameOptionsContentControlPW",
    "Config_zGameOptionsGraphicCrossHairAlpha",
    "Config_zGameOptionsGraphicCrossHairThickness",
    "Config_zGameOptionsGraphicCrossHairColour",
    "Config_zGameOptionsGraphicForceSoftwareVP"
]

for name in opt_names:
    hdr_lines.append(f"#undef {name}")
    hdr_lines.append(f"extern const char *{name};")

c_lines = []

# InputPortDevice
c_lines.append("igi2_g_Config_atInputPortDevice Config_atInputPortDevice = {")
foff_port = 0x2c8d70
for i in range(3):
    chunk = exe[foff_port + i*36 : foff_port + (i+1)*36]
    name = chunk[:32].split(b'\x00')[0].decode('latin1')
    dev_type = struct.unpack_from('<I', chunk, 32)[0]
    c_lines.append(f'  {{"{name}", {dev_type}}},')
c_lines.append("};")
c_lines.append("")

# InputButton
c_lines.append("igi2_g_Config_atInputButton Config_atInputButton = {")
foff_btn = 0x2c7ff8
for i in range(53):
    chunk = exe[foff_btn + i*40 : foff_btn + (i+1)*40]
    name = chunk[:32].split(b'\x00')[0].decode('latin1')
    mask = struct.unpack_from('<Q', chunk, 32)[0]
    c_lines.append(f'  {{"{name}", 0x{mask:x}ULL}},')
c_lines.append("};")
c_lines.append("")

# DeviceSource (119 items)
c_lines.append("igi2_g_Config_atDeviceSource Config_atDeviceSource = {")
foff_devsrc = 0x2c8de0
for i in range(113):
    chunk = exe[foff_devsrc + i*36 : foff_devsrc + (i+1)*36]
    name = chunk[:32].split(b'\x00')[0].decode('latin1')
    src = struct.unpack_from('<I', chunk, 32)[0]
    c_lines.append(f'  {{"{name}", 0x{src:x}UL}},')
for i in range(113, 119):
    c_lines.append('  {"", 0},')
c_lines.append("};")
c_lines.append("")

# RemapButtonTable (83 items)
c_lines.append("igi2_g_Config_atDefaultRemapButtonTable Config_atDefaultRemapButtonTable = {")
foff_remap = 0x2c8840
for i in range(83):
    chunk = exe[foff_remap + i*16 : foff_remap + (i+1)*16]
    mask = struct.unpack_from('<Q', chunk, 0)[0]
    dev = struct.unpack_from('<I', chunk, 8)[0]
    src = struct.unpack_from('<I', chunk, 12)[0]
    c_lines.append(f'  {{0x{mask:x}ULL, {dev}, 0x{src:x}UL}},')
c_lines.append("};")
c_lines.append("")

# Languages (96 bytes = 6 strings x 16 bytes)
c_lines.append('igi2_g_Config_azGameLanguage Config_azGameLanguage = {')
c_lines.append('  "ENGLISH\\0\\0\\0\\0\\0\\0\\0\\0\\0"')
c_lines.append('  "USA\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"')
c_lines.append('  "GERMAN\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"')
c_lines.append('  "FRENCH\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"')
c_lines.append('  "SPANISH\\0\\0\\0\\0\\0\\0\\0\\0\\0"')
c_lines.append('  "ITALIAN\\0\\0\\0\\0\\0\\0\\0\\0\\0"')
c_lines.append('};')
c_lines.append("")

# Difficulties (48 bytes = 3 strings x 16 bytes)
c_lines.append('igi2_g_Config_azGameDifficulty Config_azGameDifficulty = {')
c_lines.append('  "GD_1\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"')
c_lines.append('  "GD_2\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"')
c_lines.append('  "GD_3\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"')
c_lines.append('};')
c_lines.append("")

# GfxOptions_atDefaultOptions (4 items)
c_lines.append("igi2_g_GfxOptions_atDefaultOptions GfxOptions_atDefaultOptions = {")
foff_gfx = 0x29b9b0
for i in range(4):
    chunk = exe[foff_gfx + i*40 : foff_gfx + (i+1)*40]
    tex_det, = struct.unpack_from('<I', chunk, 0)
    model_det, = struct.unpack_from('<f', chunk, 4)
    stencil, tex_comp, hq_forest, wind, lens, bullet, water = struct.unpack_from('<7I', chunk, 8)
    terrain, = struct.unpack_from('<f', chunk, 36)
    c_lines.append(f'  /* Detail {i} */ {{')
    c_lines.append(f'    (enum GfxOptTexDetail_e){tex_det}, {model_det}f, {stencil}, {tex_comp},')
    c_lines.append(f'    {hq_forest}, {wind}, {lens}, {bullet}, (enum WaterQualityLevel_e){water}, {terrain}f')
    c_lines.append('  },')
c_lines.append("};")
c_lines.append("")

opt_string_map = {
    "Config_zGameOptionsStart": "GOStart",
    "Config_zGameOptionsPlayer": "GOPlayer",
    "Config_zGameOptionsPlayerMissionStats": "GOPlayerMissionStats",
    "Config_zGameOptionsInputRemapButton": "GOInRemap",
    "Config_zGameOptionsInputInvertMouse": "GOInMouInv",
    "Config_zGameOptionsInputMouseSentivity": "GOInMouSens",
    "Config_zGameOptionsGraphicDisplay": "GOGfxDisp",
    "Config_zGameOptionsGraphicDevice": "GOGfxDevice",
    "Config_zGameOptionsGraphicGamma": "GOGfxGamma",
    "Config_zGameOptionsGameLanguage": "GOGameLang",
    "Config_zGameOptionsGameDifficultyLevel": "GOGameDiff",
    "Config_zGameOptionsGameBlood": "GOIsBlood",
    "Config_zGameOptionsGameIsHideInventory": "GOGameIsHideInventory",
    "Config_zGameOptionsSoundSpeech": "GOSoundSpeech",
    "Config_zGameOptionsSoundMusic": "GOSoundMusic",
    "Config_zGameOptionsSoundFX": "GOSoundFX",
    "Config_zGameOptions3DProvider": "GO3DSoundProvider",
    "off_6BA0C4": "GOSpeakerSetup",
    "Config_zGameOptionsActiveMission": "GOActiveMission",
    "Config_zGameOptionsContentControlPW": "GOContentControlPW",
    "Config_zGameOptionsGraphicCrossHairAlpha": "GOGfxCrossHairAlpha",
    "Config_zGameOptionsGraphicCrossHairThickness": "GoGfxCrossHairThickness",
    "Config_zGameOptionsGraphicCrossHairColour": "GoGfxCrossHairColour",
    "Config_zGameOptionsGraphicForceSoftwareVP": "GOGfxForceSoftwareVP"
}

for name in opt_names:
    val = opt_string_map[name]
    c_lines.append(f'const char *{name} = "{val}";')

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/tools/android_globals_additions.h', 'w') as f:
    f.write('\n'.join(hdr_lines))

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/tools/android_stubs_additions.c', 'w') as f:
    f.write('\n'.join(c_lines))

print("Generated android_globals_additions.h and android_stubs_additions.c")
