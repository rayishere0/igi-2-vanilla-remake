with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

# Let's search for "KEY_W" or "INPUTPORT_DEVICE_KEYBOARD" in exe
import re
print("Matches for KEY_W:")
for m in re.finditer(rb'KEY_W\x00', exe):
    print("foff:", hex(m.start()))

print("Matches for INPUTPORT_DEVICE_KEYBOARD:")
for m in re.finditer(rb'INPUTPORT_DEVICE_KEYBOARD\x00', exe):
    print("foff:", hex(m.start()))

print("Matches for MoveForwards:")
for m in re.finditer(rb'MoveForwards\x00', exe):
    print("foff:", hex(m.start()))
