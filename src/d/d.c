/* d/d.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"
#if defined(__ANDROID__) || defined(ANDROID)
#include "android_d3d8.h"
#define IGI2_RDR_BC3(stage) Igi2_RendererBreadcrumbV3(stage)
#else
#define IGI2_RDR_BC3(stage) ((void)0)
#endif

// source: d/d.c:32  [anchor-caller]
void __cdecl D_Open()
{
  B_Open();
  Script_Open();
  IGI2_RDR_BC3("D_Open: Script_Open returned");
  QTask_Open();
  IGI2_RDR_BC3("D_Open: QTask_Open returned");
}

// source: d/d.c:54  [layout]
void __cdecl D_Close()
{
  QTask_Close();
  Symbol_Close();
  B_Close();
}
