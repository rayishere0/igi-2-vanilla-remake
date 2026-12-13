/* b/4/pc/pc_batch.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

// source: b/4/pc/pc_batch.c:150  [size~]
struct Batch_VertexBuffer_t *__cdecl Batch_GetVertexBuffer(
        struct Batch_VBChain_t *ptListItem,
        void (__cdecl *pfCallback)(struct Batch_SetStatesContext_s *))
{
  struct QObjectVector_s *ptChain; // esi
  int nAllocated; // ebp
  int v4; // edx
  void **papxElement; // ebx
  struct Batch_VertexBuffer_t *result; // eax
  void (__cdecl *v7)(struct Batch_SetStatesContext_s *); // ecx
  unsigned int v8; // eax
  struct IDirect3DVertexBuffer8 **v9; // ebp
  unsigned int v10; // esi
  int nMaxVertices; // ecx
  int v12; // ecx
  unsigned int v13; // esi
  struct Batch_VertexBuffer_t *v14; // esi
  struct IDirect3DVertexBuffer8 *ptVertexBuffer; // eax
  struct IDirect3DVertexBuffer8Vtbl *lpVtbl; // ecx
  int v17; // [esp+50h] [ebp-8h]
  int v18; // [esp+54h] [ebp-4h]

  ptChain = ptListItem->ptChain;
  nAllocated = ptChain->nAllocated;
  v4 = 0;
  v17 = -1;
  v18 = 0;
  if ( nAllocated <= 0 )
    goto LABEL_9;
  papxElement = ptChain->papxElement;
  do
  {
    result = (struct Batch_VertexBuffer_t *)*papxElement;
    v7 = result->pfUnsetStates;
    if ( v7 == pfCallback )
      return result;
    if ( !v7 && result->ptVertexBuffer )
      v17 = v4;
    ++v4;
    ++papxElement;
  }
  while ( v4 < nAllocated );
  v18 = v4;
  if ( v17 == -1 )
  {
LABEL_9:
    if ( ptChain->nAllocated == ptChain->nSize )
      QObjectVector_Realloc(ptChain, ptChain->nReallocSize);
    v8 = ptChain->nAllocated;
    v9 = (struct IDirect3DVertexBuffer8 **)ptChain->papxElement[v8];
    ptChain->nAllocated = v8 + 1;
    v10 = ptListItem->ptDesc->nMaxVertices * ptListItem->ptDesc->nStride;
    if ( Direct3D_ptDevice->lpVtbl->ResourceManagerDiscardBytes(Direct3D_ptDevice, v10) )
    {
      while ( 1 )
      {
        ptListItem->ptDesc->nMaxVertices /= 2;
        nMaxVertices = ptListItem->ptDesc->nMaxVertices;
        v10 = nMaxVertices * ptListItem->ptDesc->nStride;
        if ( nMaxVertices < 256 )
          break;
        if ( !Direct3D_ptDevice->lpVtbl->ResourceManagerDiscardBytes(Direct3D_ptDevice, v10) )
          goto LABEL_14;
      }
      LDebug_Error("Dynamic Geometry: Out of agp memory");
LABEL_22:
      abort();
    }
LABEL_14:
    if ( Direct3D_ptDevice->lpVtbl->CreateVertexBuffer(
           Direct3D_ptDevice,
           v10,
           ptListItem->ptDesc->bUsage | (Direct3D_isHWTnL != 0 ? 0 : 0x10),
           ptListItem->ptDesc->bFVF,
           ptListItem->ptDesc->ePool,
           v9) )
    {
      while ( 1 )
      {
        ptListItem->ptDesc->nMaxVertices /= 2;
        v12 = ptListItem->ptDesc->nMaxVertices;
        if ( v12 < 256 )
          break;
        v13 = v12 * ptListItem->ptDesc->nStride;
        Direct3D_ptDevice->lpVtbl->ResourceManagerDiscardBytes(Direct3D_ptDevice, v13);
        if ( !Direct3D_ptDevice->lpVtbl->CreateVertexBuffer(
                Direct3D_ptDevice,
                v13,
                ptListItem->ptDesc->bUsage | (Direct3D_isHWTnL != 0 ? 0 : 0x10),
                ptListItem->ptDesc->bFVF,
                ptListItem->ptDesc->ePool,
                v9) )
          goto LABEL_17;
      }
      LDebug_Error("Dynamic Geometry: Can not create vertex buffer");
      goto LABEL_22;
    }
LABEL_17:
    ((struct Batch_VertexBuffer_t *)v9)->iPosition = 0;
    v17 = v18;
  }
  v14 = (struct Batch_VertexBuffer_t *)ptListItem->ptChain->papxElement[v17];
  ptVertexBuffer = v14->ptVertexBuffer;
  lpVtbl = v14->ptVertexBuffer->lpVtbl;
  if ( v14->pfSetStates )
    lpVtbl->Lock(ptVertexBuffer, 0, 0, &v14->pxLockedVertices, 0x2000u);
  else
    lpVtbl->Lock(ptVertexBuffer, 0, 0, &v14->pxLockedVertices, 4096u);
  v14->pfSetStates = nullptr;
  v14->nBatchedObjects = 0;
  v14->nBatchedVertices = 0;
  v14->pfUnsetStates = pfCallback;
  return v14;
}

// source: b/4/pc/pc_batch.c:253  [size~]
struct Batch_IndexBuffer_t *__cdecl Batch_GetIndexBuffer(
        struct Batch_IBChain_t *ptListItem,
        void (__cdecl *pfCallback)(struct Batch_SetStatesContext_s *))
{
  struct QObjectVector_s *ptChain; // esi
  int nAllocated; // edx
  int v4; // ebp
  int v5; // ebx
  void **papxElement; // edi
  struct Batch_IndexBuffer_t *result; // eax
  void (__cdecl *v8)(struct Batch_SetStatesContext_s *); // ecx
  unsigned int v9; // eax
  struct IDirect3DIndexBuffer8 **v10; // edi
  int v11; // ebp
  struct Batch_IndexBuffer_t *v12; // esi
  struct IDirect3DIndexBuffer8 *ptIndexBuffer; // eax
  struct IDirect3DIndexBuffer8Vtbl *lpVtbl; // ecx

  ptChain = ptListItem->ptChain;
  nAllocated = ptChain->nAllocated;
  v4 = -1;
  v5 = 0;
  if ( nAllocated <= 0 )
  {
LABEL_9:
    if ( ptChain->nAllocated == ptChain->nSize )
      QObjectVector_Realloc(ptListItem->ptChain, ptChain->nReallocSize);
    v9 = ptChain->nAllocated;
    v10 = (struct IDirect3DIndexBuffer8 **)ptChain->papxElement[v9];
    v11 = Direct3D_isHWTnL;
    ptChain->nAllocated = v9 + 1;
    if ( Direct3D_ptDevice->lpVtbl->CreateIndexBuffer(
           Direct3D_ptDevice,
           ptListItem->ptDesc->nMaxIndices * ptListItem->ptDesc->nStride,
           ptListItem->ptDesc->bUsage | (v11 != 0 ? 0 : 0x10),
           ptListItem->ptDesc->eFormat,
           ptListItem->ptDesc->ePool,
           v10) )
    {
      LDebug_Error("Dynamic Geometry: Can not create vertex buffer");
      abort();
    }
    ((struct Batch_IndexBuffer_t *)v10)->iPosition = 0;
    v4 = v5;
LABEL_14:
    v12 = (struct Batch_IndexBuffer_t *)ptListItem->ptChain->papxElement[v4];
    ptIndexBuffer = v12->ptIndexBuffer;
    lpVtbl = v12->ptIndexBuffer->lpVtbl;
    if ( v12->pfSetStates )
      lpVtbl->Lock(ptIndexBuffer, 0, 0, &v12->pxLockedIndices, 0x2000u);
    else
      lpVtbl->Lock(ptIndexBuffer, 0, 0, &v12->pxLockedIndices, 4096u);
    v12->pfSetStates = nullptr;
    v12->nBatchedIndices = 0;
    v12->pfUnsetStates = pfCallback;
    return v12;
  }
  else
  {
    papxElement = ptChain->papxElement;
    while ( 1 )
    {
      result = (struct Batch_IndexBuffer_t *)*papxElement;
      v8 = result->pfUnsetStates;
      if ( v8 == pfCallback )
        break;
      if ( !v8 && result->ptIndexBuffer )
        v4 = v5;
      ++v5;
      ++papxElement;
      if ( v5 >= nAllocated )
      {
        if ( v4 != -1 )
          goto LABEL_14;
        goto LABEL_9;
      }
    }
  }
  return result;
}

// source: b/4/pc/pc_batch.c:333  [size]
void __cdecl Batch_UnsetModeCallback()
{
  /* Typed rewrite of the _DWORD walk (v2[1] truncated ptChain, +36/+48
   * were the 32-bit nAllocated/papxElement, 4 * v4 the 32-bit element
   * stride, vtable+8 Release). Field mapping from the 32-bit layout:
   * VB [4]=iPosition [5]=nBatchedVertices [8]=pfUnsetStates;
   * IB [3]=iPosition [5]=nBatchedIndices [7]=pfUnsetStates. */
  for ( int iChain = 0; iChain < (signed int)Batch_ptVBList->nAllocated; ++iChain )
  {
    struct Batch_VBChain_t *ptChainHead = (struct Batch_VBChain_t *)Batch_ptVBList->papxElement[iChain];
    for ( int i = 0; ptChainHead && i < (signed int)ptChainHead->ptChain->nAllocated; ++i )
    {
      struct Batch_VertexBuffer_t *ptBuffer = (struct Batch_VertexBuffer_t *)ptChainHead->ptChain->papxElement[i];
      if ( ptBuffer->ptVertexBuffer )
      {
        ptBuffer->ptVertexBuffer->lpVtbl->Release(ptBuffer->ptVertexBuffer);
        ptBuffer->ptVertexBuffer = nullptr;
        ptBuffer->iPosition = 0;
        ptBuffer->nBatchedVertices = 0;
        ptBuffer->pfUnsetStates = nullptr;
      }
    }
  }
  for ( int iChain = 0; iChain < (signed int)Batch_ptIBList->nAllocated; ++iChain )
  {
    struct Batch_IBChain_t *ptChainHead = (struct Batch_IBChain_t *)Batch_ptIBList->papxElement[iChain];
    for ( int i = 0; ptChainHead && i < (signed int)ptChainHead->ptChain->nAllocated; ++i )
    {
      struct Batch_IndexBuffer_t *ptBuffer = (struct Batch_IndexBuffer_t *)ptChainHead->ptChain->papxElement[i];
      if ( ptBuffer->ptIndexBuffer )
      {
        ptBuffer->ptIndexBuffer->lpVtbl->Release(ptBuffer->ptIndexBuffer);
        ptBuffer->ptIndexBuffer = nullptr;
        ptBuffer->iPosition = 0;
        ptBuffer->nBatchedIndices = 0;
        ptBuffer->pfUnsetStates = nullptr;
      }
    }
  }
}

// source: b/4/pc/pc_batch.c:395  [size]
// attributes: thunk
void __cdecl Batch_DestroyCallback()
{
  Batch_UnsetModeCallback();
}

// source: b/4/pc/pc_batch.c:408  [size~]
void __cdecl Batch_SetModeCallback()
{
  /* Typed rewrite, same mapping as Batch_UnsetModeCallback; description
   * offsets were VB +8 bUsage +12 ePool +16 nMaxVertices +20 nStride
   * +24 bFVF, IB +0 eFormat +8 bUsage +12 ePool +16 nMaxIndices
   * +20 nStride. pfSetStates = 1 is retail's "lock with DISCARD next
   * time" sentinel (Batch_GetVertexBuffer tests and clears it), not a
   * callable. Empty chains -- the first SetMode -- now simply iterate
   * zero elements instead of dereferencing a truncated ptChain. */
  for ( int iChain = 0; iChain < (signed int)Batch_ptVBList->nAllocated; ++iChain )
  {
    struct Batch_VBChain_t *ptChainHead = (struct Batch_VBChain_t *)Batch_ptVBList->papxElement[iChain];
    for ( int i = 0; ptChainHead && i < (signed int)ptChainHead->ptChain->nAllocated; ++i )
    {
      struct Batch_VertexBuffer_t *ptBuffer = (struct Batch_VertexBuffer_t *)ptChainHead->ptChain->papxElement[i];
      if ( !ptBuffer->ptVertexBuffer )
      {
        if ( Direct3D_ptDevice->lpVtbl->CreateVertexBuffer(
               Direct3D_ptDevice,
               ptChainHead->ptDesc->nMaxVertices * ptChainHead->ptDesc->nStride,
               ptChainHead->ptDesc->bUsage | (Direct3D_isHWTnL != 0 ? 0 : 0x10),
               ptChainHead->ptDesc->bFVF,
               ptChainHead->ptDesc->ePool,
               &ptBuffer->ptVertexBuffer) )
        {
          LDebug_Error("Dynamic Geometry: Can not create vertex buffer in SetModeCallback");
          abort();
        }
        ptBuffer->iPosition = 0;
        ptBuffer->nBatchedVertices = 0;
        ptBuffer->pfUnsetStates = nullptr;
        ptBuffer->pfSetStates = (void (*)(struct Batch_SetStatesContext_s *))1;
      }
    }
  }
  for ( int iChain = 0; iChain < (signed int)Batch_ptIBList->nAllocated; ++iChain )
  {
    struct Batch_IBChain_t *ptChainHead = (struct Batch_IBChain_t *)Batch_ptIBList->papxElement[iChain];
    for ( int i = 0; ptChainHead && i < (signed int)ptChainHead->ptChain->nAllocated; ++i )
    {
      struct Batch_IndexBuffer_t *ptBuffer = (struct Batch_IndexBuffer_t *)ptChainHead->ptChain->papxElement[i];
      if ( !ptBuffer->ptIndexBuffer )
      {
        if ( Direct3D_ptDevice->lpVtbl->CreateIndexBuffer(
               Direct3D_ptDevice,
               ptChainHead->ptDesc->nMaxIndices * ptChainHead->ptDesc->nStride,
               ptChainHead->ptDesc->bUsage | (Direct3D_isHWTnL != 0 ? 0 : 0x10),
               ptChainHead->ptDesc->eFormat,
               ptChainHead->ptDesc->ePool,
               &ptBuffer->ptIndexBuffer) )
        {
          LDebug_Error("Dynamic Geometry: Can not create vertex buffer in SetModeCallback");
          abort();
        }
        ptBuffer->iPosition = 0;
        ptBuffer->nBatchedIndices = 0;
        ptBuffer->pfUnsetStates = nullptr;
        ptBuffer->pfSetStates = (void (*)(struct Batch_SetStatesContext_s *))1;
      }
    }
  }
}

// source: b/4/pc/pc_batch.c:483  [size]
// attributes: thunk
void __cdecl Batch_RestoreCallback()
{
  Batch_SetModeCallback();
}

signed int Batch_GetVertexBufferDescription()
{
  /* Start-frame callback: mark every existing buffer "discard on next
   * lock" (retail *(v5 + 28) = 1 / *(v12 + 24) = 1, the pfSetStates
   * sentinel). Typed for the same reason as the callbacks above -- this
   * one runs every frame, empty chains or not. */
  for ( int i = 0; i < (signed int)Batch_ptVBList->nAllocated; ++i )
  {
    struct Batch_VBChain_t *ptChainHead = (struct Batch_VBChain_t *)Batch_ptVBList->papxElement[i];
    if ( ptChainHead )
    {
      for ( int j = 0; j < (signed int)ptChainHead->ptChain->nAllocated; ++j )
      {
        struct Batch_VertexBuffer_t *ptBuffer = (struct Batch_VertexBuffer_t *)ptChainHead->ptChain->papxElement[j];
        if ( ptBuffer )
          ptBuffer->pfSetStates = (void (*)(struct Batch_SetStatesContext_s *))1;
      }
    }
  }
  for ( int k = 0; k < (signed int)Batch_ptIBList->nAllocated; ++k )
  {
    struct Batch_IBChain_t *ptChainHead = (struct Batch_IBChain_t *)Batch_ptIBList->papxElement[k];
    if ( ptChainHead )
    {
      for ( int m = 0; m < (signed int)ptChainHead->ptChain->nAllocated; ++m )
      {
        struct Batch_IndexBuffer_t *ptBuffer = (struct Batch_IndexBuffer_t *)ptChainHead->ptChain->papxElement[m];
        if ( ptBuffer )
          ptBuffer->pfSetStates = (void (*)(struct Batch_SetStatesContext_s *))1;
      }
    }
  }
  return Batch_ptIBList->nAllocated;
}

static struct Batch_VertexBuffer_t *s_apBatchHandles[512];
static unsigned int s_nBatchHandles = 0;

static unsigned int Batch_RegisterHandle(struct Batch_VertexBuffer_t *ptVB)
{
  if ( !ptVB )
    return 0;
  for ( unsigned int i = 0; i < s_nBatchHandles; ++i )
  {
    if ( s_apBatchHandles[i] == ptVB )
      return i + 1;
  }
  if ( s_nBatchHandles < 512 )
  {
    s_apBatchHandles[s_nBatchHandles] = ptVB;
    return ++s_nBatchHandles;
  }
  return 0;
}

struct Batch_VertexBuffer_t *Batch_ResolveHandle(unsigned int hHandle)
{
  if ( hHandle == 0 || hHandle > s_nBatchHandles )
    return nullptr;
  return s_apBatchHandles[hHandle - 1];
}

// source: b/4/pc/pc_batch.c:541  [size]
unsigned int *__cdecl Batch_Flush(unsigned int *pnHandler, void *pxContext)
{
  struct Batch_SetStatesContext_s tContext;
  struct _D3DMATRIX tIdentity;
  struct Batch_VertexBuffer_t *v2;
  struct Batch_IndexBuffer_t *ib;
  void (__cdecl *v3)(struct Batch_SetStatesContext_s *);
  void (__cdecl *v4)(struct Batch_SetStatesContext_s *);

  if ( !pnHandler || !*pnHandler )
    return pnHandler;
  v2 = Batch_ResolveHandle(*pnHandler);
  *pnHandler = 0;
  if ( !v2 )
    return pnHandler;
  ib = v2->ptIndexBuffer;
  v2->ptVertexBuffer->lpVtbl->Unlock(v2->ptVertexBuffer);
  ib->ptIndexBuffer->lpVtbl->Unlock(ib->ptIndexBuffer);
  if ( v2->nBatchedVertices && ib->nBatchedIndices )
  {
    tContext.nNumVertices = v2->nBatchedVertices;
    tContext.nNumFaces = ib->nBatchedIndices / 3;
    tContext.nNumObjects = v2->nBatchedObjects;
    tContext.pxUserContext = pxContext;
    v3 = v2->pfUnsetStates;
    if ( v3 )
      v3(&tContext);
    Direct3D_tState.nHandle = v2->ptChainHead->ptDesc->bFVF;
    Direct3D_ptDevice->lpVtbl->SetVertexShader(Direct3D_ptDevice, Direct3D_tState.nHandle);
    Direct3D_tState.aptStreamData[0] = v2->ptVertexBuffer;
    Direct3D_tState.anStride[0] = v2->ptChainHead->ptDesc->nStride;
    Direct3D_ptDevice->lpVtbl->SetStreamSource(
      Direct3D_ptDevice,
      0,
      Direct3D_tState.aptStreamData[0],
      Direct3D_tState.anStride[0]);
    Direct3D_tState.ptIndexData = ib->ptIndexBuffer;
    Direct3D_tState.nBaseVertexIndex = 0;
    Direct3D_ptDevice->lpVtbl->SetIndices(Direct3D_ptDevice, Direct3D_tState.ptIndexData, 0);
    memset(&tIdentity, 0, sizeof(tIdentity));
    tIdentity._11 = 1.0;
    tIdentity._22 = 1.0;
    tIdentity._33 = 1.0;
    tIdentity._44 = 1.0;
    Direct3D_ptDevice->lpVtbl->SetTransform(Direct3D_ptDevice, (enum _D3DTRANSFORMSTATETYPE)256, &tIdentity);
    Direct3D_ptDevice->lpVtbl->DrawIndexedPrimitive(
      Direct3D_ptDevice,
      D3DPT_TRIANGLELIST,
      v2->iPosition,
      v2->nBatchedVertices,
      ib->iPosition,
      ib->nBatchedIndices / 3);
    v4 = (void (__cdecl *)(struct Batch_SetStatesContext_s *))v2[1].ptVertexBuffer;
    if ( v4 )
      v4(&tContext);
    v2->iPosition += v2->nBatchedVertices;
    ib->iPosition += ib->nBatchedIndices;
    ib->pfUnsetStates = nullptr;
    v2->pfUnsetStates = nullptr;
    ib[1].ptIndexBuffer = nullptr;
    ib->nBatchedIndices = 0;
    v2[1].ptVertexBuffer = nullptr;
    v2->nBatchedVertices = 0;
    v2->nBatchedObjects = 0;
  }
  else
  {
    ib->pfUnsetStates = nullptr;
    v2->pfUnsetStates = nullptr;
    ib[1].ptIndexBuffer = nullptr;
    v2[1].ptVertexBuffer = nullptr;
  }
  return (unsigned int *)ib;
}

// source: b/4/pc/pc_batch.c:634  [size~]
int __cdecl Batch_GetLockedVertex(
        enum Batch_DynamicVertexBuffer_e iVertexFormat,
        enum Batch_DynamicIndexBuffer_e iIndexFormat,
        int nVerticesToAdd,
        int nFacesToAdd,
        int nObjectsToAdd,
        void *pxSourceIndex,
        int iStartVertex,
        void (__cdecl *pfCallback)(struct Batch_SetStatesContext_s *),
        void (__cdecl *pfUnsetCallback)(struct Batch_SetStatesContext_s *),
        void *pxContext,
        unsigned __int8 **ppxLockedVertex,
        int *pnOffset,
        unsigned int *pnHandler)
{
  struct Batch_VBChain_t *v14; // edi
  struct Batch_IBChain_t *v15; // ebp
  struct Batch_VertexBuffer_t *VertexBuffer; // esi
  struct Batch_IndexBuffer_t *v19; // ebp
  int v21; // ecx
  int v45; // [esp+28h] [ebp-8h]

  v45 = 3 * nFacesToAdd;
  v14 = (struct Batch_VBChain_t *)Batch_ptVBList->papxElement[iVertexFormat];
  v15 = (struct Batch_IBChain_t *)Batch_ptIBList->papxElement[iIndexFormat];
  VertexBuffer = Batch_GetVertexBuffer(v14, pfCallback);
  v19 = Batch_GetIndexBuffer(v15, pfCallback);
  VertexBuffer->ptIndexBuffer = v19;
  if ( VertexBuffer->iPosition + nVerticesToAdd + VertexBuffer->nBatchedVertices > v14->ptDesc->nMaxVertices
    || v45 + v19->iPosition + v19->nBatchedIndices > v15->ptDesc->nMaxIndices )
  {
    unsigned int flushHandle = Batch_RegisterHandle(VertexBuffer);
    Batch_Flush(&flushHandle, pxContext);
    VertexBuffer->iPosition = 0;
    v19->iPosition = 0;
    VertexBuffer->pfUnsetStates = pfCallback;
    v19->pfUnsetStates = pfCallback;
    VertexBuffer[1].ptVertexBuffer = (struct IDirect3DVertexBuffer8 *)pfUnsetCallback;
    v19[1].ptIndexBuffer = (struct IDirect3DIndexBuffer8 *)pfUnsetCallback;
    VertexBuffer->ptVertexBuffer->lpVtbl->Lock(
      VertexBuffer->ptVertexBuffer,
      0,
      0,
      &VertexBuffer->pxLockedVertices,
      0x2000u);
    v19->ptIndexBuffer->lpVtbl->Lock(v19->ptIndexBuffer, 0, 0, &v19->pxLockedIndices, 0x2000u);
  }
  v21 = v45;
  VertexBuffer->ptChainHead = v14;
  VertexBuffer->ptIndexBuffer = v19;
  v19->ptChainHead = v15;
  if ( pxSourceIndex )
  {
    int baseVertex = VertexBuffer->iPosition + VertexBuffer->nBatchedVertices - iStartVertex;
    int idxStart = v19->iPosition + v19->nBatchedIndices;
    if ( v15->ptDesc->eFormat == D3DFMT_INDEX32 )
    {
      int32_t *src = (int32_t *)pxSourceIndex;
      int32_t *dst = (int32_t *)v19->pxLockedIndices + idxStart;
      for ( int i = 0; i < v21; ++i )
        dst[i] = baseVertex + src[i];
    }
    else if ( v15->ptDesc->eFormat == D3DFMT_INDEX16 )
    {
      uint16_t *src = (uint16_t *)pxSourceIndex;
      uint16_t *dst = (uint16_t *)v19->pxLockedIndices + idxStart;
      for ( int i = 0; i < v21; ++i )
        dst[i] = (uint16_t)(baseVertex + src[i]);
    }
  }
  v19->nOffset = v19->nBatchedIndices + v19->iPosition;
  v19->nBatchedIndices += v21;
  *ppxLockedVertex = VertexBuffer->pxLockedVertices;
  *pnOffset = VertexBuffer->iPosition + VertexBuffer->nBatchedVertices;
  *pnHandler = Batch_RegisterHandle(VertexBuffer);
  VertexBuffer->nBatchedObjects += nObjectsToAdd;
  VertexBuffer->nBatchedVertices += nVerticesToAdd;
  v19[1].ptIndexBuffer = (struct IDirect3DIndexBuffer8 *)pfUnsetCallback;
  VertexBuffer[1].ptVertexBuffer = (struct IDirect3DVertexBuffer8 *)pfUnsetCallback;
  return (int)(intptr_t)pfUnsetCallback;
}

// source: b/4/pc/pc_batch.c:782  [size]
void __cdecl Batch_Open()
{
  /* The chains were hand-built QObjectVector_s images at 32-bit offsets
   * (nAlignment 4, nBlockSize/nElementSize 44 for VB and 40 for IB,
   * nReallocSize 1, everything else 0) written through description-typed
   * pointers, so on LP64 no typed field landed where readers look.
   * 44/40 also prove the retail elements were 40/36 bytes: the generated
   * structs are 36/32, missing the trailing unset callback that
   * Batch_GetLockedVertex stores at VertexBuffer[1] / IndexBuffer[1] and
   * Batch_Flush reads as field 9 / 8. Keep one pointer of room for it;
   * QObjectVector_New adds its own index trailer beyond that. */
  Batch_ptVBList = QObjectVector_New(sizeof(void *) * 3, sizeof(void *), 5, 1, false);
  Batch_ptIBList = QObjectVector_New(sizeof(void *) * 3, sizeof(void *), 1, 1, false);

  for ( int i = 0; i < 5; i++ )
  {
    struct Batch_VBChain_t *ptChainHead = (struct Batch_VBChain_t *)QObjectVector_NewElement(Batch_ptVBList);
    ptChainHead->ptDesc = &Batch_atPredefinedVBFormats[i];
    ptChainHead->ptChain = QObjectVector_New(
        sizeof(struct Batch_VertexBuffer_t) + sizeof(void *), sizeof(void *), 0, 1, false);
  }

  struct Batch_IBChain_t *ptIBChainHead = (struct Batch_IBChain_t *)QObjectVector_NewElement(Batch_ptIBList);
  ptIBChainHead->ptDesc = &Batch_atPredefinedIBFormats[0];
  ptIBChainHead->ptChain = QObjectVector_New(
      sizeof(struct Batch_IndexBuffer_t) + sizeof(void *), sizeof(void *), 0, 1, false);

  Direct3D_RegisterSetModeCallback(Batch_SetModeCallback);
  Direct3D_RegisterUnsetModeCallback(Batch_UnsetModeCallback);
  Direct3D_RegisterRestoreCallback(Batch_RestoreCallback);
  Direct3D_RegisterDestroyCallback(Batch_DestroyCallback);
  Display_RegisterStartFrameCallback((void (__cdecl *)())Batch_GetVertexBufferDescription);
}

// source: b/4/pc/pc_batch.c:820  [size]
void __cdecl Batch_Close()
{
  signed int i; // esi
  signed int j; // esi
  struct DisplayCallbackChain_s *v2; // eax
  struct DisplayCallbackChain_s *v3; // ecx
  struct DisplayCallbackChain_s *v4; // eax
  struct DisplayCallbackChain_s *v5; // ecx
  struct DisplayCallbackChain_s *v6; // eax
  struct DisplayCallbackChain_s *v7; // ecx
  struct DisplayCallbackChain_s *v8; // eax
  struct DisplayCallbackChain_s *v9; // ecx
  struct DisplayCallbackChain_s *v10; // eax
  struct DisplayCallbackChain_s *v11; // ecx

  for ( i = Batch_ptVBList->nAllocated - 1; i >= 0; --i )
    QObjectVector_Delete(*((struct QObjectVector_s **)Batch_ptVBList->papxElement[i] + 1));
  QObjectVector_Delete(Batch_ptVBList);
  for ( j = Batch_ptIBList->nAllocated - 1; j >= 0; --j )
    QObjectVector_Delete(*((struct QObjectVector_s **)Batch_ptIBList->papxElement[j] + 1));
  QObjectVector_Delete(Batch_ptIBList);
  v2 = Display_ptStartFrameCallback;
  v3 = nullptr;
  if ( Display_ptStartFrameCallback )
  {
    while ( (signed int (*)())v2->pfCallback != Batch_GetVertexBufferDescription )
    {
      v3 = v2;
      v2 = v2->ptNext;
      if ( !v2 )
        goto LABEL_12;
    }
    if ( v3 )
      v3->ptNext = v2->ptNext;
    else
      Display_ptStartFrameCallback = v2->ptNext;
  }
LABEL_12:
  v4 = Direct3D_ptSetModeCallback;
  v5 = nullptr;
  if ( Direct3D_ptSetModeCallback )
  {
    while ( v4->pfCallback != Batch_SetModeCallback )
    {
      v5 = v4;
      v4 = v4->ptNext;
      if ( !v4 )
        goto LABEL_19;
    }
    if ( v5 )
      v5->ptNext = v4->ptNext;
    else
      Direct3D_ptSetModeCallback = v4->ptNext;
  }
LABEL_19:
  v6 = Direct3D_ptUnsetModeCallback;
  v7 = nullptr;
  if ( Direct3D_ptUnsetModeCallback )
  {
    while ( v6->pfCallback != Batch_UnsetModeCallback )
    {
      v7 = v6;
      v6 = v6->ptNext;
      if ( !v6 )
        goto LABEL_26;
    }
    if ( v7 )
      v7->ptNext = v6->ptNext;
    else
      Direct3D_ptUnsetModeCallback = v6->ptNext;
  }
LABEL_26:
  v8 = Direct3D_ptRestoreCallback;
  v9 = nullptr;
  if ( Direct3D_ptRestoreCallback )
  {
    while ( v8->pfCallback != Batch_RestoreCallback )
    {
      v9 = v8;
      v8 = v8->ptNext;
      if ( !v8 )
        goto LABEL_33;
    }
    if ( v9 )
      v9->ptNext = v8->ptNext;
    else
      Direct3D_ptRestoreCallback = v8->ptNext;
  }
LABEL_33:
  v10 = Direct3D_ptDestroyCallback;
  v11 = nullptr;
  if ( Direct3D_ptDestroyCallback )
  {
    while ( v10->pfCallback != Batch_DestroyCallback )
    {
      v11 = v10;
      v10 = v10->ptNext;
      if ( !v10 )
        return;
    }
    if ( v11 )
      v11->ptNext = v10->ptNext;
    else
      Direct3D_ptDestroyCallback = v10->ptNext;
  }
}
