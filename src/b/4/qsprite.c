/* b/4/qsprite.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"
#ifdef __ANDROID__
#include "android_d3d8.h"
#define IGI2_V12_SPRITE_DONE(path, sprite) Igi2_RendererLogV12SpriteDone((path), (sprite)->nQAnimframes, (sprite)->nTextures, (sprite)->ptQTilemap != nullptr)
#else
#define IGI2_V12_SPRITE_DONE(path, sprite) ((void)0)
#endif

#ifdef __ANDROID__
/* Read-only V13 chunk inventory. Unlike retail ILF_FindChunk this walk is
 * bounded by both the loaded file and the container size, requires a whole
 * 16-byte chunk header, only follows forward next offsets, and caps the
 * chunk count, so the diagnostic cannot crash or loop on malformed data. */
static void Igi2_V13LogChunks(const char *zFilename, const _DWORD *pxContainer,
                              unsigned int nFileSize, const void *pxFirstChunk)
{
  unsigned int nLimit = pxContainer[1] < nFileSize ? pxContainer[1] : nFileSize;
  unsigned int nOffset;
  int nChunks = 0;

  Igi2_RendererLogV13Container(zFilename, nFileSize, pxContainer[1],
                               pxContainer[2], pxContainer[3]);
  if ( !pxFirstChunk )
  {
    Igi2_RendererLogV13ChunkWalkStop(zFilename, 0, "no-first-chunk");
    return;
  }
  if ( (const char *)pxFirstChunk < (const char *)pxContainer )
  {
    Igi2_RendererLogV13ChunkWalkStop(zFilename, 0, "first-before-container");
    return;
  }
  nOffset = (unsigned int)((const char *)pxFirstChunk - (const char *)pxContainer);
  while ( nChunks < 64 )
  {
    _DWORD atChunk[4];
    if ( nOffset > nLimit || nLimit - nOffset < 16 )
    {
      Igi2_RendererLogV13ChunkWalkStop(zFilename, nChunks, "header-out-of-bounds");
      return;
    }
    memcpy(atChunk, (const char *)pxContainer + nOffset, sizeof(atChunk));
    Igi2_RendererLogV13Chunk(zFilename, nChunks, atChunk[0], nOffset,
                             atChunk[1], atChunk[2], atChunk[3]);
    ++nChunks;
    if ( !atChunk[3] )
    {
      Igi2_RendererLogV13ChunkWalkStop(zFilename, nChunks, "end");
      return;
    }
    if ( atChunk[3] > nLimit - nOffset )
    {
      Igi2_RendererLogV13ChunkWalkStop(zFilename, nChunks, "invalid-next");
      return;
    }
    nOffset += atChunk[3];
  }
  Igi2_RendererLogV13ChunkWalkStop(zFilename, nChunks, "chunk-limit");
}
#endif

// source: b/4/qsprite.c:69  [size]
unsigned int __cdecl QSprite_AllocTexture(
        struct QSprite_s *ptQSprite,
        int iTexture,
        void *pxData,
        int nPitch,
        int nWidth,
        int nHeight,
        unsigned int nType,
        int nTextureScaleFactor,
        unsigned int bQGraphicFlags)
{
  Texture_AllocAndDownload(
    &ptQSprite->atTexInfo[iTexture],
    ptQSprite->ptPalInfo,
    nPitch,
    nWidth,
    nHeight,
    nType,
    nTextureScaleFactor,
    bQGraphicFlags | 1,
    pxData);
  return 0; /* ignored by all callers */
}

// source: b/4/qsprite.c:106  [anchor-mhash]
int __cdecl QSprite_InitFrame(
        struct QSprite_s *ptQSprite,
        int iAnimFrame,
        int iTexture,
        int nWidth,
        int nHeight,
        int nX,
        int nY,
        int nSpace,
        unsigned int bQGraphicFlags,
        float vU0,
        float vV0,
        float vU1,
        float vV1)
{
  int result; // eax

  result = iAnimFrame;
  ptQSprite->atQAnimframe[result].nX = nX;
  ptQSprite->atQAnimframe[result].nY = nY;
  ptQSprite->atQAnimframe[result].nWidth = nWidth;
  ptQSprite->atQAnimframe[result].nHeight = nHeight;
  ptQSprite->atQAnimframe[result].nSpace = nSpace;
  ptQSprite->atQAnimframe[result].bFlags = bQGraphicFlags;
  ptQSprite->atQAnimframe[result].ptTexInfo = &ptQSprite->atTexInfo[iTexture];
  ptQSprite->atQAnimframe[result].vU0 = vU0;
  ptQSprite->atQAnimframe[result].vV0 = vV0;
  ptQSprite->atQAnimframe[result].vU1 = vU1;
  ptQSprite->atQAnimframe[result].vV1 = vV1;
  return result * (int)sizeof(struct QAnimframe_s);
}

// source: b/4/qsprite.c:145  [size]
int __cdecl QSprite_Alloc(
        struct QSprite_s *ptQSprite,
        int nType,
        int nXOffset,
        int nYOffset,
        int nMaxWidth,
        int nMaxHeight,
        int nDefaultSpace,
        unsigned int bQGraphicFlags,
        struct PalInfo *ptPalInfo,
        int nFrames,
        int nTextures)
{
  int v11; // ebx
  unsigned int v12; // ebp
  struct QAnimframe_s *v13; // eax
  int result; // eax

  v11 = nFrames;
  ptQSprite->nQAnimframes = nFrames;
  v12 = sizeof(struct QAnimframe_s) * (nFrames + 1); /* retail 36; LP64 40 */
  ptQSprite->ptPalInfo = ptPalInfo;
  ptQSprite->ptQTilemap = nullptr;
  ptQSprite->nType = nType;
  v13 = (struct QAnimframe_s *)Mem_AllocFn(v12 + sizeof(struct TexInfo_s) * nTextures, 4); /* retail TexInfo 44; LP64 64 */
  ptQSprite->atQAnimframe = v13;
  ptQSprite->nTextures = nTextures;
  ptQSprite->atTexInfo = (struct TexInfo_s *)((char *)v13 + v12);
  memset(v13, 0, v12);
  ptQSprite->atQAnimframe[v11].bFlags = bQGraphicFlags;
  ptQSprite->atQAnimframe[v11].nX = nXOffset;
  ptQSprite->atQAnimframe[v11].nY = nYOffset;
  /* Was a store through (int)atQAnimframe at the retail 36-byte stride:
   * an unconditional truncated-pointer fault on every sprite load. */
  ptQSprite->atQAnimframe[v11].nWidth = nMaxWidth;
  result = 0;
  ptQSprite->atQAnimframe[v11].nHeight = nMaxHeight;
  ptQSprite->atQAnimframe[v11].nSpace = nDefaultSpace;
  return result;
}

// source: b/4/qsprite.c:183  [anchor-callee]
void __cdecl QSprite_DeAlloc(struct QSprite_s *ptQSprite)
{
  struct PalInfo *ptPalInfo; // eax
  int v2; // esi
  struct QTilemap_s *ptQTilemap; // eax
  int nTextures; // eax
  int v5; // esi
  int v6; // ebp
  struct TexInfo_s *v7; // edi
  struct QAnimframe_s *atQAnimframe; // eax
  int v9; // esi

  ptPalInfo = ptQSprite->ptPalInfo;
  if ( ptQSprite->ptPalInfo )
  {
    if ( ptPalInfo->eRenderMode != -1 )
      RenderMode_atRenderMode[ptPalInfo->eRenderMode].apfRenderModeMethod[Palette_eDeAllocPaletteMethod](ptQSprite->ptPalInfo);
    if ( ptQSprite->ptPalInfo )
    {
      Mem_DeAllocFn(ptQSprite->ptPalInfo);
    }
    ptQSprite->ptPalInfo = nullptr;
  }
  ptQTilemap = ptQSprite->ptQTilemap;
  if ( ptQTilemap )
    QTilemap_Delete(ptQTilemap);
  nTextures = ptQSprite->nTextures;
  if ( nTextures )
  {
    v5 = 0;
    if ( nTextures > 0 )
    {
      v6 = 0;
      do
      {
        v7 = &ptQSprite->atTexInfo[v6];
        if ( AppContext_tAppContext.isMainMenu == false )
          RenderMode_atRenderMode[v7->eRenderMode].apfRenderModeMethod[Texture_eDeAllocTextureMethod](v7);
        memset(v7, 0, sizeof(struct TexInfo_s));
        ++v5;
        ++v6;
      }
      while ( v5 < ptQSprite->nTextures );
    }
  }
  atQAnimframe = ptQSprite->atQAnimframe;
  if ( atQAnimframe )
  {
    Mem_DeAllocFn(atQAnimframe);
  }
  ptQSprite->atQAnimframe = nullptr;
}

// source: b/4/qsprite.c:227  [anchor-callee]
struct QSprite_s *__cdecl QSprite_Load(struct QSprite_s *ptQSprite, char *zFilename)
{
  /* LP64: the retail packed frame put 8-byte chunk pointers at +20 and
   * nSize at +24, so storing ANMF overwrote nSize with the pointer's high
   * half and TRAN was discarded; the LOOP offsets/types and the Resource
   * out-pointer shared the same 4 bytes. Separate typed locals. */
  struct
  {
    int NumberOfILFTextureChunks;
    struct QSprite_s *nType;
    void *pxTranChunk;
    void *pxTranData;
    void *pxTrn2Chunk;
    void *pxTrn2Data;
    unsigned int nTrn2Entries;
    void *pxAnmfChunk;
    char *pxAnmfData;
    unsigned int nTypec;
    unsigned int nTyped;
    unsigned int nSize;
    struct Resource_s *ptResource;
  } igi2_frame;
  struct PalInfo *v2; // edi
  _DWORD *v3; // eax
  _DWORD *v4; // ebx
  void *FirstChunk; // eax
  void *v6; // esi
  void *Chunk; // edi
  void *v8; // eax
  _DWORD *ChunkData; // esi
  void *v10; // eax
  int nTextures; // eax
  int i; // eax
  int v13; // edi
  char *v14; /* ANMF record cursor; 40-byte on-disk records */
  struct PalInfo *v16; // eax
  int v17; // esi
  struct PalInfo *v18; // eax
  int v19; // esi
  int v20; // edi
  int *v21; // esi
  struct PalInfo *v22; // eax
  int v23; // esi
  int v24; // edi
  unsigned int *v25; // esi
  int v26; // eax
  void *v27; // ebx
  struct QTilemap_s *v28; // eax
  int v29; // eax

  if ( !strstr(zFilename, ".tga")
    && !strstr(zFilename, ".jpg")
    && !strstr(zFilename, ".png")
    && !strstr(zFilename, ".bmp") )
  {
    v2 = nullptr;
    igi2_frame.nType = nullptr;
    v3 = Resource_Load(zFilename, &igi2_frame.nSize);
    v4 = v3;
    if ( !v3 )
      return igi2_frame.nType;
#ifdef __ANDROID__
    Igi2_RendererLogV12Sprite(zFilename, igi2_frame.nSize >= 4 ? *v3 : 0,
                              igi2_frame.nSize >= 8 ? v3[1] : 0,
                              igi2_frame.nSize >= 20 ? v3[4] : 0);
#endif
    if ( *v3 == 1179012169 && v3[4] == 1414418246 )
    {
      FirstChunk = ILF_GetFirstChunk(v3);
      v6 = FirstChunk;
      Chunk = nullptr;
      ChunkData = nullptr;
      v8 = nullptr;
      v10 = nullptr;
      igi2_frame.pxTranChunk = nullptr;
      igi2_frame.pxTranData = nullptr;
      igi2_frame.pxTrn2Chunk = nullptr;
      igi2_frame.pxTrn2Data = nullptr;
      igi2_frame.nTrn2Entries = 0;
      igi2_frame.pxAnmfChunk = nullptr;
      igi2_frame.pxAnmfData = nullptr;
      igi2_frame.NumberOfILFTextureChunks = -1;
#ifdef __ANDROID__
      Igi2_V13LogChunks(zFilename, v3, igi2_frame.nSize, FirstChunk);
#endif
      if ( FirstChunk )
      {
        /* The 2003 loader requires TRAN. The GOG/2018 fonts carry TRN2
         * instead: one little-endian u16 character code per glyph, entry k
         * naming glyph k + 1 (glyph 0 is the blank). This is the exact
         * fallback proven in Ray's managed port PR #8; TRAN still wins and
         * its 256-word, low-byte path below is unchanged. */
        unsigned int nGlyphs = 0;
        unsigned int nMapped = 0;
        int isTrn2 = 0;
        int isMapValid = 0;
        Chunk = ILF_FindChunk(FirstChunk, 0x48544E46u); /* FNTH */
        igi2_frame.pxTranChunk = ILF_FindChunk(v6, 0x4E415254u); /* TRAN */
        igi2_frame.pxTrn2Chunk = ILF_FindChunk(v6, 0x324E5254u); /* TRN2 */
        v8 = ILF_FindChunk(v6, 0x464D4E41u); /* ANMF */
        igi2_frame.pxAnmfChunk = v8;
        ChunkData = ILF_GetChunkData(Chunk, v4);
        if ( Chunk && ((_DWORD *)Chunk)[1] < 24 )
          ChunkData = nullptr; /* FNTH is six dwords */
        igi2_frame.pxTranData = ILF_GetChunkData(igi2_frame.pxTranChunk, v4);
        igi2_frame.pxTrn2Data = ILF_GetChunkData(igi2_frame.pxTrn2Chunk, v4);
        v10 = ILF_GetChunkData(igi2_frame.pxAnmfChunk, v4);
        igi2_frame.pxAnmfData = (char *)v10;
        if ( ChunkData )
          nGlyphs = ChunkData[1];
        if ( igi2_frame.pxTrn2Data )
        {
          unsigned int nLimit = v3[1] < igi2_frame.nSize ? v3[1] : igi2_frame.nSize;
          if ( (char *)igi2_frame.pxTrn2Data >= (char *)v3 )
          {
            unsigned int nDataOffset =
              (unsigned int)((char *)igi2_frame.pxTrn2Data - (char *)v3);
            if ( nDataOffset <= nLimit )
            {
              unsigned int nAvailable = ((_DWORD *)igi2_frame.pxTrn2Chunk)[1];
              if ( nAvailable > nLimit - nDataOffset )
                nAvailable = nLimit - nDataOffset;
              igi2_frame.nTrn2Entries = nAvailable / 2;
            }
          }
        }
        if ( igi2_frame.pxTranChunk )
          isMapValid = igi2_frame.pxTranData != nullptr;
        else if ( igi2_frame.pxTrn2Data && igi2_frame.nTrn2Entries >= nGlyphs )
        {
          isTrn2 = 1;
          isMapValid = 1;
        }
        if ( ChunkData && isMapValid && v10 )
          igi2_frame.NumberOfILFTextureChunks = Texture_GetNumberOfILFTextureChunks(v4);
#ifdef __ANDROID__
        Igi2_RendererLogV13Font(
          zFilename, Chunk != nullptr, ChunkData != nullptr,
          igi2_frame.pxTranChunk != nullptr, igi2_frame.pxTranData != nullptr,
          igi2_frame.pxTrn2Chunk != nullptr, igi2_frame.pxTrn2Data != nullptr,
          v8 != nullptr, v10 != nullptr,
          igi2_frame.NumberOfILFTextureChunks);
#endif
        if ( ChunkData && isMapValid && v10 )
        {
          QSprite_Alloc(
            ptQSprite,
            0,
            0,
            0,
            ChunkData[4],
            ChunkData[5],
            ChunkData[3],
            *ChunkData != 0 ? 0 : 0x10000,
            nullptr,
            ChunkData[1],
            igi2_frame.NumberOfILFTextureChunks);
          nTextures = ptQSprite->nTextures;
          if ( nTextures > 0 )
          {
            Texture_AllocILFTextureChunks(v4, ptQSprite->atTexInfo, nTextures, nullptr);
            ptQSprite->ptQTilemap = QTilemap_New(256, 1, ptQSprite);
            if ( isTrn2 )
            {
              const unsigned char *pxCodes = (const unsigned char *)igi2_frame.pxTrn2Data;
              memset(ptQSprite->ptQTilemap->anID, 0, 256);
              nMapped = nGlyphs < 255 ? nGlyphs : 255;
              for ( i = 0; i < (int)nMapped; ++i )
              {
                unsigned int nCode = pxCodes[2 * i] | (pxCodes[2 * i + 1] << 8);
                if ( nCode < 256 )
                  ptQSprite->ptQTilemap->anID[nCode] = (unsigned char)(i + 1);
              }
            }
            else
            {
              nMapped = 256;
              for ( i = 0; i < 256; ++i )
                ptQSprite->ptQTilemap->anID[i] = ((unsigned char *)igi2_frame.pxTranData)[2 * i];
            }
#ifdef __ANDROID__
            Igi2_RendererLogV13Map(
              zFilename, isTrn2 ? "TRN2" : "TRAN", nGlyphs,
              isTrn2 ? igi2_frame.nTrn2Entries : 256, nMapped);
#endif
            v13 = 0;
            if ( ptQSprite->nQAnimframes )
            {
              v14 = igi2_frame.pxAnmfData + 12;
              do
              {
                QSprite_InitFrame(
                  ptQSprite,
                  v13++,
                  *(__int16 *)(v14 + 8),
                  *(__int16 *)(v14 + 10),
                  *(__int16 *)(v14 + 12),
                  *(__int16 *)(v14 + 22),
                  *(__int16 *)(v14 + 24),
                  *(__int16 *)(v14 + 14),
                  *(_DWORD *)(v14 - 12),
                  *(float *)(v14 - 8),
                  *(float *)(v14 - 4),
                  *(float *)v14,
                  *(float *)(v14 + 4));
                v14 += 40;
              }
              while ( v13 < ptQSprite->nQAnimframes );
            }
            IGI2_V12_SPRITE_DONE(zFilename, ptQSprite);
            return ptQSprite;
          }
        }
      }
#ifdef __ANDROID__
      if ( !FirstChunk )
        Igi2_RendererLogV13Font(zFilename, 0, 0, 0, 0, 0, 0, 0, 0, -1);
#endif
      LDebug_Error("ILF file corrupt: %s", zFilename);
LABEL_10:
      abort();
    }
    if ( *(_BYTE *)v3 == 76 && *((_BYTE *)v3 + 1) == 79 )
    {
      if ( *((_BYTE *)v3 + 2) == 79 && *((_BYTE *)v3 + 3) == 80 && v3[1] == 1 )
      {
        igi2_frame.nSize = v3[3];
        if ( igi2_frame.nSize )
        {
          v16 = (struct PalInfo *)Mem_AllocFn(sizeof(struct PalInfo), 4);
          v17 = *(_DWORD *)((char *)v4 + igi2_frame.nSize + 12);
          v2 = v16;
          igi2_frame.nTypec = v17;
          Palette_Alloc(v16, (char *)v4 + igi2_frame.nSize + 16, v17);
        }
        else
        {
          igi2_frame.nTypec = 2;
          v17 = 2;
        }
        QSprite_Alloc(
          ptQSprite,
          v17,
          0,
          0,
          *((unsigned __int16 *)v4 + 12),
          *((unsigned __int16 *)v4 + 13),
          0,
          0x10000u,
          v2,
          1,
          1);
        QSprite_AllocTexture(
          ptQSprite,
          0,
          v4 + 7,
          *((unsigned __int16 *)v4 + 11),
          *((unsigned __int16 *)v4 + 12),
          *((unsigned __int16 *)v4 + 13),
          igi2_frame.nTypec,
          0,
          0);
        QSprite_InitFrame(
          ptQSprite,
          0,
          0,
          *((unsigned __int16 *)v4 + 12),
          *((unsigned __int16 *)v4 + 13),
          0,
          0,
          0,
          0,
          0.0,
          0.0,
          1.0,
          1.0);
LABEL_56:
        IGI2_V12_SPRITE_DONE(zFilename, ptQSprite);
        igi2_frame.nType = ptQSprite;
        Resource_Unload(zFilename);
        return igi2_frame.nType;
      }
      if ( *((_BYTE *)v3 + 2) == 79 && *((_BYTE *)v3 + 3) == 80 && v3[1] == 7 )
      {
        igi2_frame.nSize = v3[6];
        if ( igi2_frame.nSize )
        {
          v18 = (struct PalInfo *)Mem_AllocFn(sizeof(struct PalInfo), 4);
          v19 = *(_DWORD *)((char *)v4 + igi2_frame.nSize + 12);
          v2 = v18;
          igi2_frame.nTyped = v19;
          Palette_Alloc(v18, (char *)v4 + igi2_frame.nSize + 16, v19);
        }
        else
        {
          igi2_frame.nTyped = v3[12];
          v19 = igi2_frame.nTyped;
        }
        QSprite_Alloc(ptQSprite, v19, 0, 0, v4[10], v4[11], 0, v4[8] != 1 ? 0 : 0x10000, v2, v4[8], v4[8]);
        v20 = 0;
        if ( (int)v4[8] > 0 )
        {
          v21 = v4 + 17;
          do
          {
            QSprite_AllocTexture(
              ptQSprite,
              v20,
              (char *)v4 + *(v21 - 4),
              *(v21 - 3),
              *(v21 - 2),
              *(v21 - 1),
              igi2_frame.nTyped,
              *((__int16 *)v4 + 9),
              0);
            QSprite_InitFrame(ptQSprite, v20, v20, *(v21 - 2), *(v21 - 1), v21[4], v21[5], *v21, 0, 0.0, 0.0, 1.0, 1.0);
            ++v20;
            v21 += 10;
          }
          while ( v20 < (int)(v4[8]) );
        }
LABEL_54:
        v26 = v4[7];
        if ( v26 )
          ptQSprite->ptQTilemap = QTilemap_FromROMTilemap((struct ROMTilemap *)((char *)v4 + v26), ptQSprite);
        goto LABEL_56;
      }
      if ( *((_BYTE *)v3 + 2) == 79 && *((_BYTE *)v3 + 3) == 80 && v3[1] == 9 )
      {
        igi2_frame.nSize = v3[6];
        if ( igi2_frame.nSize )
        {
          v22 = (struct PalInfo *)Mem_AllocFn(sizeof(struct PalInfo), 4);
          v23 = *(_DWORD *)((char *)v4 + igi2_frame.nSize + 12);
          v2 = v22;
          Palette_Alloc(v22, (char *)v4 + igi2_frame.nSize + 16, v23);
        }
        else
        {
          v23 = v3[12];
        }
        QSprite_Alloc(ptQSprite, v23, 0, 0, v4[10], v4[11], 0, v4[8] != 1 ? 0 : 0x10000, v2, v4[8], v4[8]);
        v24 = 0;
        if ( (int)v4[8] > 0 )
        {
          v25 = v4 + 20;
          do
          {
            QSprite_AllocTexture(
              ptQSprite,
              v24,
              (char *)v4 + *(v25 - 7),
              *((unsigned __int16 *)v25 - 10),
              *((unsigned __int16 *)v25 - 9),
              *((unsigned __int16 *)v25 - 8),
              *(v25 - 6),
              *((__int16 *)v4 + 9),
              *v25);
            QSprite_InitFrame(
              ptQSprite,
              v24,
              v24,
              *((unsigned __int16 *)v25 - 9),
              *((unsigned __int16 *)v25 - 8),
              *((__int16 *)v25 - 3),
              *((__int16 *)v25 - 2),
              *((__int16 *)v25 - 7),
              *v25,
              0.0,
              0.0,
              1.0,
              1.0);
            ++v24;
            v25 += 8;
          }
          while ( v24 < (int)(v4[8]) );
        }
        goto LABEL_54;
      }
      if ( *((_BYTE *)v3 + 2) == 79 && *((_BYTE *)v3 + 3) == 80 && v3[1] == 5
        || *((_BYTE *)v3 + 2) == 79 && *((_BYTE *)v3 + 3) == 80 && v3[1] == 10 )
      {
        LDebug_Error("The font '%s' must be packed. Ask Stein.", zFilename);
        goto LABEL_10;
      }
    }
    LDebug_Error("Invalid sprite file: %s", zFilename);
    goto LABEL_10;
  }
  v27 = Resource_Load(zFilename, &igi2_frame.nSize);
  if ( !v27 )
    return nullptr;
  QSprite_Alloc(ptQSprite, -1, 0, 0, 0, 0, 0, 0, nullptr, 1, 1);
  Texture_AllocAndDownloadFromFile(ptQSprite->atTexInfo, ptQSprite->ptPalInfo, zFilename, v27, igi2_frame.nSize, 1u);
  ptQSprite->atQAnimframe->nWidth = ptQSprite->atTexInfo->nWidth;
  ptQSprite->atQAnimframe->nHeight = ptQSprite->atTexInfo->nHeight;
  ptQSprite->atQAnimframe->nSpace = ptQSprite->atQAnimframe->nWidth;
  ptQSprite->atQAnimframe->vU0 = 0.0;
  ptQSprite->atQAnimframe->vV0 = 0.0;
  ptQSprite->atQAnimframe->vU1 = 1.0;
  ptQSprite->atQAnimframe->vV1 = 1.0;
  ptQSprite->atQAnimframe->ptTexInfo = ptQSprite->atTexInfo;
  ptQSprite->atQAnimframe[1].nWidth = ptQSprite->atQAnimframe->nWidth;
  ptQSprite->atQAnimframe[1].nHeight = ptQSprite->atQAnimframe->nHeight;
  ptQSprite->atQAnimframe[1].nSpace = ptQSprite->atQAnimframe->nSpace;
  ptQSprite->nType = ptQSprite->atTexInfo->nType;
  v28 = QTilemap_New(1, 1, ptQSprite);
  ptQSprite->ptQTilemap = v28;
  v28->anID[0] = 1;
  QTilemap_UpdateGraphicWidth(ptQSprite->ptQTilemap, 0);
  if ( Resource_IsLoadedInternal(zFilename, &igi2_frame.ptResource) )
  {
    v29 = igi2_frame.ptResource->nType;
    if ( v29 != 3 && v29 != 1 )
      Resource_Remove(igi2_frame.ptResource);
  }
  IGI2_V12_SPRITE_DONE(zFilename, ptQSprite);
  return ptQSprite;
}

// source: b/4/qsprite.c:843  [size]
int __cdecl QSprite_GetWidth(struct QSprite_s *ptQSprite)
{
  return ptQSprite->atQAnimframe[ptQSprite->nQAnimframes].nWidth;
}

// source: b/4/qsprite.c:859  [size]
int __cdecl QSprite_GetHeight(struct QSprite_s *ptQSprite)
{
  return ptQSprite->atQAnimframe[ptQSprite->nQAnimframes].nHeight;
}

// source: b/4/qsprite.c:875  [size]
int __cdecl QSprite_GetSpace(struct QSprite_s *ptQSprite)
{
  return ptQSprite->atQAnimframe[ptQSprite->nQAnimframes].nSpace;
}

// source: b/4/qsprite.c:891  [size]
int __cdecl QSprite_isOneSize(struct QSprite_s *ptQSprite)
{
  return BYTE2(ptQSprite->atQAnimframe[ptQSprite->nQAnimframes].bFlags) & 1;
}

// source: b/4/qsprite.c:908  [anchor-mhash]
struct QSprite_s *__cdecl QSprite_SetOneSize(struct QSprite_s *ptQSprite, int isOneSize)
{
  /* Retail did a 4-byte read/write at &bFlags; through a QSprite pointer
   * that became an 8-byte access zeroing nX/nY. No callers in tree. */
  if ( isOneSize == 0 )
    ptQSprite->atQAnimframe[ptQSprite->nQAnimframes].bFlags &= ~0x10000u;
  else
    ptQSprite->atQAnimframe[ptQSprite->nQAnimframes].bFlags |= 0x10000u;
  return ptQSprite;
}
