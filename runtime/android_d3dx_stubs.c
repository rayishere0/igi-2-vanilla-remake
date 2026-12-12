#include "igi2.h"

/* Android: the real D3DX minimum lives in runtime/android_d3d8.c, with the
 * call-site signatures declared at the end of include/android_globals.h.
 * The ten int f(void) placeholders that used to be here returned S_OK
 * without writing any out-parameter, which crashed the first caller that
 * dereferenced one. Non-Android builds link d3dx8.lib (or its placeholder),
 * so nothing is needed here on either platform; the file stays so the
 * CMake glob and the history keep a named place for it. */
