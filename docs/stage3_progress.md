# Stage 3 Progress

Current local build: Build 253 (in progress; native compile with `ninja -k 0`, link, APK package)
Target: `moto g57` (Android 17, ARM64, device ID `ZD222WB4WL`)
Build log: `C:\Users\R\AppData\Local\Temp\opencode\build\build253.log`
Device log: `C:\Users\R\AppData\Local\Temp\opencode\build\build253_device.log`

## Ground Truth Binary Resolution (1.0.0.0 vs 1.3.0.0)
- **Status**: Confirmed 100% matching 1.0.0.0 retail EXE.
- `work/retail/igi2_1.0.exe` is the genuine, unpatched retail version 1.0.0.0 (size: 2,887,680 bytes, PE FileVersion: `1.0.0.0`, SHA-256: `BE3FCB0322B4407DB254FA2F0236389BAF5D05DC1E1E5375D5802D58F8A93F3B`).
- The 1.3.0.0 binary (2,985,984 bytes) was located in the external data folder `C:\Users\R\Documents\IGI 2 - Covert Strike\igi2.exe`.
- `tools/pipeline/extract_image.py` generated `build/image.bin` (2,877,195 bytes) and `runtime/android_image_chunks.h` directly from `work/retail/igi2_1.0.exe`.
- **Conclusion**: The decompilation is NOT running on a patched 1.3 layout; it is running strictly against the genuine 1.0.0.0 retail baseline.

## 6-Step Roadmap Status

| Step | Complete | Verified evidence | Remaining |
|---|---:|---|---|
| 0 — Matching 1.0.0.0 retail EXE | 100% | `work/retail/igi2_1.0.exe`, 2,887,680 bytes, FileVersion/ProductVersion `1.0.0.0`, SHA-256 `BE3FCB0322B4407DB254FA2F0236389BAF5D05DC1E1E5375D5802D58F8A93F3B`. Derived image matches 1.0 PE layout. | None. |
| 1 — Image and section map; init reaches menu or later crash | 90% | Device loads `build/image.bin` (2,877,195 bytes); `J_Open()` passes; `App_Open()` reaches Flow create and `HumanAIConfig_LoadSettings`. Build 252 crashed in `HumanAIConfig_LoadSettings` due to LP64 decompiler stack union aliasing (`0xb400007b00000020`), diagnosed and fixed in Build 253. | Init past `HumanAIConfig_LoadSettings` to reach menu loop. |
| 2 — Menu renders and is navigable | 0% | Core assets pushed to `/sdcard/igi2/`. | Blocked on init reaching menu loop and wgpu presentation. |
| 3 — Mission 1 renders and runs | 0% | No Mission 1 device evidence. | Blocked by Step 2. |
| 4 — Audio and input | 0% | No audio/input device evidence. | Blocked by Step 3. |
| 5 — Full playthrough | 0% | No full-playthrough evidence. | Blocked by Step 4. |

## Build History & Crash Ledger
- **Build 252** (`libigi2.so` BuildId `8bc2c8056321057e79d33ecb3b4d65a09510f58c`):
  - Crash: `SIGSEGV` (`SEGV_MAPERR`) at fault address `0xb400007b00000020` in `List_AddTail` called from `QTask_NewFn` within `HumanAIConfig_LoadSettings`.
  - Cause: Decompiler stack union `igi2_frame` in `src/j/0/humanai/humanaiconfig.c` placed 8-byte LP64 pointers at 4-byte offsets (`igi2_o1[4]`), causing `igi2_frame.iI = nullptr` to zero out the low 32 bits of `ptHumanAIConfigQTask` (`0xb400007b00000000`).
  - Fix: Replaced `igi2_frame` with independent typed variables, typed `HumanAIConfigItem_CreateHandler` and `HumanAIConfigItem_UpdateAccuracyDisplay` with `HumanAIConfigItem_t` and `HumanAIConfigItemCreateContext_t`, mapped parameter list offsets via `HumanAIConfigItem_AddParam`, replaced inlined CRT deallocation in `HumanAIConfig_Close` with `ParameterList_Delete`, and typed `HumanAIConfig_SetAISettingsFromConfig`.
- **Build 253**:
  - Rebuilt with `ninja -k 0`.
- **Build 254**:
  - Fix: Fixed `dword_849C7DC` macro in `include/android_globals.h` to `((uintptr_t *)&g_android_ProtectedQTaskStackStorage[0])`.
- **Build 255** (`libigi2.so` BuildId `0136a8459cb7239ccfb7a5c53bc66d72965a341b`):
  - Crash: `SIGSEGV` at fault addr `0x0000000068d9de28` during `HumanAIConfigItem_UpdateInternalDataHandler`.
  - Fix: Widened `String_GetWordEx` and `String_GetInteger` arguments to `const char *` and `void *`.
- **Build 256** (`libigi2.so` BuildId `df1b7a4f85b705d17c0e80e27b9735bffd427c3a`):
  - Crash: `FORTIFY: strcpy: prevented 31-byte write into 4-byte buffer` at `Expression_Parse+3496`.
  - Fix: Replaced `strcpy` into `&v4[1].tExpressionHeader` with `memcpy((char *)(v4 + 1), ...)`, allocated `sizeof(struct QExpression_s)`.
  - Subsequent crash: `SIGSEGV` in `List_AddTail` from `NetManager_RegisterGameMessage` (`0x000000007cfccc80`).
- **Build 257** (`libigi2.so` BuildId `92d17038f8998d5c300495bb6d22e194e09e7749`, APK `build/android/igi2.apk`, 14,176,612 bytes):
  - Fix: Fixed `NetManager_RegisterGameMessage` and `NetManager_RemoveGameMessage` LP64 struct size and layout in `src/j/0/network/netmanager.c`.
  - Fix: Fixed nested `(int)(intptr_t)` truncation cast in `src/h/1/serializelist.c`.
  - Fix: Systemic batch widening of 140 `(int)` and `(unsigned int)` truncation casts across 42 files in 2nd arguments to `List_AddTail`, `List_AddHead`, `Node_InsertBefore`, and `Node_InsertAfter`.
  - Build status: Clean build with `ninja -k 0`, 0 errors, 0 unresolved symbols. Ready for device deployment.
