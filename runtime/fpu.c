/* The original game computed maths on the x87 unit under specific precision/rounding settings.
   On ARM64 (Android), there is no x87 FPU; maths uses IEEE-754 double precision via NEON/SIMD
   and the hardware rounding mode (round-to-nearest). This is now a no-op stub; any subtle
   floating-point differences vs retail must be found through replay verification. */
#include <math.h>

static void __cdecl Igi2_InitFpuMaths(void)
{
    /* No x87 on ARM64: nothing to configure */
}

/* run before main: constructor/initializer attribute */
#ifdef _MSC_VER
#pragma section(".CRT$XCT", read)
__declspec(allocate(".CRT$XCT")) static void (__cdecl *const kInitFpuMaths)(void) = Igi2_InitFpuMaths;
#else
__attribute__((constructor(102))) static void Igi2_InitFpuMaths_Ctor(void)
{
    Igi2_InitFpuMaths();
}
#endif
