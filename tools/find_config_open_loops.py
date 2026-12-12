import struct
import re

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

# Let's search in .text for references to addresses in .data (0x6c7000 - 0x6ca000)
# Remember from dump_table_6c7f94.py:
# 0x6c7f94: GOStart
# Let's see what is after 0x6c7ff4 (GoGfxCrossHairColour):
# 0x6c7ff4 is at foff 0x2c7ff4
print("--- Dumping data from 0x2c7ff4 to 0x2ca000 ---")

# Let's see where the instructions in Config_Open point!
# Remember in config.c:
# v0 = Config_atInputButton; v1 = 53; ...
# v4 = Config_atInputPortDevice; v5 = 3; ...
# v6 = Config_atDeviceSource; v7 = 113; ...
# Let's find the loops in .text of Config_Open!
# In Config_Open, it does Symbol_Register for 53 buttons, 3 port devices, 113 device sources.
# Let's search .text for loops with 53 (0x35), 3, 113 (0x71)!

text_start = 0x1000
text_end = 0x1000 + 0x289000
text = exe[text_start:text_end]

# Search for "push 35h" (6a 35) or "mov ..., 35h" (b9 35 00 00 00 / bb 35 00 00 00 / be 35 00 00 00 / bf 35 00 00 00)
for m in re.finditer(rb'(\xbb|\xb9|\xbe|\xbf)\x35\x00\x00\x00', text):
    foff = text_start + m.start()
    va = 0x400000 + foff
    print(f"Found loop count 53 (0x35) at VA={hex(va)}")
    # dump 0x100 bytes of code around here
    code = text[m.start()-32 : m.start()+150]
    # search for 4-byte addresses in this code
    for i in range(len(code)-4):
        addr = struct.unpack_from('<I', code, i)[0]
        if 0x680000 <= addr <= 0x750000:
            print(f"  Ref to addr={hex(addr)}")
