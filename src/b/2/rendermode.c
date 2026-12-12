/* b/2/rendermode.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

// source: b/2/rendermode.c:65  [size]
void __cdecl RenderMode_Close()
{
  ;
}

// source: b/2/rendermode.c:77  [anchor-strings]
enum RenderMode_enum __cdecl RenderMode_New(char *zName)
{
  for ( int i = 0; i < 8; i++ )
  {
    if ( !RenderMode_atRenderMode[i].isAllocated )
    {
      RenderMode_atRenderMode[i].zName = zName;
      RenderMode_atRenderMode[i].isAllocated = 1;
      return (enum RenderMode_enum)i;
    }
  }
  LDebug_Error("RenderMode: Failed to create new rendermode '%s'", zName);
  return (enum RenderMode_enum)0;
}

// source: b/2/rendermode.c:104  [anchor-hash]
enum RenderMode_enum __cdecl RenderMode_Delete(enum RenderMode_enum eRenderMode)
{
  if ( (int)eRenderMode >= 0 && (int)eRenderMode < 8 )
  {
    RenderMode_atRenderMode[eRenderMode].isAllocated = 0;
  }
  return eRenderMode;
}

// source: b/2/rendermode.c:120  [anchor-callee]
int __cdecl RenderMode_NewMethod(char *zName)
{
  for ( int i = 0; i < 128; i++ )
  {
    if ( !RenderMode_atRenderModeMethod[i].isAllocated )
    {
      RenderMode_atRenderModeMethod[i].zName = zName;
      RenderMode_atRenderModeMethod[i].isAllocated = 1;
      return i;
    }
  }
  LDebug_Error("RenderMode: Failed to create new method '%s'", zName);
  return 0;
}

// source: b/2/rendermode.c:148  [size]
int __cdecl RenderMode_DeleteMethod(int eRenderModeMethod)
{
  RenderMode_atRenderModeMethod[eRenderModeMethod].isAllocated = 0;
  return eRenderModeMethod;
}

// source: b/2/rendermode.c:168  [size]
enum RenderMode_enum __cdecl RenderMode_SetMethod(
        enum RenderMode_enum eRenderMode,
        int eRenderModeMethod,
        void (__cdecl *pfRenderModeMethod)(void *))
{
  enum RenderMode_enum result; // eax

  result = eRenderModeMethod + 130 * eRenderMode;
  RenderMode_atRenderMode[0].apfRenderModeMethod[result] = pfRenderModeMethod;
  return result;
}

// source: b/2/rendermode.c:191  [anchor-callee]
void __cdecl RenderMode_EnumerateRenderModes(
        void (__cdecl *pfRenderModeEnumerateCallback)(struct RenderModeEnumerateContext_s *, void *),
        void *pxContext)
{
  struct RenderModeEnumerateContext_s tRenderModeEnumerateContext;

  for ( int i = 0; i < 8; i++ )
  {
    if ( RenderMode_atRenderMode[i].isAllocated )
    {
      tRenderModeEnumerateContext.eRenderMode = (enum RenderMode_enum)i;
      tRenderModeEnumerateContext.zRenderMode = (char *)RenderMode_atRenderMode[i].zName;
      pfRenderModeEnumerateCallback(&tRenderModeEnumerateContext, pxContext);
    }
  }
}

// source: b/2/rendermode.c:219  [anchor-hash]
enum RenderMode_enum __cdecl RenderMode_SetActiveRenderMode(
        enum RenderMode_enum eRenderMode)
{
  if ( eRenderMode != RenderMode_eActiveRenderMode && (int)eRenderMode >= 0 && (int)eRenderMode < 8 )
  {
    memcpy(
      &RenderMode_tActiveRenderMode,
      &RenderMode_atRenderMode[eRenderMode],
      sizeof(RenderMode_tActiveRenderMode));
    RenderMode_eActiveRenderMode = eRenderMode;
  }
  return eRenderMode;
}

// source: b/2/rendermode.c:238  [size]
void __cdecl RenderMode_InvalidateActiveRenderMode()
{
  RenderMode_eActiveRenderMode = -1;
}

// source: b/2/rendermode.c:251  [size]
enum RenderMode_enum __cdecl RenderMode_GetActiveRenderMode()
{
  return RenderMode_eActiveRenderMode;
}

// source: b/2/rendermode.c:264  [anchor-hash]
enum RenderMode_enum __cdecl RenderMode_PopRenderMode()
{
  enum RenderMode_enum result; // eax

  result = RenderMode_aeRenderModeStack[RenderMode_nSP];
  if ( result == -1 )
  {
    RenderMode_eActiveRenderMode = -1;
    return -1;
  }
  else
  {
    ++RenderMode_nSP;
    if ( result != RenderMode_eActiveRenderMode && (int)result >= 0 && (int)result < 8 )
    {
      memcpy(
        &RenderMode_tActiveRenderMode,
        &RenderMode_atRenderMode[result],
        sizeof(RenderMode_tActiveRenderMode));
      RenderMode_eActiveRenderMode = result;
    }
  }
  return result;
}

// source: b/2/rendermode.c:291  [anchor-mhash]
void __cdecl RenderMode_PushRenderMode(enum RenderMode_enum eRenderMode)
{
  bool v1; // zf

  v1 = eRenderMode == RenderMode_eActiveRenderMode;
  RenderMode_aeRenderModeStack[--RenderMode_nSP] = RenderMode_eActiveRenderMode;
  if ( !v1 && (int)eRenderMode >= 0 && (int)eRenderMode < 8 )
  {
    memcpy(
      &RenderMode_tActiveRenderMode,
      &RenderMode_atRenderMode[eRenderMode],
      sizeof(RenderMode_tActiveRenderMode));
    RenderMode_eActiveRenderMode = eRenderMode;
  }
}

// source: b/2/rendermode.c:308  [size]
enum RenderMode_enum __cdecl RenderMode_RenderModeCall(
        enum RenderMode_enum eRenderMode,
        int eRenderModeMethod,
        void *pxContext)
{
  return ((enum RenderMode_enum (*)(void))RenderMode_atRenderMode[eRenderMode].apfRenderModeMethod[eRenderModeMethod])();
}

// source: b/2/rendermode.c:326  [anchor-mhash]
enum RenderMode_enum __cdecl RenderMode_RenderModeCallIfDefined(
        enum RenderMode_enum eRenderMode,
        int eRenderModeMethod,
        void *pxContext)
{
  enum RenderMode_enum result; // eax

  result = (enum RenderMode_enum)RenderMode_atRenderMode[eRenderMode].apfRenderModeMethod[eRenderModeMethod];
  if ( result )
    return ((int (__cdecl *)(void *))result)(pxContext);
  return result;
}
