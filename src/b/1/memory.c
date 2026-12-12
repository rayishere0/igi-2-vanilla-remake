/* b/1/memory.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"
#ifdef __ANDROID__
#include <android/log.h>
#endif

// source: b/1/memory.c:226  [anchor-caller]
void __cdecl Mem_ParseBreakOnAlloc(char *zArg)
{
  int v1; // ecx

  Mem_nBreakOnAlloc = String_GetInteger(v1, zArg);
  Mem_isBreakOnAlloc = true;
}

// source: b/1/memory.c:423  [size]
void __cdecl Mem_PrintLog()
{
  ;
}

// source: b/1/memory.c:474  [anchor-strings]
void *__cdecl Mem_AllocFn(int nSize, int nAlignment)
{
  size_t v4; // ebx
  struct MemHeader_s *v5; // eax
  struct MemHeader_s *v6; // esi
  struct MemHeader_s *ptHead; // ecx
  struct MemHeader_s *ptNext; // eax
  int i; // edx
  int nAllocated; // edi
  int v11; // ebp
  void *v12; // ebx
  bool v13; // zf
  int nSizea = *(int *)&nSize; // [esp+14h] [ebp+4h] ARGSLOT

  if (nAlignment < (int)sizeof(void *))
    nAlignment = (int)sizeof(void *);
  v4 = (size_t)nAlignment + (size_t)nSize + sizeof(struct MemHeader_s) + sizeof(void *);
  ++Mem_nCurrentAllocations;
  nSizea = (int)v4;
  v5 = (struct MemHeader_s *)malloc(v4);
  v6 = v5;
  if ( !v5 )
  {
    ptHead = Mem_sMemList.ptHead;
    ptNext = Mem_sMemList.ptHead->ptNext;
    for ( i = 0; ptNext; v6 = (struct MemHeader_s *)((char *)v6 + v11) )
    {
      nAllocated = ptHead->nAllocated;
      v11 = ptHead->nSize;
      ptHead = ptNext;
      ptNext = ptNext->ptNext;
      i += nAllocated;
    }
    LDebug_Error(
      "Mem_Alloc() failed to allocate %d bytes.\r\nTotal allocated by user: %d.\r\nTotal by Mem_Alloc():%d.",
      v4,
      v6,
      i);
    abort();
  }
  {
    uintptr_t raw = (uintptr_t)v5 + sizeof(struct MemHeader_s) + sizeof(void *);
    uintptr_t aligned = (raw + (uintptr_t)nAlignment - 1) & ~((uintptr_t)nAlignment - 1);
    v12 = (void *)aligned;
    *((uintptr_t *)((char *)v12 - sizeof(void *))) = (uintptr_t)v5;
  }
  v13 = Mem_isInitialised == 0;
  v5->ptPrev = nullptr;
  v5->ptNext = nullptr;
  if ( v13 )
    Mem_Open();
  List_AddTail((void *)v6, (intptr_t)&Mem_sMemList);
#ifdef __ANDROID__
  if (nSize <= 64)
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "Mem alloc size=%d mem=%p header=%p prev=%p next=%p list=%p",
                        nSize, v12, v6, v6->ptPrev, v6->ptNext, &Mem_sMemList);
#endif
  v6->nAllocated = nSizea;
  v6->nSize = nSize;
  v6->pxMem = v12;
  memset(v12, 0xABu, nSize);
  return v12;
}

// source: b/1/memory.c:614  [anchor-callee]
void __cdecl Mem_DeAllocFn(void *pxMem)
{
  struct MemHeader_s *v1; // esi

  if ( pxMem )
  {
    v1 = (struct MemHeader_s *)*((uintptr_t *)((char *)pxMem - sizeof(void *)));
#ifdef __ANDROID__
    __android_log_print(ANDROID_LOG_INFO, "IGI2", "Mem free mem=%p header=%p prev=%p next=%p hdrMem=%p size=%d list=%p",
                        pxMem, v1, v1->ptPrev, v1->ptNext, v1->pxMem, v1->nSize, &Mem_sMemList);
#endif
    --Mem_nCurrentAllocations;
    Node_Remove((void **)v1);
    memset(v1->pxMem, 0xCDu, (size_t)v1->nSize);
    free((void *)v1);
  }
}

// source: b/1/memory.c:795  [size]
void __cdecl Mem_EnableAllocation()
{
  ;
}

// source: b/1/memory.c:810  [size]
void __cdecl Mem_DisableAllocation()
{
  ;
}

// source: b/1/memory.c:825  [size]
void __cdecl Mem_PushAllocationState(enum bool isAllocationEnabled)
{
  ;
}

// source: b/1/memory.c:844  [size]
void __cdecl Mem_PopAllocationState()
{
  ;
}

// source: b/1/memory.c:862  [size]
enum bool __cdecl Mem_AllocationEnabled()
{
  return true;
}

// source: b/1/memory.c:946  [anchor-hash]
void __cdecl Mem_Open()
{
  Mem_sMemList.ptHead = (struct MemHeader_s *)&Mem_sMemList.ptMiddle;
  Mem_sMemList.ptTail = (struct MemHeader_s *)&Mem_sMemList;
  Mem_sMemList.ptMiddle = nullptr;
  Mem_isInitialised = 1;
#ifdef __ANDROID__
  __android_log_print(ANDROID_LOG_INFO, "IGI2", "Mem_Open list=%p head=%p middle=%p tail=%p",
                      &Mem_sMemList, Mem_sMemList.ptHead, Mem_sMemList.ptMiddle, Mem_sMemList.ptTail);
#endif
  Memory_nStackPtr = 16;
  AppMain_FindPrefix(AppContext_tAppContext.zCmdLine, "BreakOnAllocID:", Mem_ParseBreakOnAlloc);
}

// source: b/1/memory.c:966  [anchor-hash]
void __cdecl Mem_Close()
{
  struct MemHeader_s *ptHead; // eax
  struct MemHeader_s *i; // ebp
  void *pxMem; // eax
  struct MemHeader_s *v3; // esi

  ptHead = Mem_sMemList.ptHead;
  for ( i = Mem_sMemList.ptHead->ptNext; i; i = i->ptNext )
  {
    pxMem = ptHead->pxMem;
    if ( pxMem )
    {
      v3 = (struct MemHeader_s *)*((uintptr_t *)((char *)pxMem - sizeof(void *)));
      --Mem_nCurrentAllocations;
      Node_Remove((void **)v3);
      memset(v3->pxMem, 0xCDu, (size_t)v3->nSize);
      free((void *)v3);
    }
    ptHead = i;
  }
  Mem_isInitialised = 0;
}
