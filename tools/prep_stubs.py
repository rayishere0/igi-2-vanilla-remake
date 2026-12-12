with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/tools/android_stubs_additions.c', 'r') as f:
    stubs_add = f.read()

# In android_stubs_additions.c:
# Replace the string literals in Config_azGameLanguage and Config_azGameDifficulty
# with individual char arrays so it is 100% compliant C
old_lang = '''igi2_g_Config_azGameLanguage Config_azGameLanguage = {
  "ENGLISH\\0\\0\\0\\0\\0\\0\\0\\0\\0"
  "USA\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"
  "GERMAN\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"
  "FRENCH\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"
  "SPANISH\\0\\0\\0\\0\\0\\0\\0\\0\\0"
  "ITALIAN\\0\\0\\0\\0\\0\\0\\0\\0\\0"
};'''

new_lang = '''igi2_g_Config_azGameLanguage Config_azGameLanguage = {
  'E', 'N', 'G', 'L', 'I', 'S', 'H', 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'U', 'S', 'A', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'G', 'E', 'R', 'M', 'A', 'N', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'F', 'R', 'E', 'N', 'C', 'H', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'S', 'P', 'A', 'N', 'I', 'S', 'H', 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'I', 'T', 'A', 'L', 'I', 'A', 'N', 0, 0, 0, 0, 0, 0, 0, 0, 0
};'''

old_diff = '''igi2_g_Config_azGameDifficulty Config_azGameDifficulty = {
  "GD_1\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"
  "GD_2\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"
  "GD_3\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0\\0"
};'''

new_diff = '''igi2_g_Config_azGameDifficulty Config_azGameDifficulty = {
  'G', 'D', '_', '1', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'G', 'D', '_', '2', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'G', 'D', '_', '3', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};'''

stubs_add = stubs_add.replace(old_lang, new_lang).replace(old_diff, new_diff)

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/tools/android_stubs_clean.c', 'w') as f:
    f.write(stubs_add)

print("Generated android_stubs_clean.c")
