import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

# Let's map each of the 101 Symbol_Register calls from extract_register_calls.py
# to the corresponding C function name in config.c!
with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/src/j/0/config.c', 'r') as f:
    config_c = f.read()

# Let's read extract_register_calls.py output
import subprocess
out = subprocess.check_output(['python', 'C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/tools/extract_register_calls.py']).decode('latin1')
print(out[:1000])
