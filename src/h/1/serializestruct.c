/* h/1/serializestruct.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

// source: h/1/serializestruct.c:36  [anchor-mhash]
void __cdecl SerializeStruct_ParameterPrintHandler(void *pxData, void *pxContext)
{
  struct ParameterPrintContext_s *ptPrintContext = (struct ParameterPrintContext_s *)pxContext;
  struct ParameterList_s *ptStructList = (struct ParameterList_s *)ptPrintContext->ptParameterListItem->pxContext;
  struct ParameterPrintContext_s tChildPrintContext = *ptPrintContext;
  char *zBuffer = ptPrintContext->zBuffer;
  unsigned int nBufferSize = ptPrintContext->nBufferSize;

  if ( ptStructList && ptStructList->nParameters > 0 )
  {
    for ( int i = 0; i < ptStructList->nParameters; ++i )
    {
      struct ParameterListItem_s *item = &ptStructList->ptParameterListItem[i];
      tChildPrintContext.nBufferSize = nBufferSize;
      tChildPrintContext.zBuffer = zBuffer;
      tChildPrintContext.ptParameterListItem = item;
      ParameterList_atParameterType[item->eParameterType].apfQParameterEvent[ParameterList_eQParameterPrintEvent](
        (char *)pxData + item->nOffset,
        &tChildPrintContext);
      if ( i < ptStructList->nParameters - 1 )
      {
        strcat(zBuffer, ", ");
      }
      nBufferSize -= strlen(zBuffer);
      zBuffer += strlen(zBuffer);
    }
  }
}

// source: h/1/serializestruct.c:84  [anchor-mhash]
void __cdecl SerializeStruct_ParameterParseHandler(void *pxData, void *pxContext)
{
  struct ParameterParseContext_s *ptParseContext = (struct ParameterParseContext_s *)pxContext;
  struct ParameterList_s *ptStructList = (struct ParameterList_s *)ptParseContext->ptParameterListItem->pxContext;
  struct ParameterParseContext_s tChildParseContext = *ptParseContext;

  if ( ptStructList && ptStructList->nParameters > 0 )
  {
    for ( int i = 0; i < ptStructList->nParameters; ++i )
    {
      struct ParameterListItem_s *item = &ptStructList->ptParameterListItem[i];
      tChildParseContext.ptParameterListItem = item;
      ParameterList_atParameterType[item->eParameterType].apfQParameterEvent[ParameterList_eQParameterParseEvent](
        (char *)pxData + item->nOffset,
        &tChildParseContext);
    }
    ptParseContext->iArg = tChildParseContext.iArg;
  }
}

// source: h/1/serializestruct.c:121  [anchor-mhash]
struct ParameterList_s *__cdecl SerializeStruct_AddParameter(
        struct ParameterList_s *ptParameterList,
        unsigned int nOffset,
        char *zName,
        unsigned __int8 bParameterProperties,
        struct ParameterList_s *ptStructParameterList)
{
  return ParameterList_AddParameter(
           ptParameterList,
           nOffset,
           SerializeStruct_eParameterType,
           zName,
           bParameterProperties,
           ptStructParameterList);
}

// source: h/1/serializestruct.c:134  [anchor-strings]
void __cdecl SerializeStruct_Open()
{
  int v0; // esi

  v0 = ParameterList_NewParameterType("SerializeStruct", -1);
  SerializeStruct_eParameterType = v0;
  ParameterList_LinkParameterEventHandler(
    v0,
    ParameterList_eQParameterPrintEvent,
    SerializeStruct_ParameterPrintHandler);
  ParameterList_LinkParameterEventHandler(
    v0,
    ParameterList_eQParameterParseEvent,
    SerializeStruct_ParameterParseHandler);
}

// source: h/1/serializestruct.c:149  [size]
void __cdecl SerializeStruct_Close()
{
  ParameterList_atParameterType[SerializeStruct_eParameterType].isUsed = false;
}
