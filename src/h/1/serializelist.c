/* h/1/serializelist.c -- decompiled from the retail exe; cleaned up for 64-bit portability. */
#include "igi2.h"

// source: h/1/serializelist.c:47  [size]
void *__cdecl SerializeList_AllocListItem(struct SerializeListType_s *ptSerializeListType)
{
  return Mem_AllocFn(ptSerializeListType->nListItemSize, 4);
}

// source: h/1/serializelist.c:60  [anchor-mhash]
void __cdecl SerializeList_DeAllocListItem(struct SerializeListType_s *ptSerializeListType, void *pxItem)
{
  if ( pxItem )
    Mem_DeAllocFn(pxItem);
}

// source: h/1/serializelist.c:73  [anchor-caller]
void __cdecl SerializeList_ParameterPrintHandler(void *pxData, void *pxContext)
{
  struct ParameterPrintContext_s *ptPrintContext = (struct ParameterPrintContext_s *)pxContext;
  struct SerializeListType_s *ptListType = (struct SerializeListType_s *)ptPrintContext->ptParameterListItem->pxContext;
  struct ParameterList_s *v2 = ptListType->ptParameterList;
  char zParameterBuffer[1024];
  struct SerializeContext_s tSerializeContext;

  tSerializeContext.nParameterBufferSize = 1024;
  tSerializeContext.ptFile = nullptr;
  tSerializeContext.pzParameterBuffer = zParameterBuffer;
  int v3 = List_Length((struct Node_s **)pxData);
  sprintf(zParameterBuffer, "%d", v3);
  struct Node_s *v4 = *(struct Node_s **)pxData;
  for ( struct Node_s *i = (struct Node_s *)**(struct Node_s ***)pxData; i; i = i->ptNext )
  {
    Serialize_WriteParameterList(v4, &tSerializeContext, v2);
    strcat(ptPrintContext->zBuffer, zParameterBuffer);
    zParameterBuffer[0] = 0;
    v4 = i;
  }
}

// source: h/1/serializelist.c:126  [anchor-mhash]
void __cdecl SerializeList_ParameterParseHandler(void *pxData, void *pxContext)
{
  struct ParameterParseContext_s *ptParseContext = (struct ParameterParseContext_s *)pxContext;
  struct SerializeListType_s *ptListType = (struct SerializeListType_s *)ptParseContext->ptParameterListItem->pxContext;
  struct ParameterList_s *ptParameterList = ptListType->ptParameterList;

  struct Node_s **pptData = (struct Node_s **)pxData;
  struct Node_s *ptNode = *pptData;
  while ( ptNode )
  {
    struct Node_s *ptNext = ptNode->ptNext;
    Node_Remove((struct Node_s **)ptNode);
    if ( ptListType->pfSerializeListDeAllocItem )
      ptListType->pfSerializeListDeAllocItem(ptListType, ptNode);
    ptNode = ptNext;
  }

  int iArg = ptParseContext->iArg++;
  struct ArgList_s *ptArgList = ptParseContext->ptArgumentList;
  int nCount;
  if ( ptArgList->isQVM )
  {
    void *val = nullptr;
    QVM_EvalArg(&val, 4, ptArgList, iArg, 1);
    nCount = (int)(intptr_t)val;
  }
  else
  {
    nCount = Expression_EvalInt(ptArgList->aptExpression[iArg]);
  }

  if ( nCount > 0 )
  {
    for ( int i = 0; i < nCount; ++i )
    {
      struct Node_s *ptItem = (struct Node_s *)ptListType->pfSerializeListAllocItem(ptListType);
      ptItem->ptNext = nullptr;
      ptItem->ptPrev = nullptr;
      List_AddTail((void *)ptItem, (intptr_t)pxData);

      struct DeSerializeContext_s tDeSerializeContext;
      tDeSerializeContext.ptArgList = ptParseContext->ptArgumentList;
      tDeSerializeContext.tReturn.iArgOffset = ptParseContext->iArg;
      Serialize_ParseParameterList(ptItem, &tDeSerializeContext, ptParameterList);
      ptParseContext->iArg = tDeSerializeContext.tReturn.iArgOffset;

      if ( ptListType->pfSerializeListUpdateItem )
        ptListType->pfSerializeListUpdateItem(ptListType, ptItem);
    }
  }
}

// source: h/1/serializelist.c:213  [anchor-strings]
struct SerializeListType_s *__cdecl SerializeList_NewListType(
        char *zName,
        struct ParameterList_s *ptParameterList,
        unsigned int nListItemSize,
        void *(__cdecl *pfSerializeListAllocItem)(struct SerializeListType_s *),
        void (__cdecl *pfSerializeListDeAllocItem)(struct SerializeListType_s *, void *),
        void (__cdecl *pfSerializeListUpdateItem)(struct SerializeListType_s *, void *))
{
  int v8 = 0;
  int v9 = 0;
  while ( SerializeList_atSerializeListType[v9].isAllocated )
  {
    ++v9;
    ++v8;
    if ( v9 >= 32 )
    {
      LDebug_Error("Failed to create new SerializeList type.");
      abort();
    }
  }
  int v10 = v8;
  struct SerializeListType_s *result = &SerializeList_atSerializeListType[v10];
  result->nListItemSize = nListItemSize;
  result->isAllocated = true;
  result->ptParameterList = ptParameterList;
  if ( !pfSerializeListAllocItem )
    pfSerializeListAllocItem = SerializeList_AllocListItem;
  result->pfSerializeListAllocItem = pfSerializeListAllocItem;
  if ( !pfSerializeListDeAllocItem )
    pfSerializeListDeAllocItem = SerializeList_DeAllocListItem;
  result->pfSerializeListDeAllocItem = pfSerializeListDeAllocItem;
  result->pfSerializeListUpdateItem = pfSerializeListUpdateItem;
  strncpy(result->zName, zName, sizeof(result->zName) - 1);
  result->zName[sizeof(result->zName) - 1] = '\0';
  return result;
}

// source: h/1/serializelist.c:248  [size]
struct SerializeListType_s *__cdecl SerializeList_DeleteListType(
        struct SerializeListType_s *ptSerializeListType)
{
  ptSerializeListType->isAllocated = false;
  return ptSerializeListType;
}

// source: h/1/serializelist.c:263  [size]
int __cdecl SerializeList_GetParameterType()
{
  return SerializeList_eParameterType;
}

// source: h/1/serializelist.c:276  [anchor-strings]
void __cdecl SerializeList_Open()
{
  int v0; // esi

  v0 = ParameterList_NewParameterType("SerializeList", -1);
  SerializeList_eParameterType = v0;
  ParameterList_LinkParameterEventHandler(v0, ParameterList_eQParameterPrintEvent, SerializeList_ParameterPrintHandler);
  ParameterList_LinkParameterEventHandler(v0, ParameterList_eQParameterParseEvent, SerializeList_ParameterParseHandler);
}

// source: h/1/serializelist.c:291  [size]
void __cdecl SerializeList_Close()
{
  ParameterList_atParameterType[SerializeList_eParameterType].isUsed = false;
}
