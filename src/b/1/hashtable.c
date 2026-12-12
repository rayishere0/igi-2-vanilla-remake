/* b/1/hashtable.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

#if defined(__ANDROID__) || defined(ANDROID)
#include <android/log.h>
#endif

/* The retail hash table used two 4-byte link words per chained node and a 12-byte
   bucket ({head, middle, tail}).  On LP64 those link words are pointers: the node is
   32 bytes and the bucket 24.  The layouts live here because only this file reaches
   into tPrivate.papxElement. */
struct QHashTableChainedNode_s {
  struct QHashTableChainedNode_s *ptNext;
  struct QHashTableChainedNode_s *ptPrev;
  const void *pxKey;
  void *pxValue;
};

struct QHashTableChainedBucket_s {
  struct QHashTableChainedNode_s *ptHead;
  struct QHashTableChainedNode_s *ptMiddle;
  struct QHashTableChainedNode_s *ptTail;
};

struct QHashTableClosedBucket_s {
  const void *pxKey;
  void *pxValue;
};

// source: b/1/hashtable.c:81  [anchor-mhash]
void __cdecl QHashTable_CreateElementChained(
        struct QHashTable_s *ptHashTable,
        unsigned int nHashValue,
        void *pxKey,
        void *pxValue)
{
  struct QHashTableChainedBucket_s *ptBucket;
  struct QHashTableChainedNode_s *ptNew;
  void *(*pfDuplicateKey)(const void *);

  ptBucket = (struct QHashTableChainedBucket_s *)ptHashTable->tPrivate.papxElement + nHashValue;
  ptNew = (struct QHashTableChainedNode_s *)Mem_AllocFn(sizeof(struct QHashTableChainedNode_s), 4);
  ptNew->ptNext = nullptr;
  ptNew->ptPrev = ptBucket->ptTail;
  ptNew->pxValue = pxValue;
  pfDuplicateKey = ptHashTable->tPrivate.pfDuplicateKey;
  ptNew->pxKey = pfDuplicateKey ? pfDuplicateKey(pxKey) : pxKey;
  if ( ptBucket->ptTail )
    ptBucket->ptTail->ptNext = ptNew;
  else
    ptBucket->ptHead = ptNew;
  ptBucket->ptTail = ptNew;
  ++ptHashTable->tPrivate.nEntries;
}

// source: b/1/hashtable.c:109  [anchor-mhash]
void *__cdecl QHashTable_FindElementChained(
        struct QHashTable_s *ptHashTable,
        unsigned int nHashValue,
        void *pxKey)
{
  struct QHashTableChainedBucket_s *ptBucket;
  struct QHashTableChainedNode_s *ptNode;

  ptBucket = (struct QHashTableChainedBucket_s *)ptHashTable->tPrivate.papxElement + nHashValue;
  for ( ptNode = ptBucket->ptHead; ptNode; ptNode = ptNode->ptNext )
  {
    if ( !ptHashTable->tPrivate.pfCompareKey((void *)ptNode->pxKey, pxKey) )
      return ptNode->pxValue;
  }
  return nullptr;
}

// source: b/1/hashtable.c:140  [anchor-mhash]
void __cdecl QHashTable_DeleteElementChained(
        struct QHashTable_s *ptHashTable,
        unsigned int nHashValue,
        void *pxKey)
{
  struct QHashTableChainedBucket_s *ptBucket;
  struct QHashTableChainedNode_s *ptNode;

  ptBucket = (struct QHashTableChainedBucket_s *)ptHashTable->tPrivate.papxElement + nHashValue;
  for ( ptNode = ptBucket->ptHead; ptNode; ptNode = ptNode->ptNext )
  {
    if ( !ptHashTable->tPrivate.pfCompareKey((void *)ptNode->pxKey, pxKey) )
      break;
  }
  if ( !ptNode )
    return;
  if ( ptNode->ptPrev )
    ptNode->ptPrev->ptNext = ptNode->ptNext;
  else
    ptBucket->ptHead = ptNode->ptNext;
  if ( ptNode->ptNext )
    ptNode->ptNext->ptPrev = ptNode->ptPrev;
  else
    ptBucket->ptTail = ptNode->ptPrev;
  if ( ptHashTable->tPrivate.pfDuplicateKey )
    Mem_DeAllocFn((void *)ptNode->pxKey);
  Mem_DeAllocFn(ptNode);
  --ptHashTable->tPrivate.nEntries;
}

// source: b/1/hashtable.c:174  [anchor-mhash]
void __cdecl QHashTable_MapChained(
        struct QHashTable_s *ptHashTable,
        void (__cdecl *pfElementCallback)(struct QHashTable_s *, void *, void *, void *),
        void *pxContext)
{
  struct QHashTableChainedBucket_s *ptBucket;
  struct QHashTableChainedNode_s *ptNode;
  unsigned int i;

  for ( i = 0; i < ptHashTable->tPrivate.nHashTableSize; ++i )
  {
    ptBucket = (struct QHashTableChainedBucket_s *)ptHashTable->tPrivate.papxElement + i;
    for ( ptNode = ptBucket->ptHead; ptNode; ptNode = ptNode->ptNext )
      pfElementCallback(ptHashTable, (void *)ptNode->pxKey, ptNode->pxValue, pxContext);
  }
}

// source: b/1/hashtable.c:213  [anchor-mhash]
void __cdecl QHashTable_CreateElementClosed(
        struct QHashTable_s *ptHashTable,
        unsigned int nHashValue,
        void *pxKey,
        void *pxValue)
{
  unsigned int v4; // eax
  struct QHashTableClosedBucket_s *ptBucket;
  void *(*pfDuplicateKey)(const void *);

  v4 = nHashValue;
  ptBucket = (struct QHashTableClosedBucket_s *)ptHashTable->tPrivate.papxElement + nHashValue;
  while ( ptBucket->pxKey )
  {
    if ( ptBucket->pxKey == (const void *)-1 )
      break;
    if ( ++v4 >= ptHashTable->tPrivate.nHashTableSize )
      v4 = 0;
    ptBucket = (struct QHashTableClosedBucket_s *)ptHashTable->tPrivate.papxElement + v4;
  }
  pfDuplicateKey = ptHashTable->tPrivate.pfDuplicateKey;
  ptBucket->pxKey = pfDuplicateKey ? pfDuplicateKey(pxKey) : pxKey;
  ptBucket->pxValue = pxValue;
  ++ptHashTable->tPrivate.nEntries;
}

// source: b/1/hashtable.c:254  [anchor-mhash]
void *__cdecl QHashTable_FindElementClosed(
        struct QHashTable_s *ptHashTable,
        unsigned int nHashValue,
        void *pxKey)
{
  unsigned int v3; // edi
  struct QHashTableClosedBucket_s *ptBucket;

  v3 = nHashValue;
  ptBucket = (struct QHashTableClosedBucket_s *)ptHashTable->tPrivate.papxElement + nHashValue;
  if ( !ptBucket->pxKey )
    return nullptr;
  while ( ptBucket->pxKey == (const void *)-1
       || ptHashTable->tPrivate.pfCompareKey((void *)ptBucket->pxKey, pxKey) )
  {
    if ( ++v3 >= ptHashTable->tPrivate.nHashTableSize )
      v3 = 0;
    ptBucket = (struct QHashTableClosedBucket_s *)ptHashTable->tPrivate.papxElement + v3;
    if ( !ptBucket->pxKey )
      return nullptr;
  }
  return ptBucket->pxValue;
}

// source: b/1/hashtable.c:301  [anchor-mhash]
void __cdecl QHashTable_DeleteElementClosed(
        struct QHashTable_s *ptHashTable,
        unsigned int nHashValue,
        void *pxKey)
{
  struct QHashTableClosedBucket_s *ptBucket;

  while ( 1 )
  {
    ptBucket = (struct QHashTableClosedBucket_s *)ptHashTable->tPrivate.papxElement + nHashValue;
    if ( ptBucket->pxKey != (const void *)-1
      && !ptHashTable->tPrivate.pfCompareKey((void *)ptBucket->pxKey, pxKey) )
      break;
    if ( ++nHashValue >= ptHashTable->tPrivate.nHashTableSize )
      nHashValue = 0;
  }
  if ( ptHashTable->tPrivate.pfDuplicateKey )
  {
    if ( ptBucket->pxKey )
      Mem_DeAllocFn((void *)ptBucket->pxKey);
    ptBucket->pxKey = nullptr;
  }
  ptBucket->pxKey = (const void *)-1;
  ptBucket->pxValue = nullptr;
  --ptHashTable->tPrivate.nEntries;
}

// source: b/1/hashtable.c:342  [anchor-mhash]
void __cdecl QHashTable_MapClosed(
        struct QHashTable_s *ptHashTable,
        void (__cdecl *pfElementCallback)(struct QHashTable_s *, void *, void *, void *),
        void *pxContext)
{
  unsigned int i; // edi
  struct QHashTableClosedBucket_s *ptBucket;

  for ( i = 0; i < ptHashTable->tPrivate.nHashTableSize; ++i )
  {
    ptBucket = (struct QHashTableClosedBucket_s *)ptHashTable->tPrivate.papxElement + i;
    if ( ptBucket->pxValue )
      pfElementCallback(ptHashTable, (void *)ptBucket->pxKey, ptBucket->pxValue, pxContext);
  }
}

// source: b/1/hashtable.c:373  [anchor-mhash]
void __cdecl QHashTable_DeleteElementCallback(
        struct QHashTable_s *ptHashTable,
        void *pxKey,
        void *pxValue,
        void *pxContext)
{
  unsigned int v4; // eax

  v4 = ptHashTable->tPrivate.pfHashFunction(ptHashTable->tPrivate.nHashTableSize, pxKey);
  ((void  (__cdecl *)(struct QHashTable_s *, unsigned int, const void *))ptHashTable->tPrivate.pfDeleteElement)(ptHashTable, v4, (const void *)(pxKey));
}

// source: b/1/hashtable.c:394  [anchor-mhash]
void __cdecl QHashTable_Alloc(
        struct QHashTable_s *ptHashTable,
        unsigned int (__cdecl *pfHashFunction)(unsigned int, void *),
        int (__cdecl *pfCompareKey)(void *, void *),
        void *(__cdecl *pfDuplicateKey)(void *),
        enum bool isChained,
        unsigned int nHashTableSize)
{
  void (__cdecl *v6)(struct QHashTable_s *, unsigned int, void *, void *); // eax
  void *(__cdecl *v7)(struct QHashTable_s *, unsigned int, void *); // eax
  void (__cdecl *v8)(struct QHashTable_s *, unsigned int, void *); // eax
  void (__cdecl *v9)(struct QHashTable_s *, void (__cdecl *)(struct QHashTable_s *, void *, void *, void *), void *); // eax
  unsigned int v10; // ebx
  void *v11; // eax
  unsigned int v12; // edx
  int v13; // eax

  ptHashTable->tPrivate.pfHashFunction = (unsigned int (*)(unsigned int, const void *))pfHashFunction;
  ptHashTable->tPrivate.pfDuplicateKey = (void *(*)(const void *))pfDuplicateKey;
  ptHashTable->tPrivate.nHashTableSize = nHashTableSize;
  ptHashTable->tPrivate.pfCompareKey = (int (*)(const void *, const void *))pfCompareKey;
  v6 = (void (*)(struct QHashTable_s *, unsigned int, void *, void *))QHashTable_CreateElementChained;
  if ( isChained == false )
    v6 = (void (*)(struct QHashTable_s *, unsigned int, void *, void *))QHashTable_CreateElementClosed;
  ptHashTable->tPrivate.pfCreateElement = (void (*)(struct QHashTable_s *, unsigned int, const void *, const void *))v6;
  v7 = (void *(*)(struct QHashTable_s *, unsigned int, void *))QHashTable_FindElementChained;
  if ( isChained == false )
    v7 = (void *(*)(struct QHashTable_s *, unsigned int, void *))QHashTable_FindElementClosed;
  ptHashTable->tPrivate.pfFindElement = (void *(*)(struct QHashTable_s *, unsigned int, const void *))v7;
  v8 = (void (*)(struct QHashTable_s *, unsigned int, void *))QHashTable_DeleteElementChained;
  if ( isChained == false )
    v8 = (void (*)(struct QHashTable_s *, unsigned int, void *))QHashTable_DeleteElementClosed;
  ptHashTable->tPrivate.pfDeleteElement = (void (*)(struct QHashTable_s *, unsigned int, const void *))v8;
  v9 = (void (*)(struct QHashTable_s *, void (__cdecl *)(struct QHashTable_s *, void *, void *, void *), void *))QHashTable_MapChained;
  if ( isChained == false )
    v9 = (void (*)(struct QHashTable_s *, void (__cdecl *)(struct QHashTable_s *, void *, void *, void *), void *))QHashTable_MapClosed;
  v10 = nHashTableSize * (isChained != false
        ? (unsigned int)sizeof(struct QHashTableChainedBucket_s)
        : (unsigned int)sizeof(struct QHashTableClosedBucket_s));
  ptHashTable->tPrivate.pfMap = (void (*)(struct QHashTable_s *, void (*)(struct QHashTable_s *, const void *, void *, void *), void *))v9;
  ptHashTable->tPrivate.nEntries = 0;
  v11 = Mem_AllocFn(v10, 4);
  ptHashTable->tPrivate.papxElement = v11;
  memset(v11, 0, v10);
}

// source: b/1/hashtable.c:436  [anchor-callee]
void __cdecl QHashTable_DeAlloc(struct QHashTable_s *ptHashTable)
{
  void *papxElement; // eax

  if ( ptHashTable->tPrivate.nEntries )
    ptHashTable->tPrivate.pfMap(ptHashTable, (void (*)(struct QHashTable_s *, const void *, void *, void *))QHashTable_DeleteElementCallback, nullptr);
  papxElement = ptHashTable->tPrivate.papxElement;
  if ( papxElement )
    Mem_DeAllocFn(papxElement);
  ptHashTable->tPrivate.papxElement = nullptr;
}

// source: b/1/hashtable.c:456  [size]
unsigned int __cdecl QHashTable_CaseInsensitiveStringHashFunction(unsigned int nHashTableSize, void *pxKey)
{
  char *v2; // edi
  char v3; // al
  unsigned int i; // esi
  unsigned int v5; // et2

  v2 = (char *)pxKey;
  v3 = *(_BYTE *)pxKey;
  for ( i = 0; *v2; i = v5 )
  {
    ++v2;
    v5 = 26099587 * (i + tolower(v3)) % nHashTableSize;
    v3 = *v2;
  }
  return i;
}

// source: b/1/hashtable.c:484  [anchor-mhash]
unsigned int __cdecl QHashTable_StringHashFunction(unsigned int nHashTableSize, void *pxKey)
{
  char *v2; // esi
  char v3; // cl
  unsigned int result; // eax
  unsigned int v5; // edx

  v2 = (char *)pxKey;
  v3 = *(_BYTE *)pxKey;
  for ( result = 0; v3; result = v5 )
  {
    v5 = 26099587 * (v3 + result) % nHashTableSize;
    v3 = *++v2;
  }
  return result;
}

// source: b/1/hashtable.c:512  [anchor-mhash]
unsigned int __cdecl QHashTable_FastStringHashFunction(unsigned int nHashTableSize, void *pxKey)
{
  char v2; // cl
  unsigned int i; // eax
  unsigned int v4; // eax

  v2 = *(_BYTE *)pxKey;
  for ( i = 0; v2; pxKey = (char *)pxKey + 1 )
  {
    v4 = v2 + i;
    v2 = *((_BYTE *)pxKey + 1);
    i = 31 * v4;
  }
  return i % nHashTableSize;
}

// source: b/1/hashtable.c:537  [size]
// attributes: thunk
int __cdecl QHashTable_CaseInsensitiveStringCompareKeyFunction(void *pxKey1, void *pxKey2)
{
  return _stricmp((char *)pxKey1, (char *)pxKey2);
}

// source: b/1/hashtable.c:553  [anchor-mhash]
int __cdecl QHashTable_StringCompareKeyFunction(void *pxKey1, void *pxKey2)
{
  return strcmp((char *)pxKey1, (char *)pxKey2);
}

// source: b/1/hashtable.c:569  [anchor-mhash]
void *__cdecl QHashTable_StringDuplicateKeyFunction(void *pxKey)
{
  void *result; // eax

  result = Mem_AllocFn(strlen((char *)pxKey) + 1, 4);
  strcpy((char *)result, (char *)pxKey);
  return result;
}

// source: b/1/hashtable.c:592  [anchor-mhash]
struct QHashTable_s *__cdecl QHashTable_NewEx(
        unsigned int nHashTableSize,
        unsigned int (__cdecl *pfHashFunction)(unsigned int, void *),
        int (__cdecl *pfCompareKey)(void *, void *),
        void *(__cdecl *pfDuplicateKey)(void *),
        enum bool isChained)
{
  struct QHashTable_s *v5; // esi

  v5 = (struct QHashTable_s *)Mem_AllocFn(sizeof(struct QHashTable_s), 4);
  QHashTable_Alloc(v5, pfHashFunction, pfCompareKey, pfDuplicateKey, isChained, nHashTableSize);
  return v5;
}

// source: b/1/hashtable.c:618  [anchor-mhash]
struct QHashTable_s *__cdecl QHashTable_New(
        unsigned int nHashTableSize,
        enum bool isDuplicateKeys,
        enum bool isChained)
{
  struct QHashTable_s *v4; // esi

  v4 = (struct QHashTable_s *)Mem_AllocFn(sizeof(struct QHashTable_s), 4);
  QHashTable_Alloc(
    v4,
    QHashTable_StringHashFunction,
    QHashTable_StringCompareKeyFunction,
    isDuplicateKeys != false ? QHashTable_StringDuplicateKeyFunction : nullptr,
    isChained,
    nHashTableSize);
  return v4;
}

// source: b/1/hashtable.c:636  [anchor-callee]
void __cdecl QHashTable_Delete(struct QHashTable_s *ptHashTable)
{
  QHashTable_DeAlloc(ptHashTable);
  if ( ptHashTable )
    Mem_DeAllocFn(ptHashTable);
}

// source: b/1/hashtable.c:652  [anchor-hash]
void *__cdecl QHashTable_GetElement(struct QHashTable_s *ptHashTable, void *pxKey)
{
  unsigned int v2; // eax

  v2 = ptHashTable->tPrivate.pfHashFunction(ptHashTable->tPrivate.nHashTableSize, pxKey);
  return ((void * (__cdecl *)(struct QHashTable_s *, unsigned int, const void *))ptHashTable->tPrivate.pfFindElement)(ptHashTable, v2, (const void *)(pxKey));
}

// source: b/1/hashtable.c:672  [anchor-mhash]
void *__cdecl QHashTable_AddElement(
        struct QHashTable_s *ptHashTable,
        void *pxKey,
        void *pxValue)
{
  unsigned int v3; // eax

  v3 = ptHashTable->tPrivate.pfHashFunction(ptHashTable->tPrivate.nHashTableSize, pxKey);
  return ((void *(__cdecl *)(struct QHashTable_s *, unsigned int))ptHashTable->tPrivate.pfCreateElement)(
           ptHashTable,
           v3);
}

// source: b/1/hashtable.c:693  [anchor-hash]
void *__cdecl QHashTable_RemoveElement(struct QHashTable_s *ptHashTable, void *pxKey)
{
  unsigned int v2; // eax

  v2 = ptHashTable->tPrivate.pfHashFunction(ptHashTable->tPrivate.nHashTableSize, pxKey);
  return ((void * (__cdecl *)(struct QHashTable_s *, unsigned int, const void *))ptHashTable->tPrivate.pfDeleteElement)(ptHashTable, v2, (const void *)(pxKey));
}

// source: b/1/hashtable.c:716  [anchor-mhash]
struct QHashTable_s *__cdecl QHashTable_Map(
        struct QHashTable_s *ptHashTable,
        void (__cdecl *pfElementCallback)(struct QHashTable_s *, void *, void *, void *),
        void *pxContext)
{
  if ( ptHashTable->tPrivate.nEntries )
    return ((struct QHashTable_s *(__cdecl *)(struct QHashTable_s *, void (__cdecl *)(struct QHashTable_s *, void *, void *, void *), void *))ptHashTable->tPrivate.pfMap)(
             ptHashTable,
             pfElementCallback,
             pxContext);
  return ptHashTable;
}

// source: b/1/hashtable.c:736  [anchor-hash]
struct QHashTable_s *__cdecl QHashTable_Empty(struct QHashTable_s *ptHashTable)
{
  if ( ptHashTable->tPrivate.nEntries )
    return ((struct QHashTable_s *(__cdecl *)(struct QHashTable_s *, void (__cdecl *)(struct QHashTable_s *, void *, void *, void *), _DWORD))ptHashTable->tPrivate.pfMap)(
             ptHashTable,
             QHashTable_DeleteElementCallback,
             0);
  return ptHashTable;
}

int (*LDebug_Error(char *Format, ...))()
{
  int (*result)(); // eax
  va_list ArgList; // [esp+8h] [ebp+8h] BYREF ARGSLOT

  va_start(ArgList, Format);
#if defined(__ANDROID__) || defined(ANDROID)
  {
    char zBuf[1024];
    va_list args2;
    va_start(args2, Format);
    vsnprintf(zBuf, sizeof(zBuf), Format, args2);
    va_end(args2);
    __android_log_print(ANDROID_LOG_ERROR, "IGI2", "[LDebug ERROR] %s", zBuf);
  }
#endif
  if ( dword_73D218 )
  {
    sprintf(byte_84B7C80, "Fatal error:\n\n");
    vsprintf(&byte_84B7C80[strlen(byte_84B7C80)], Format, ArgList);
    dword_73D218(byte_84B7C80);
  }
  result = (int (*)())dword_73D210;
  if ( dword_73D210 )
    return (int (*)())(intptr_t)dword_73D210();
  return result;
}

int (__cdecl *LDebug_Warning(char *Format, ...))(_DWORD)
{
  int (__cdecl *result)(_DWORD); // eax
  va_list ArgList; // [esp+8h] [ebp+8h] BYREF ARGSLOT

  va_start(ArgList, Format);
#if defined(__ANDROID__) || defined(ANDROID)
  {
    char zBuf[1024];
    va_list args2;
    va_start(args2, Format);
    vsnprintf(zBuf, sizeof(zBuf), Format, args2);
    va_end(args2);
    __android_log_print(ANDROID_LOG_WARN, "IGI2", "[LDebug WARN] %s", zBuf);
  }
#endif
  result = (int (__cdecl *)(_DWORD))dword_73D220;
  if ( dword_73D220 )
  {
    sprintf(byte_84B7C80, "Warning:\n\n");
    vsprintf(&byte_84B7C80[strlen(byte_84B7C80)], Format, ArgList);
    return (int (__cdecl *)(_DWORD))(intptr_t)dword_73D220(byte_84B7C80);
  }
  return result;
}

void __cdecl LDebug_SetPrint(void (__cdecl *pfPrint)(char *))
{
  dword_73D218 = (int (*)())pfPrint;
}

void __cdecl LDebug_SetLog(void (__cdecl *pfLog)(char *))
{
  dword_73D208 = (int)pfLog;
}

void __cdecl LDebug_SetWarning(void (__cdecl *pfWarning)(char *))
{
  dword_73D220 = (int (*)(_DWORD))pfWarning;
}

void __cdecl LDebug_SetMessage(void (__cdecl *pfMessage)(char *))
{
  dword_73D204 = (int)pfMessage;
}

void __cdecl LDebug_SetAbort(void (__cdecl *pfAbort)())
{
  dword_73D210 = (int (*)())pfAbort;
}

int __cdecl LDebug_EnableLogging(int result)
{
  dword_73D21C = result;
  return result;
}

char *LDebug_GetTextBuffer()
{
  return byte_84B7C80;
}

int LDebug_GetAbort()
{
  /* stores the abort handler address; callers use it as a truthiness test only */
  return (int)(intptr_t)dword_73D210;
}

int LDebug_Open()
{
  dword_73D218 = 0;
  dword_73D210 = 0;
  dword_73D208 = 0;
  dword_73D220 = 0;
  dword_73D204 = 0;
  dword_73D21C = 0;
  return 0;
}

void nullsub_229()
{
  ;
}
