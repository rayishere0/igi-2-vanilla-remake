/* c/0/symbol.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"
#ifdef __ANDROID__
#include <android/log.h>
#endif

// source: c/0/symbol.c:83  [anchor-hash]
void __cdecl Symbol_InvalidateSymbolReferences(struct ScriptSymbol_s *ptScriptSymbol)
{
  struct ScriptSymbolReference_s *ptHead; // ecx
  struct ScriptSymbolReference_s *i; // eax

  ptHead = Symbol_tAllocatedReferenceList.ptHead;
  for ( i = Symbol_tAllocatedReferenceList.ptHead->ptNext; i; i = i->ptNext )
  {
    if ( ptHead->ptScriptSymbol == ptScriptSymbol )
      ptHead->ptScriptSymbol = nullptr;
    ptHead = i;
  }
}

// source: c/0/symbol.c:154  [anchor-hash]
int __cdecl Symbol_AddReferenceBlock(int nReferences)
{
  int v1 = nReferences;
  struct ScriptSymbolReferenceBlock_s *v2 = (struct ScriptSymbolReferenceBlock_s *)Mem_AllocFn(
      sizeof(struct ScriptSymbolReferenceBlock_s) + nReferences * sizeof(struct ScriptSymbolReference_s), 4);
  v2->ptNext = nullptr;
  v2->ptPrev = nullptr;
  struct ScriptSymbolReferenceBlock_s *v3 = (struct ScriptSymbolReferenceBlock_s *)List_AddTail(v2, (intptr_t)&Symbol_tScriptSymbolReferenceBlockList);
  struct ScriptSymbolReference_s *pRef = (struct ScriptSymbolReference_s *)(v3 + 1);
  v3->ptScriptSymbolReferenceBlock = pRef;
  for ( int i = 0; i < v1; ++i )
  {
    pRef->ptNext = nullptr;
    pRef->ptPrev = nullptr;
    pRef->ptScriptSymbol = nullptr;
    List_AddTail(pRef, (intptr_t)&Symbol_tFreeReferenceList);
    pRef++;
  }
  return (int)(intptr_t)pRef;
}

// source: c/0/symbol.c:188  [size]
void __cdecl Symbol_RemoveReferenceBlock(struct ScriptSymbolReferenceBlock_s *ptBlock)
{
  void *v1;

  v1 = (void *)Node_Remove((void **)ptBlock);
  if ( v1 )
  {
    Mem_DeAllocFn(v1);
  }
}

// source: c/0/symbol.c:213  [anchor-callee]
void __cdecl Symbol_Register(
        char *zName,
        struct Result_s *(__cdecl *pfSymbolParse__)(struct Result_s *retstr, void *, struct ArgList_s *),
        void *pxContext,
        int nSize,
        enum QScriptSymbolClass_e eClass,
        enum QScriptSymbolType_e eType,
        enum QScriptSymbolLifespan_e eLifespan)
{
  size_t nameLen = strlen(zName);
  struct ScriptSymbol_s *v7 = (struct ScriptSymbol_s *)Mem_AllocFn(sizeof(struct ScriptSymbol_s) + nameLen + 1, 4);
  memset(v7, 0, sizeof(struct ScriptSymbol_s));
  char *zStoredName = (char *)(v7 + 1);
  strcpy(zStoredName, zName);
  v7->pfSymbolParse = (struct Result_s (*)(void *, struct ArgList_s *))pfSymbolParse__;
  v7->pxUserdata = pxContext;
  v7->nSize = nSize;
  v7->eClass = eClass;
  v7->eType = eType;
  v7->zSymbolName = zStoredName;
  v7->eLifespan = eLifespan;
  struct QHashTable_s *v8 = Symbol_ptSymbolHashTable;
  struct QHashTable_s *v9 = v8;
  int v10 = v8->tPrivate.pfHashFunction(v8->tPrivate.nHashTableSize, zStoredName);
  Symbol_ptSymbolHashTable->tPrivate.pfCreateElement(v9, v10, (const void *)zStoredName, (const void *)v7);
  QVector_AddElement(Symbol_ptSymbolVector, v7);
}

// source: c/0/symbol.c:254  [size]
char *__cdecl Symbol_FindFunction(
        struct Result_s *(__cdecl *pfSymbolParse__)(struct Result_s *retstr, void *, struct ArgList_s *))
{
  char *result = nullptr;
  int v2 = 0;
  void **i;
  if ( Symbol_ptSymbolVector->tPrivate.nElements )
  {
    for ( i = Symbol_ptSymbolVector->tPrivate.papxElement;
          (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))((struct ScriptSymbol_s *)*i)->pfSymbolParse != pfSymbolParse__;
          ++i )
    {
      if ( ++v2 >= Symbol_ptSymbolVector->tPrivate.nElements )
        return result;
    }
    return (char *)((struct ScriptSymbol_s *)*i)->zSymbolName;
  }
  return result;
}

// source: c/0/symbol.c:293  [size]
char *__cdecl Symbol_FindName(void *pxContext)
{
  char *result = nullptr;
  int v2 = 0;
  void **i;
  if ( Symbol_ptSymbolVector->tPrivate.nElements )
  {
    for ( i = Symbol_ptSymbolVector->tPrivate.papxElement; ((struct ScriptSymbol_s *)*i)->pxUserdata != pxContext; ++i )
    {
      if ( ++v2 >= Symbol_ptSymbolVector->tPrivate.nElements )
        return result;
    }
    return (char *)((struct ScriptSymbol_s *)*i)->zSymbolName;
  }
  return result;
}

// source: c/0/symbol.c:331  [anchor-hash]
void __cdecl Symbol_Remove(char *zName)
{
  struct QHashTable_s *v2; // edi
  unsigned int v3; // eax
  struct ScriptSymbol_s *v5; // ebx
  struct QHashTable_s *v6; // edi
  unsigned int v7; // eax
  struct QVector_s *v8; // edx
  unsigned int v9; // eax
  void **papxElement; // esi
  unsigned int v11; // edi
  enum bool isStrictOrder; // esi
  void **v13; // edx
  struct ScriptSymbolReference_s *ptHead; // ecx
  struct ScriptSymbolReference_s *i; // eax

  v2 = Symbol_ptSymbolHashTable;
  v3 = Symbol_ptSymbolHashTable->tPrivate.pfHashFunction(Symbol_ptSymbolHashTable->tPrivate.nHashTableSize, zName);
  v5 = (struct ScriptSymbol_s *)((void *(__cdecl *)(struct QHashTable_s *, unsigned int, const void *))Symbol_ptSymbolHashTable->tPrivate.pfFindElement)(v2, v3, (const void *)(zName));
  if ( !v5 || !v5->zSymbolName )
  {
    LDebug_Error((char *)&stru_688EF4.isAsync, zName);
    abort();
  }
  v6 = Symbol_ptSymbolHashTable;
  v7 = Symbol_ptSymbolHashTable->tPrivate.pfHashFunction(Symbol_ptSymbolHashTable->tPrivate.nHashTableSize, zName);
  ((void  (__cdecl *)(struct QHashTable_s *, unsigned int, const void *))Symbol_ptSymbolHashTable->tPrivate.pfDeleteElement)(v6, v7, (const void *)(zName));
  v8 = Symbol_ptSymbolVector;
  v9 = 0;
  if ( Symbol_ptSymbolVector->tPrivate.nElements )
  {
    papxElement = Symbol_ptSymbolVector->tPrivate.papxElement;
    while ( *papxElement != v5 )
    {
      ++v9;
      ++papxElement;
      if ( v9 >= Symbol_ptSymbolVector->tPrivate.nElements )
        goto LABEL_12;
    }
    v11 = Symbol_ptSymbolVector->tPrivate.nElements - 1;
    Symbol_ptSymbolVector->tPrivate.nElements = v11;
    if ( v9 < v11 )
    {
      isStrictOrder = v8->tPrivate.isStrictOrder;
      v13 = v8->tPrivate.papxElement;
      if ( isStrictOrder )
        memmove(&v13[v9], &v13[v9 + 1], sizeof(void *) * (v11 - v9));
      else
        v13[v9] = v13[v11];
    }
  }
LABEL_12:
  ptHead = Symbol_tAllocatedReferenceList.ptHead;
  for ( i = Symbol_tAllocatedReferenceList.ptHead->ptNext; i; i = i->ptNext )
  {
    if ( ptHead->ptScriptSymbol == v5 )
      ptHead->ptScriptSymbol = nullptr;
    ptHead = i;
  }
#ifdef __ANDROID__
  /* The retail allocator's intrusive header links become invalid for this
   * temporary Config symbol on ARM64; keep the detached record allocated. */
  __android_log_print(ANDROID_LOG_WARN, "IGI2", "Keeping removed ScriptSymbol allocation alive on Android: %s", zName);
#else
  Mem_DeAllocFn(v5);
#endif
}

// source: c/0/symbol.c:371  [anchor-callee]
char *__cdecl Symbol_Find(char *zName, struct ScriptSymbol_s **pptScriptSymbol)
{
  char *zSymbolName; // edi
  struct QHashTable_s *v3; // esi
  int v4; // eax
  struct ScriptSymbol_s *v5; // eax

  zSymbolName = nullptr;
  v3 = Symbol_ptSymbolHashTable;
  v4 = Symbol_ptSymbolHashTable->tPrivate.pfHashFunction(Symbol_ptSymbolHashTable->tPrivate.nHashTableSize, zName);
  v5 = (struct ScriptSymbol_s *)Symbol_ptSymbolHashTable->tPrivate.pfFindElement(v3, v4, (const void *)(zName));
  if ( v5 )
    zSymbolName = v5->zSymbolName;
  if ( pptScriptSymbol )
    *pptScriptSymbol = v5;
  return zSymbolName;
}

// source: c/0/symbol.c:404  [anchor-mhash]
void __cdecl Script_EnumerateSymbols(
        void (__cdecl *pfCallback)(char *, void *, void *),
        void *pxContext)
{
  unsigned int nElements = Symbol_ptSymbolVector->tPrivate.nElements;
  for ( unsigned int i = 0; i < nElements; ++i )
  {
    struct ScriptSymbol_s *pSym = (struct ScriptSymbol_s *)Symbol_ptSymbolVector->tPrivate.papxElement[i];
    pfCallback((char *)pSym->zSymbolName, pSym, pxContext);
  }
}

// source: c/0/symbol.c:435  [anchor-caller]
struct ScriptSymbolReference_s *__cdecl Symbol_NewReference(char *zSymbol)
{
  struct QHashTable_s *v1 = Symbol_ptSymbolHashTable;
  unsigned int v2 = Symbol_ptSymbolHashTable->tPrivate.pfHashFunction(Symbol_ptSymbolHashTable->tPrivate.nHashTableSize, zSymbol);
  void *v3 = ((void *(__cdecl *)(struct QHashTable_s *, unsigned int, const void *))Symbol_ptSymbolHashTable->tPrivate.pfFindElement)(v1, v2, (const void *)(zSymbol));
  struct ScriptSymbol_s *v5 = (struct ScriptSymbol_s *)v3;
  if ( !v3 || !v5->zSymbolName )
    return nullptr;
  if ( Symbol_tFreeReferenceList.ptHead == (struct ScriptSymbolReference_s *)&Symbol_tFreeReferenceList.ptMiddle )
    Symbol_AddReferenceBlock(1024);
  struct ScriptSymbolReference_s *v6 = (struct ScriptSymbolReference_s *)List_RemHead(0, &Symbol_tFreeReferenceList);
  v6->ptScriptSymbol = v5;
  struct ScriptSymbolReference_s *result = (struct ScriptSymbolReference_s *)List_AddHead(v6, (intptr_t)&Symbol_tAllocatedReferenceList);
  unsigned int v8 = ++Symbol_nReferencesUsed;
  if ( Symbol_nReferencesUsed > Symbol_nMaxReferencesUsed )
    Symbol_nMaxReferencesUsed = v8;
  return result;
}

// source: c/0/symbol.c:472  [anchor-callee]
struct ScriptSymbolReference_s *__cdecl Symbol_DeleteReference(
        struct ScriptSymbolReference_s *ptScriptSymbolReference)
{
  void *v1 = Node_Remove(ptScriptSymbolReference);
  struct ScriptSymbolReference_s *result = (struct ScriptSymbolReference_s *)List_AddHead(v1, (intptr_t)&Symbol_tFreeReferenceList);
  --Symbol_nReferencesUsed;
  return result;
}

// source: c/0/symbol.c:490  [anchor-hash]
void __cdecl Symbol_Open()
{
  struct QHashTable_s *v0; // esi
  void *v1; // edi
  void **v2; // esi
  struct QVector_s *v3; // eax

  v0 = (struct QHashTable_s *)Mem_AllocFn(sizeof(struct QHashTable_s), 4);
  v0->tPrivate.nHashTableSize = 4999;
  v0->tPrivate.pfHashFunction = (unsigned int (*)(unsigned int, const void *))QHashTable_StringHashFunction;
  v0->tPrivate.pfCompareKey = (int (*)(const void *, const void *))QHashTable_StringCompareKeyFunction;
  v0->tPrivate.pfDuplicateKey = nullptr;
  v0->tPrivate.pfCreateElement = (void (*)(struct QHashTable_s *, unsigned int, const void *, const void *))QHashTable_CreateElementClosed;
  v0->tPrivate.pfFindElement = (void *(*)(struct QHashTable_s *, unsigned int, const void *))QHashTable_FindElementClosed;
  v0->tPrivate.pfDeleteElement = (void (*)(struct QHashTable_s *, unsigned int, const void *))QHashTable_DeleteElementClosed;
  v0->tPrivate.pfMap = (void (*)(struct QHashTable_s *, void (*)(struct QHashTable_s *, const void *, void *, void *), void *))QHashTable_MapClosed;
  v0->tPrivate.nEntries = 0;
  v1 = Mem_AllocFn(4999 * (2 * sizeof(void *)), 4);
  v0->tPrivate.papxElement = v1;
  memset(v1, 0, 4999 * (2 * sizeof(void *)));
  Symbol_ptSymbolHashTable = v0;
  v2 = (void **)Mem_AllocFn(4999 * sizeof(void *), 4);
  v3 = (struct QVector_s *)Mem_AllocFn(sizeof(struct QVector_s), 4);
  v3->tPrivate.papxElement = v2;
  v3->tPrivate.nReallocSize = 0;
  v3->tPrivate.nElements = 0;
  v3->tPrivate.isPrivateMem = false;
  v3->tPrivate.isStrictOrder = false;
  v3->tPrivate.nArraySize = 4999;
  Symbol_nMaxReferencesUsed = 0;
  Symbol_nReferencesUsed = 0;
  Symbol_tScriptSymbolReferenceBlockList.ptMiddle = nullptr;
  Symbol_tFreeReferenceList.ptMiddle = nullptr;
  Symbol_tAllocatedReferenceList.ptMiddle = nullptr;
  Symbol_ptSymbolVector = v3;
  Symbol_tScriptSymbolReferenceBlockList.ptHead = (struct ScriptSymbolReferenceBlock_s *)&Symbol_tScriptSymbolReferenceBlockList.ptMiddle;
  Symbol_tScriptSymbolReferenceBlockList.ptTail = (struct ScriptSymbolReferenceBlock_s *)&Symbol_tScriptSymbolReferenceBlockList;
  Symbol_tFreeReferenceList.ptHead = (struct ScriptSymbolReference_s *)&Symbol_tFreeReferenceList.ptMiddle;
  Symbol_tFreeReferenceList.ptTail = (struct ScriptSymbolReference_s *)&Symbol_tFreeReferenceList;
  Symbol_tAllocatedReferenceList.ptHead = (struct ScriptSymbolReference_s *)&Symbol_tAllocatedReferenceList.ptMiddle;
  Symbol_tAllocatedReferenceList.ptTail = (struct ScriptSymbolReference_s *)&Symbol_tAllocatedReferenceList;
}

// source: c/0/symbol.c:513  [anchor-hash]
void __cdecl Symbol_Close()
{
  struct QHashTable_s *v0; // esi
  unsigned int nElements; // esi
  int v2; // esi
  struct ScriptSymbolReferenceBlock_s *ptHead; // eax
  struct ScriptSymbolReferenceBlock_s *i; // ebx
  _DWORD **v5; // eax
  int v6; // esi

  v0 = Symbol_ptSymbolHashTable;
  if ( Symbol_ptSymbolHashTable )
  {
    if ( (int)Symbol_ptSymbolVector->tPrivate.nElements > 0 )
    {
      nElements = Symbol_ptSymbolVector->tPrivate.nElements;
      do
      {
        struct ScriptSymbol_s *pSym = (struct ScriptSymbol_s *)*Symbol_ptSymbolVector->tPrivate.papxElement;
        Symbol_Remove((char *)pSym->zSymbolName);
        --nElements;
      }
      while ( nElements );
      v0 = Symbol_ptSymbolHashTable;
    }
    QHashTable_DeAlloc(v0);
    if ( v0 )
    {
      Mem_DeAllocFn(v0);
    }
    QVector_Delete(Symbol_ptSymbolVector);
    Symbol_ptSymbolHashTable = nullptr;
    Symbol_ptSymbolVector = nullptr;
  }
  ptHead = Symbol_tScriptSymbolReferenceBlockList.ptHead;
  for ( i = Symbol_tScriptSymbolReferenceBlockList.ptHead->ptNext; i; i = i->ptNext )
  {
    v5 = (struct Node_s *)Node_Remove((void **)ptHead);
    if ( v5 )
    {
      Mem_DeAllocFn(v5);
    }
    ptHead = i;
  }
}
