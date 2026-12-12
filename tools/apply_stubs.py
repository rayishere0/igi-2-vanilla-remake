with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/runtime/android_platform_stubs.c', 'r') as f:
    text = f.read()

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/tools/android_stubs_clean.c', 'r') as f:
    stubs = f.read()

# Replace the last #endif with stubs + "\n#endif\n"
idx = text.rfind('#endif')
new_text = text[:idx] + "\n" + stubs + "\n#endif\n"

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/runtime/android_platform_stubs.c', 'w') as f:
    f.write(new_text)

print("Updated runtime/android_platform_stubs.c successfully!")
