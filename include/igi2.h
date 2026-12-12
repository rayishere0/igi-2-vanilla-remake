/* Everything a decompiled source file sees. The system headers (via igi2_types.h) come first so
   decomp_defs.h can replace windows.h's read-only LOBYTE/LOWORD with assignable ones. */
#pragma once

#if defined(__ANDROID__) || defined(ANDROID)
#include "generated/igi2_types.android.h"
#else
#include "platform_types.h"
#include "generated/igi2_types.h"
#endif
#include "decomp_defs.h"
#include "mss_api.h"
#include "support.h"
#if defined(__ANDROID__) || defined(ANDROID)
#include "win32_compat.h"
#endif
#if defined(__ANDROID__) || defined(ANDROID)
/* Generated variants whose #include points at igi2_types.android.h; the originals
   stay pristine.  Produced by tools/make_android_headers.py. */
/* NDK stdbool.h makes `bool` a macro; generated headers contain `typedef enum bool ...`. */
#pragma push_macro("bool")
#undef bool
#include "generated/igi2_protos.android.h"
#include "generated/igi2_globals.android.h"
#pragma pop_macro("bool")
#include "android_globals.h"
#else
#include "generated/igi2_protos.h"
#include "generated/igi2_globals.h"
#endif
#include <stdint.h> /* For uintptr_t */

extern void *IGI2_ptImageBase;
