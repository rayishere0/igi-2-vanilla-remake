import re

globals_h = r"igi2-decomp/include/generated/igi2_globals.android.h"
with open(globals_h, "r", encoding="utf-8") as f:
    globals_content = f.read()

for line in globals_content.splitlines():
    if "PatrolPath_azCommandNames" in line:
        print("PatrolPath_azCommandNames line:", repr(line))
    if "AlarmLight_azModelParameterName" in line:
        print("AlarmLight line:", repr(line))
