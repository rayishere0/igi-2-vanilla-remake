/* b/1/mempool.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

// source: b/1/mempool.c:98  [anchor-callee]
void *__cdecl MemPool_ReAlloc(struct MemPool_s *ptMemPool, unsigned int nBlocks)
{
  struct MemPoolSegment_s *v2; // edi
  int v3; // eax
  unsigned int v4; // ecx
  struct MemPoolFreeItem_s *v5; // eax

  v2 = (struct MemPoolSegment_s *)Mem_AllocFn(sizeof(struct MemPoolSegment_s), 4);
  v3 = (int)(nBlocks * ptMemPool->nBlockSize);
  v2->nByteSize = (unsigned int)v3;
  v2->pxData = Mem_AllocFn(v3, ptMemPool->nAlignment);
  v2->ptNext = ptMemPool->tMemPoolSegmentList.ptHead;
  ptMemPool->nBlocks += nBlocks;
  v4 = 0;
  for ( ptMemPool->tMemPoolSegmentList.ptHead = v2; v4 < nBlocks; ptMemPool->tMemPoolFreeList.ptHead = v5 )
  {
    v5 = (struct MemPoolFreeItem_s *)((char *)v2->pxData + v4 * ptMemPool->nBlockSize);
    ++v4;
    v5->ptNext = ptMemPool->tMemPoolFreeList.ptHead;
  }
  return ptMemPool->tMemPoolFreeList.ptHead;
}

// source: b/1/mempool.c:143  [anchor-mhash]
unsigned int __cdecl MemPool_Init(
        struct MemPool_s *ptMemPool,
        unsigned int nBlockSize,
        unsigned int nBlocks,
        unsigned int nReAllocBlocks,
        unsigned int nAlignment)
{
  unsigned int v5; // edx
  unsigned int result; // eax

  if ( nAlignment < (unsigned int)sizeof(void *) )
    nAlignment = (unsigned int)sizeof(void *);
  if ( nBlockSize < (unsigned int)sizeof(void *) )
    nBlockSize = (unsigned int)sizeof(void *);
  ptMemPool->nAlignment = nAlignment;
  v5 = ~(nAlignment - 1) & (nBlockSize + nAlignment - 1);
  result = nReAllocBlocks;
  ptMemPool->nBlocks = 0;
  ptMemPool->nAllocatedBlocks = 0;
  ptMemPool->nBlockSize = v5;
  ptMemPool->nReAllocBlocks = nReAllocBlocks;
  ptMemPool->tMemPoolFreeList.ptHead = nullptr;
  ptMemPool->tMemPoolSegmentList.ptHead = nullptr;
  if ( nBlocks )
    return (unsigned int)(uintptr_t)MemPool_ReAlloc(ptMemPool, nBlocks);
  return result;
}

// source: b/1/mempool.c:174  [anchor-callee]
void __cdecl MemPool_DeInit(struct MemPool_s *ptMemPool)
{
  struct MemPoolSegment_s *ptHead; // esi
  void *pxData; // eax
  struct MemPoolSegment_s *ptNext; // ebp

  ptHead = ptMemPool->tMemPoolSegmentList.ptHead;
  while ( ptHead )
  {
    pxData = ptHead->pxData;
    ptNext = ptHead->ptNext;
    if ( pxData )
      Mem_DeAllocFn(pxData);
    ptHead->pxData = nullptr;
    Mem_DeAllocFn(ptHead);
    ptHead = ptNext;
  }
  ptMemPool->tMemPoolSegmentList.ptHead = nullptr;
}

// source: b/1/mempool.c:202  [anchor-hash]
struct MemPool_s *__cdecl MemPool_FreeAllAndDeInit(struct MemPool_s *ptMemPool)
{
  struct MemPool_s *result; // eax

  result = ptMemPool;
  ptMemPool->nAllocatedBlocks = 0;
  MemPool_DeInit(ptMemPool);
  return result;
}

// source: b/1/mempool.c:220  [anchor-hash]
void *__cdecl MemPool_Alloc(struct MemPool_s *ptMemPool)
{
  void *result; // eax

  if ( ptMemPool->nAllocatedBlocks == ptMemPool->nBlocks )
    MemPool_ReAlloc(ptMemPool, ptMemPool->nReAllocBlocks);
  ++ptMemPool->nAllocatedBlocks;
  result = ptMemPool->tMemPoolFreeList.ptHead;
  ptMemPool->tMemPoolFreeList.ptHead = *(struct MemPoolFreeItem_s **)result;
  return result;
}

// source: b/1/mempool.c:246  [size]
struct MemPool_s *__cdecl MemPool_Free(struct MemPool_s *ptMemPool, void *pxBlock)
{
  --ptMemPool->nAllocatedBlocks;
  *(void **)pxBlock = ptMemPool->tMemPoolFreeList.ptHead;
  ptMemPool->tMemPoolFreeList.ptHead = (struct MemPoolFreeItem_s *)pxBlock;
  return ptMemPool;
}

// source: b/1/mempool.c:274  [size]
unsigned int __cdecl MemPool_GetFreeBlocks(struct MemPool_s *ptMemPool)
{
  return ptMemPool->nBlocks - ptMemPool->nAllocatedBlocks;
}

// source: b/1/mempool.c:289  [size]
void __cdecl MemPool_Open()
{
  ;
}

// source: b/1/mempool.c:301  [size]
void __cdecl MemPool_Close()
{
  ;
}

void *__cdecl List_AddTail(void *result, intptr_t a2)
{
  if (!result || !a2) return result;
  void **node = (void **)result;
  void **list = (void **)a2;
  if (!list[2]) {
    list[2] = (void *)list;
  }
  void **tail = (void **)list[2];
  node[1] = tail;
  node[0] = (void *)((char *)list + sizeof(void *));
  tail[0] = node;
  list[2] = node;
  return result;
}

void *__cdecl List_AddHead(void *result, intptr_t a2)
{
  if (!result || !a2) return result;
  void **node = (void **)result;
  void **list = (void **)a2;
  if (!list[0]) {
    list[0] = (void *)((char *)list + sizeof(void *));
  }
  node[0] = list[0];
  node[1] = list;
  ((void **)list[0])[1] = node;
  list[0] = node;
  return result;
}

void *__cdecl List_RemHead(int a1, void *a2)
{
  (void)a1;
  if (!a2) return nullptr;
  void **list = (void **)a2;
  void **result = (void **)list[0];
  if (!result || result == (void **)((char *)list + sizeof(void *)))
    return nullptr;
  void **v3 = (void **)result[0];
  list[0] = v3;
  if (v3) v3[1] = list;
  result[1] = nullptr;
  result[0] = nullptr;
  return result;
}

void **__cdecl Node_Remove(void *result_)
{
  if (!result_) return nullptr;
  void **result = (void **)result_;
  void **prev = (void **)result[1];
  void **next = (void **)result[0];
  if (prev) prev[0] = next;
  if (next) next[1] = prev;
  result[1] = nullptr;
  result[0] = nullptr;
  return (void **)result;
}

void *__cdecl Node_InsertBefore(void *result, intptr_t a2)
{
  if (!result || !a2) return result;
  void **node = (void **)result;
  void **target = (void **)a2;
  void **prev = (void **)target[1];
  if (prev) prev[0] = node;
  node[1] = prev;
  target[1] = node;
  node[0] = target;
  return result;
}

void *__cdecl Node_InsertAfter(void *result, intptr_t a2)
{
  if (!result || !a2) return result;
  void **node = (void **)result;
  void **target = (void **)a2;
  void **next = (void **)target[0];
  if (next) next[1] = node;
  node[0] = next;
  target[0] = node;
  node[1] = target;
  return result;
}

int __cdecl List_Length(void *this_)
{
  void **this = (void **)this_;
  void **v1;
  void *sentinel = (void *)((char *)this + sizeof(void *));
  int result;

  v1 = (void **)this[0];
  for ( result = 0; v1 && (void *)v1 != sentinel; ++result )
    v1 = (void **)v1[0];
  return result;
}
