/* include/android_globals.h -- Dedicated BSS definitions for LP64 pointer-containing
 * globals to prevent retail 32-bit address layout collisions on Android ARM64.
 */
#pragma once

#if defined(__ANDROID__) || defined(ANDROID)

#undef DebugConsole_atActiveConsoleStack
#undef DebugConsole_nAllocID
#undef DebugConsole_nStackPointer
#undef DebugConsole_ptActiveDebugConsole
#undef DebugConsole_tConsoleList
#undef DebugConsole_tDefaultConsoleID

#undef DebugConsoleCommand_tConsoleCommandListList
#undef DebugConsoleCommand_tGlobalCommandList

#undef RenderMode_atRenderMode
#undef RenderMode_atRenderModeMethod
#undef RenderMode_tActiveRenderMode

#undef RenderContext_tDrawList
#undef RenderContext_ptTestRenderContext
#undef RenderContext_tActiveRenderContext

#undef EditVariable_ptParameterList
#undef EditVariable_ptSerializeParameterList

#undef MenuTextSelection_ptParameterList
#undef MenuText_ptParameterList

#undef Cabinet_ptSerializeParameterList
#undef Cabinet_ptParameterList

#undef dword_73D204
#undef dword_73D208
#undef dword_73D210
#undef dword_73D218
#undef dword_73D21C
#undef dword_73D220

#undef Batch_ptIBList
#undef Batch_ptVBList

#undef Symbol_nMaxReferencesUsed
#undef Symbol_nReferencesUsed
#undef Symbol_ptSymbolHashTable
#undef Symbol_ptSymbolVector
#undef Symbol_tAllocatedReferenceList
#undef Symbol_tFreeReferenceList
#undef Symbol_tScriptSymbolReferenceBlockList

#undef Script_pfErrorCallback
#undef Script_pfMessageCallback
#undef Script_pfWarningCallback
#undef Script_pxErrorContext
#undef Script_pxMessageContext
#undef Script_pxWarningContext

#undef MTP_tMTPList
#undef MTP_nLODVirModel
#undef MTP_nLODVirModelInOpen
#undef MTP_zFileName
#undef MTP_zRootDir
#undef MTP_atLODVirModel

#undef GenericPickup_ptParameterList
#undef GenericPickup_ptSerializeParameterList

#undef Direct3D_atDynamicVertexBuffer
#undef Direct3D_tDynamicIndexBuffer
#undef Direct3D_ptTextureStateBlock
#undef Direct3D_ptBlendStateBlock
#undef Direct3D_ptGenericStateBlock
#undef Direct3D_ptClippingStateBlock
#undef Direct3D_ptRestoreCallback
#undef Direct3D_ptDestroyCallback
#undef Direct3D_ptSetModeCallback
#undef Direct3D_ptUnsetModeCallback
#undef Direct3D_ptDevice
#undef Direct3D_ptObject
/* LP64-larger than their retail slots (SEAM-DECOMP 4.3): Direct3D_tState
 * (176 B vs 108 B at 0x73D280, memset stomped Direct3D_isInitialized and
 * RenderMode_aeRenderModeStack), Direct3D_atCallback[32] (512 B vs 256 B at
 * 0x84B8160, entry 16 landed on the old parameters) and
 * Direct3D_tActiveParameters (56 B vs 52 B, hDeviceWindow pointer). */
#undef Direct3D_tState
#undef Direct3D_atCallback
#undef Direct3D_tActiveParameters

#undef ParameterList_atParameterType
#undef ParameterList_atParameterEvent
#undef ParameterList_ptNameNodeList
#undef ParameterList_tParameterScalarContextList

#undef Level_atQTaskNoteHashTable
#undef Level_tQTaskRangeList

#undef Graph_tGraphStreamCallbackList
#undef Graph_tGraphStreamCallbackFreeList
#undef Graph_atGraphStreamCallbackItems
#undef Graph_tGraphList
#undef Graph_atGraphNodeDataSize
#undef Graph_tLinkPool
#undef Graph_tNode
#undef Graph_nLinkID1
#undef Graph_nLinkID2
#undef Graph_nLinkType
#undef AIGraphAStarSearch_atTakenAStarSearchNodeBuffer
#undef AIGraphAStarSearch_aptClosedTable
#undef AIGraphAStarSearch_aptOpenTable
#undef AIGraphAStarSearch_nTakenAStarSearchNodeIndex

#undef AISquad_tSquadTypeCategoryEnumList
#undef AmmoType_tEnumList
#undef CarDoor_tAxisEnumList
#undef ColumnViewColumn_tDataTypeEnumList
#undef EditCamera_tFilterEnumList
#undef Grenade_tGrenadeTypeEnumList
#undef HeliDoor_tAxisEnumList
#undef MagicObjConfig_tTaskTypeEnumList
#undef OverlayHolder_tOverlayTypeEnumList
#undef Rudder_tRudderTypeEnumList
#undef WeaponType_tAIDetectionRangeEnumList
#undef WeaponType_tAmmoDisplayTypeEnumList
#undef WeaponType_tSightDisplayTypeEnumList
#undef WeaponType_tTaskTypeEnumList
#undef WeaponType_tWeaponCategoryEnumList
#undef WeaponType_tWeaponIDEnumList
#undef WeaponType_tWeaponTypeEnumList
#undef Water_aptActiveWaterLayer
#undef Resource_tResourcePool
#undef Resource_tResourceList
#undef Main_tWinProcCBList
#undef QTask_tQTaskRefList
#undef QTask_atQTaskType
#undef QTask_atQTaskEventType
#undef QTask_aatQTaskFinalEvent
#undef File_tLoadInfoList
/* LP64-larger than their retail image slots: File_atDevice[5] 1160 B vs
 * 720 B at 0x704758 (memset stomped NetManager globals), devSTD_atFile[16]
 * 5120 B vs 4864 B, File_tDummyAsyncFile 296 B vs 284 B. */
#undef File_atDevice
#undef File_tDummyAsyncFile
#undef devSTD_atFile
#undef BreakPoint_tBreakPointLinkNodeList
#undef ExceptionHandler_tExceptionCallbackList
#undef QTask_tQTaskRefPool
#undef Sprite3D_tUDPool
#undef AmmoType_aptAmmoTypeFromIDTable
#undef WeaponType_tSpriteList
#undef MissionScoreSettings_azItemRequirementDesc
#undef MissionScoreSettings_azRank

extern igi2_g_DebugConsole_atActiveConsoleStack DebugConsole_atActiveConsoleStack;
extern igi2_g_DebugConsole_nAllocID DebugConsole_nAllocID;
extern igi2_g_DebugConsole_nStackPointer DebugConsole_nStackPointer;
extern igi2_g_DebugConsole_ptActiveDebugConsole DebugConsole_ptActiveDebugConsole;
extern igi2_g_DebugConsole_tConsoleList DebugConsole_tConsoleList;
extern igi2_g_DebugConsole_tDefaultConsoleID DebugConsole_tDefaultConsoleID;

extern igi2_g_DebugConsoleCommand_tConsoleCommandListList DebugConsoleCommand_tConsoleCommandListList;
extern igi2_g_DebugConsoleCommand_tGlobalCommandList DebugConsoleCommand_tGlobalCommandList;

extern igi2_g_RenderMode_atRenderMode RenderMode_atRenderMode;
extern igi2_g_RenderMode_atRenderModeMethod RenderMode_atRenderModeMethod;
extern igi2_g_RenderMode_tActiveRenderMode RenderMode_tActiveRenderMode;

extern igi2_g_RenderContext_tDrawList RenderContext_tDrawList;
extern igi2_g_RenderContext_ptTestRenderContext RenderContext_ptTestRenderContext;
extern igi2_g_RenderContext_tActiveRenderContext RenderContext_tActiveRenderContext;

extern igi2_g_EditVariable_ptParameterList EditVariable_ptParameterList;
extern igi2_g_EditVariable_ptSerializeParameterList EditVariable_ptSerializeParameterList;

extern igi2_g_MenuTextSelection_ptParameterList MenuTextSelection_ptParameterList;
extern igi2_g_MenuText_ptParameterList MenuText_ptParameterList;

extern igi2_g_Cabinet_ptSerializeParameterList Cabinet_ptSerializeParameterList;
extern igi2_g_Cabinet_ptParameterList Cabinet_ptParameterList;

extern igi2_g_dword_73D204 dword_73D204;
extern igi2_g_dword_73D208 dword_73D208;
extern igi2_g_dword_73D210 dword_73D210;
extern igi2_g_dword_73D218 dword_73D218;
extern igi2_g_dword_73D21C dword_73D21C;
extern igi2_g_dword_73D220 dword_73D220;

extern igi2_g_Batch_ptIBList Batch_ptIBList;
extern igi2_g_Batch_ptVBList Batch_ptVBList;

extern igi2_g_Symbol_nMaxReferencesUsed Symbol_nMaxReferencesUsed;
extern igi2_g_Symbol_nReferencesUsed Symbol_nReferencesUsed;
extern igi2_g_Symbol_ptSymbolHashTable Symbol_ptSymbolHashTable;
extern igi2_g_Symbol_ptSymbolVector Symbol_ptSymbolVector;
extern igi2_g_Symbol_tAllocatedReferenceList Symbol_tAllocatedReferenceList;
extern igi2_g_Symbol_tFreeReferenceList Symbol_tFreeReferenceList;
extern igi2_g_Symbol_tScriptSymbolReferenceBlockList Symbol_tScriptSymbolReferenceBlockList;

extern igi2_g_Script_pfErrorCallback Script_pfErrorCallback;
extern igi2_g_Script_pfMessageCallback Script_pfMessageCallback;
extern igi2_g_Script_pfWarningCallback Script_pfWarningCallback;
extern igi2_g_Script_pxErrorContext Script_pxErrorContext;
extern igi2_g_Script_pxMessageContext Script_pxMessageContext;
extern igi2_g_Script_pxWarningContext Script_pxWarningContext;

extern igi2_g_MTP_tMTPList MTP_tMTPList;
extern igi2_g_MTP_nLODVirModel MTP_nLODVirModel;
extern igi2_g_MTP_nLODVirModelInOpen MTP_nLODVirModelInOpen;
extern igi2_g_MTP_zFileName MTP_zFileName;
extern igi2_g_MTP_zRootDir MTP_zRootDir;
extern igi2_g_MTP_atLODVirModel MTP_atLODVirModel;

extern igi2_g_GenericPickup_ptParameterList GenericPickup_ptParameterList;
extern igi2_g_GenericPickup_ptSerializeParameterList GenericPickup_ptSerializeParameterList;

extern igi2_g_Direct3D_atDynamicVertexBuffer Direct3D_atDynamicVertexBuffer;
extern igi2_g_Direct3D_tDynamicIndexBuffer Direct3D_tDynamicIndexBuffer;
extern igi2_g_Direct3D_ptTextureStateBlock Direct3D_ptTextureStateBlock;
extern igi2_g_Direct3D_ptBlendStateBlock Direct3D_ptBlendStateBlock;
extern igi2_g_Direct3D_ptGenericStateBlock Direct3D_ptGenericStateBlock;
extern igi2_g_Direct3D_ptClippingStateBlock Direct3D_ptClippingStateBlock;
extern igi2_g_Direct3D_ptRestoreCallback Direct3D_ptRestoreCallback;
extern igi2_g_Direct3D_ptDestroyCallback Direct3D_ptDestroyCallback;
extern igi2_g_Direct3D_ptSetModeCallback Direct3D_ptSetModeCallback;
extern igi2_g_Direct3D_ptUnsetModeCallback Direct3D_ptUnsetModeCallback;
extern igi2_g_Direct3D_ptDevice Direct3D_ptDevice;
extern igi2_g_Direct3D_ptObject Direct3D_ptObject;
extern igi2_g_Direct3D_tState Direct3D_tState;
extern igi2_g_Direct3D_atCallback Direct3D_atCallback;
extern igi2_g_Direct3D_tActiveParameters Direct3D_tActiveParameters;

extern igi2_g_ParameterList_atParameterType ParameterList_atParameterType;
extern igi2_g_ParameterList_atParameterEvent ParameterList_atParameterEvent;
extern igi2_g_ParameterList_ptNameNodeList ParameterList_ptNameNodeList;
extern igi2_g_ParameterList_tParameterScalarContextList ParameterList_tParameterScalarContextList;

extern igi2_g_Level_atQTaskNoteHashTable Level_atQTaskNoteHashTable;
extern igi2_g_Level_tQTaskRangeList Level_tQTaskRangeList;

extern igi2_g_Graph_tGraphStreamCallbackList Graph_tGraphStreamCallbackList;
extern igi2_g_Graph_tGraphStreamCallbackFreeList Graph_tGraphStreamCallbackFreeList;
extern igi2_g_Graph_atGraphStreamCallbackItems Graph_atGraphStreamCallbackItems;
extern igi2_g_Graph_tGraphList Graph_tGraphList;
extern igi2_g_Graph_atGraphNodeDataSize Graph_atGraphNodeDataSize;
extern igi2_g_Graph_tLinkPool Graph_tLinkPool;
extern igi2_g_Graph_tNode Graph_tNode;
extern igi2_g_Graph_nLinkID1 Graph_nLinkID1;
extern igi2_g_Graph_nLinkID2 Graph_nLinkID2;
extern igi2_g_Graph_nLinkType Graph_nLinkType;
extern igi2_g_AIGraphAStarSearch_atTakenAStarSearchNodeBuffer AIGraphAStarSearch_atTakenAStarSearchNodeBuffer;
extern igi2_g_AIGraphAStarSearch_aptClosedTable AIGraphAStarSearch_aptClosedTable;
extern igi2_g_AIGraphAStarSearch_aptOpenTable AIGraphAStarSearch_aptOpenTable;
extern igi2_g_AIGraphAStarSearch_nTakenAStarSearchNodeIndex AIGraphAStarSearch_nTakenAStarSearchNodeIndex;

#undef dword_7B7A74C
extern uintptr_t dword_7B7A74C;

extern igi2_g_AISquad_tSquadTypeCategoryEnumList AISquad_tSquadTypeCategoryEnumList;
extern igi2_g_AmmoType_tEnumList AmmoType_tEnumList;
extern igi2_g_CarDoor_tAxisEnumList CarDoor_tAxisEnumList;
extern igi2_g_ColumnViewColumn_tDataTypeEnumList ColumnViewColumn_tDataTypeEnumList;
extern igi2_g_EditCamera_tFilterEnumList EditCamera_tFilterEnumList;
extern igi2_g_Grenade_tGrenadeTypeEnumList Grenade_tGrenadeTypeEnumList;
extern igi2_g_HeliDoor_tAxisEnumList HeliDoor_tAxisEnumList;
extern igi2_g_MagicObjConfig_tTaskTypeEnumList MagicObjConfig_tTaskTypeEnumList;
extern igi2_g_OverlayHolder_tOverlayTypeEnumList OverlayHolder_tOverlayTypeEnumList;
extern igi2_g_Rudder_tRudderTypeEnumList Rudder_tRudderTypeEnumList;
extern igi2_g_WeaponType_tAIDetectionRangeEnumList WeaponType_tAIDetectionRangeEnumList;
extern igi2_g_WeaponType_tAmmoDisplayTypeEnumList WeaponType_tAmmoDisplayTypeEnumList;
extern igi2_g_WeaponType_tSightDisplayTypeEnumList WeaponType_tSightDisplayTypeEnumList;
extern igi2_g_WeaponType_tTaskTypeEnumList WeaponType_tTaskTypeEnumList;
extern igi2_g_WeaponType_tWeaponCategoryEnumList WeaponType_tWeaponCategoryEnumList;
extern igi2_g_WeaponType_tWeaponIDEnumList WeaponType_tWeaponIDEnumList;
extern igi2_g_WeaponType_tWeaponTypeEnumList WeaponType_tWeaponTypeEnumList;
extern igi2_g_Water_aptActiveWaterLayer Water_aptActiveWaterLayer;
extern igi2_g_Resource_tResourcePool Resource_tResourcePool;
extern igi2_g_Resource_tResourceList Resource_tResourceList;
extern igi2_g_Main_tWinProcCBList Main_tWinProcCBList;
extern igi2_g_QTask_tQTaskRefList QTask_tQTaskRefList;
extern igi2_g_QTask_atQTaskType QTask_androidAtQTaskType;
extern igi2_g_QTask_atQTaskEventType QTask_androidAtQTaskEventType;
extern igi2_g_QTask_aatQTaskFinalEvent QTask_androidFinalEvent;
extern igi2_g_File_tLoadInfoList File_tLoadInfoList;
extern igi2_g_File_atDevice File_atDevice;
extern igi2_g_File_tDummyAsyncFile File_tDummyAsyncFile;
extern igi2_g_devSTD_atFile devSTD_atFile;
extern igi2_g_BreakPoint_tBreakPointLinkNodeList BreakPoint_tBreakPointLinkNodeList;
extern igi2_g_ExceptionHandler_tExceptionCallbackList ExceptionHandler_tExceptionCallbackList;
extern igi2_g_QTask_tQTaskRefPool QTask_tQTaskRefPool;
extern igi2_g_Sprite3D_tUDPool Sprite3D_tUDPool;
extern igi2_g_AmmoType_aptAmmoTypeFromIDTable AmmoType_aptAmmoTypeFromIDTable;
extern igi2_g_WeaponType_tSpriteList WeaponType_tSpriteList;
extern igi2_g_MissionScoreSettings_azItemRequirementDesc MissionScoreSettings_azItemRequirementDesc;
extern igi2_g_MissionScoreSettings_azRank MissionScoreSettings_azRank;

#undef Config_atInputPortDevice
extern igi2_g_Config_atInputPortDevice Config_atInputPortDevice;
#undef Config_atInputButton
extern igi2_g_Config_atInputButton Config_atInputButton;
#undef Config_atDeviceSource
extern igi2_g_Config_atDeviceSource Config_atDeviceSource;
#undef Config_atDefaultRemapButtonTable
extern igi2_g_Config_atDefaultRemapButtonTable Config_atDefaultRemapButtonTable;
#undef Config_azGameLanguage
extern igi2_g_Config_azGameLanguage Config_azGameLanguage;
#undef Config_azGameDifficulty
extern igi2_g_Config_azGameDifficulty Config_azGameDifficulty;
#undef GfxOptions_atDefaultOptions
extern igi2_g_GfxOptions_atDefaultOptions GfxOptions_atDefaultOptions;
#undef Config_zGameOptionsStart
extern const char *Config_zGameOptionsStart;
#undef Config_zGameOptionsPlayer
extern const char *Config_zGameOptionsPlayer;
#undef Config_zGameOptionsPlayerMissionStats
extern const char *Config_zGameOptionsPlayerMissionStats;
#undef Config_zGameOptionsInputRemapButton
extern const char *Config_zGameOptionsInputRemapButton;
#undef Config_zGameOptionsInputInvertMouse
extern const char *Config_zGameOptionsInputInvertMouse;
#undef Config_zGameOptionsInputMouseSentivity
extern const char *Config_zGameOptionsInputMouseSentivity;
#undef Config_zGameOptionsGraphicDisplay
extern const char *Config_zGameOptionsGraphicDisplay;
#undef Config_zGameOptionsGraphicDevice
extern const char *Config_zGameOptionsGraphicDevice;
#undef Config_zGameOptionsGraphicGamma
extern const char *Config_zGameOptionsGraphicGamma;
#undef Config_zGameOptionsGameLanguage
extern const char *Config_zGameOptionsGameLanguage;
#undef Config_zGameOptionsGameDifficultyLevel
extern const char *Config_zGameOptionsGameDifficultyLevel;
#undef Config_zGameOptionsGameBlood
extern const char *Config_zGameOptionsGameBlood;
#undef Config_zGameOptionsGameIsHideInventory
extern const char *Config_zGameOptionsGameIsHideInventory;
#undef Config_zGameOptionsSoundSpeech
extern const char *Config_zGameOptionsSoundSpeech;
#undef Config_zGameOptionsSoundMusic
extern const char *Config_zGameOptionsSoundMusic;
#undef Config_zGameOptionsSoundFX
extern const char *Config_zGameOptionsSoundFX;
#undef Config_zGameOptions3DProvider
extern const char *Config_zGameOptions3DProvider;
#undef off_6BA0C4
extern char *off_6BA0C4;
#undef Config_zGameOptionsActiveMission
extern const char *Config_zGameOptionsActiveMission;
#undef Config_zGameOptionsContentControlPW
extern const char *Config_zGameOptionsContentControlPW;
#undef Config_zGameOptionsGraphicCrossHairAlpha
extern const char *Config_zGameOptionsGraphicCrossHairAlpha;
#undef Config_zGameOptionsGraphicCrossHairThickness
extern const char *Config_zGameOptionsGraphicCrossHairThickness;
#undef Config_zGameOptionsGraphicCrossHairColour
extern const char *Config_zGameOptionsGraphicCrossHairColour;
#undef Config_zGameOptionsGraphicForceSoftwareVP
extern const char *Config_zGameOptionsGraphicForceSoftwareVP;

#undef File_abAccessMode
extern igi2_g_File_abAccessMode File_abAccessMode;

/* QVM dispatch entries contain function pointers: keep the runtime table at
 * native pointer width instead of overlaying the retail 32-bit image table. */
#undef QVM_atOpCode
extern igi2_g_QVM_atOpCode QVM_androidAtOpCode;
#define QVM_atOpCode QVM_androidAtOpCode

#define QTask_atQTaskType QTask_androidAtQTaskType
#define QTask_atQTaskEventType QTask_androidAtQTaskEventType
#define QTask_aatQTaskFinalEvent QTask_androidFinalEvent

#undef QTask_atProtectedQTaskStack
#undef dword_849C7DC
extern struct ProtectedQTaskStackElement_s g_android_ProtectedQTaskStackStorage[66];
#define QTask_atProtectedQTaskStack (&g_android_ProtectedQTaskStackStorage[1])
#define dword_849C7DC ((uintptr_t *)&g_android_ProtectedQTaskStackStorage[0])

/* dword_834E068 is the last-drawn render primitive: every writer stores a
 * context/primitive pointer and readers dereference it for ePrimType.
 * A _DWORD at the retail address truncates it on LP64. */
#undef dword_834E068
extern uintptr_t dword_834E068;

#undef dword_7B778E4
#undef dword_7B778E8
extern uintptr_t g_android_dword_7B778E4;
extern uintptr_t g_android_dword_7B778E8;
#define dword_7B778E4 g_android_dword_7B778E4
#define dword_7B778E8 g_android_dword_7B778E8

#define String_GetWordEx String_GetWordEx_Widened
int __cdecl String_GetWordEx_Widened(const char *a1, _BYTE *a2, void *a3, int a4, int a5);

#define String_GetInteger String_GetInteger_Widened
int __cdecl String_GetInteger_Widened(int a1, const char *a2);

/* D3DX8 helpers the Android D3D8 backend provides. The generated headers
 * declare these K&R-style (int f();) and the decompiled call sites cast
 * every pointer to int, which truncates them on LP64. Arity and argument
 * order below are taken from those call sites, not the D3DX9 SDK:
 * D3DXAssembleShader gets 6 arguments (source, length, 0, 0, &function,
 * &errors -- flags and the constants buffer, both unused by the game),
 * D3DXCheckTextureRequirements 7 (usage by value, pool by value),
 * D3DXCreateTextureFromFileInMemoryEx 15, D3DXLoadSurfaceFromMemory 10,
 * D3DXLoadSurfaceFromFileInMemory 9. Returns stay int to match the
 * generated declarations; the matrix/vector callers all ignore the value
 * the SDK would return as a pointer. Implementations must match these
 * signatures exactly. */
int D3DXAssembleShader(const void *pSrcData, unsigned int nSrcDataLen, unsigned int nFlags,
                       struct ID3DXBuffer **ppConstants, struct ID3DXBuffer **ppShader,
                       struct ID3DXBuffer **ppErrorMsgs);
int D3DXCheckTextureRequirements(struct IDirect3DDevice8 *ptDevice, unsigned int *pnWidth,
                                 unsigned int *pnHeight, unsigned int *pnNumMipLevels,
                                 unsigned int nUsage, enum _D3DFORMAT *peFormat,
                                 enum _D3DPOOL ePool);
int D3DXCreateTextureFromFileInMemoryEx(struct IDirect3DDevice8 *ptDevice, const void *pSrcData,
                                        unsigned int nSrcDataSize, unsigned int nWidth,
                                        unsigned int nHeight, unsigned int nMipLevels,
                                        unsigned int nUsage, enum _D3DFORMAT eFormat,
                                        enum _D3DPOOL ePool, unsigned int nFilter,
                                        unsigned int nMipFilter, unsigned int nColorKey,
                                        D3DXIMAGE_INFO *ptSrcInfo, PALETTEENTRY *ptPalette,
                                        struct IDirect3DTexture8 **ppTexture);
int D3DXLoadSurfaceFromMemory(struct IDirect3DSurface8 *ptDestSurface,
                              const PALETTEENTRY *ptDestPalette, const RECT *ptDestRect,
                              const void *pSrcMemory, enum _D3DFORMAT eSrcFormat,
                              unsigned int nSrcPitch, const PALETTEENTRY *ptSrcPalette,
                              const RECT *ptSrcRect, unsigned int nFilter,
                              unsigned int nColorKey);
int D3DXLoadSurfaceFromFileInMemory(struct IDirect3DSurface8 *ptDestSurface,
                                    const PALETTEENTRY *ptDestPalette, const RECT *ptDestRect,
                                    const void *pSrcData, unsigned int nSrcDataSize,
                                    const RECT *ptSrcRect, unsigned int nFilter,
                                    unsigned int nColorKey, D3DXIMAGE_INFO *ptSrcInfo);
int D3DXMatrixInverse(struct _D3DMATRIX *ptOut, float *pvDeterminant,
                      const struct _D3DMATRIX *ptIn);
int D3DXMatrixLookAtLH(struct _D3DMATRIX *ptOut, const D3DXVECTOR3 *ptEye,
                       const D3DXVECTOR3 *ptAt, const D3DXVECTOR3 *ptUp);
int D3DXMatrixMultiply(struct _D3DMATRIX *ptOut, const struct _D3DMATRIX *ptA,
                       const struct _D3DMATRIX *ptB);
int D3DXMatrixTranspose(struct _D3DMATRIX *ptOut, const struct _D3DMATRIX *ptIn);
int D3DXVec4Transform(struct D3DXVECTOR4 *ptOut, const struct D3DXVECTOR4 *ptIn,
                      const struct _D3DMATRIX *ptMatrix);

#endif
