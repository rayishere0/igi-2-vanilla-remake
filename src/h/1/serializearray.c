/* h/1/serializearray.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"

// source: h/1/serializearray.c:37  [anchor-strings]
void __cdecl SerializeArray_ParameterPrintHandler(void *pxData, void *pxContext)
{
  struct ParameterPrintContext_s *ptPrintContext = (struct ParameterPrintContext_s *)pxContext;
  char *v3 = ptPrintContext->zBuffer;
  uintptr_t nTotalBytes = (uintptr_t)ptPrintContext->ptParameterListItem->pxContext;
  int v4 = (int)(nTotalBytes >> 2);
  int v5 = (int)(nTotalBytes - 4 * v4);
  char *v6 = &v3[sprintf(v3, "%d, %d", v4, v5)];
  if ( v4 > 0 )
  {
    do
    {
      int v7 = *((unsigned __int8 *)pxData + 1);
      int v8 = *(unsigned __int8 *)pxData << 8;
      char *v9 = (char *)pxData + 1;
      int v10 = (unsigned __int8)v9[1];
      int v11 = v7 | v8;
      int v12 = (unsigned __int8)(++v9)[1];
      pxData = v9 + 2;
      v6 += sprintf(v6, ", 0x%08x", v12 | ((v10 | (v11 << 8)) << 8));
      --v4;
    }
    while ( v4 );
  }
  if ( v5 > 0 )
  {
    int v13 = v5;
    do
    {
      v6 += sprintf(v6, ", 0x%02X", *(unsigned __int8 *)pxData);
      pxData = (char *)pxData + 1;
      --v13;
    }
    while ( v13 );
  }
}

// source: h/1/serializearray.c:89  [anchor-mhash]
void __cdecl SerializeArray_ParameterParseHandler(void *pxData, void *pxContext)
{
  struct ParameterParseContext_s *ptParseContext = (struct ParameterParseContext_s *)pxContext;
  int v3 = ptParseContext->iArg++;
  struct ArgList_s *v4 = ptParseContext->ptArgumentList;
  int v5;
  if ( v4->isQVM )
  {
    void *val = nullptr;
    QVM_EvalArg(&val, 4, v4, v3, 1);
    v5 = (int)(intptr_t)val;
  }
  else
  {
    v5 = Expression_EvalInt(v4->aptExpression[v3]);
  }
  int v6 = ptParseContext->iArg++;
  int nBytes;
  if ( v4->isQVM )
  {
    void *val = nullptr;
    QVM_EvalArg(&val, 4, v4, v6, 1);
    nBytes = (int)(intptr_t)val;
  }
  else
  {
    nBytes = Expression_EvalInt(v4->aptExpression[v6]);
  }
  if ( v5 > 0 )
  {
    do
    {
      int v10 = ptParseContext->iArg++;
      unsigned int v12;
      if ( v4->isQVM )
      {
        void *val = nullptr;
        QVM_EvalArg(&val, 4, v4, v10, 1);
        v12 = (unsigned int)(uintptr_t)val;
      }
      else
      {
        v12 = Expression_EvalInt(v4->aptExpression[v10]);
      }
      for ( int i = 3; i >= 0; --i )
      {
        *((_BYTE *)pxData + i) = v12;
        v12 >>= 8;
      }
      pxData = (char *)pxData + 4;
      --v5;
    }
    while ( v5 );
  }
  if ( nBytes > 0 )
  {
    int v14 = nBytes;
    do
    {
      int v15 = ptParseContext->iArg++;
      char v17;
      if ( v4->isQVM )
      {
        void *val = nullptr;
        QVM_EvalArg(&val, 4, v4, v15, 1);
        v17 = (char)(intptr_t)val;
      }
      else
      {
        v17 = Expression_EvalInt(v4->aptExpression[v15]);
      }
      *(_BYTE *)pxData = v17;
      pxData = (char *)pxData + 1;
      --v14;
    }
    while ( v14 );
  }
}

// source: h/1/serializearray.c:143  [anchor-mhash]
unsigned int __cdecl SerializeArray_AddParameter(
        struct ParameterList_s *ptParameterList,
        unsigned int nOffset,
        char *zName,
        unsigned __int8 bParameterProperties,
        unsigned int nElementSize,
        unsigned int nElements)
{
  return (unsigned int)ParameterList_AddParameter(
                         ptParameterList,
                         nOffset,
                         SerializeArray_eParameterType,
                         zName,
                         bParameterProperties,
                         (void *)(nElements * nElementSize));
}

// source: h/1/serializearray.c:156  [anchor-strings]
void __cdecl SerializeArray_Open()
{
  int v0; // esi

  v0 = ParameterList_NewParameterType("SerializeArray", -1);
  SerializeArray_eParameterType = v0;
  ParameterList_LinkParameterEventHandler(v0, ParameterList_eQParameterPrintEvent, SerializeArray_ParameterPrintHandler);
  ParameterList_LinkParameterEventHandler(v0, ParameterList_eQParameterParseEvent, SerializeArray_ParameterParseHandler);
}

// source: h/1/serializearray.c:171  [size]
void __cdecl SerializeArray_Close()
{
  ParameterList_atParameterType[SerializeArray_eParameterType].isUsed = false;
}
