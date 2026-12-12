with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/config.qvm', 'rb') as f:
    qvm = f.read()

import re
print("ALL strings in config.qvm:")
strings = [m.group().decode('latin1') for m in re.finditer(rb'[A-Za-z0-9_]{3,}', qvm)]
for s in strings:
    print(s)
