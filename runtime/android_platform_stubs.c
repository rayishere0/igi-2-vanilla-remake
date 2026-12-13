#include "igi2.h"
#include "mss_api.h"
#include <stdlib.h>

/* Stage 1 Android link shims. Audio, physical gamepads, and the telnet host
 * are platform backends scheduled for later stages; keep their ABI available
 * without importing the Windows-only DirectSound/DirectInput implementations. */

struct SoundModify_t *Sound_DefaultSoundModify(struct SoundModify_t *ptModify)
{
  return ptModify;
}

void Sound_SetVolumeCD(float vMasterVol, float vPlayedVol)
{
  (void)vMasterVol;
  (void)vPlayedVol;
}

int Sound_Set3DProvider(int iProvider)
{
  return iProvider;
}

float Sound_GetSampleDuration(struct Sample_s *ptSample)
{
  (void)ptSample;
  return 0.0f;
}

char *Sound_RegisterSample(char *pzFilename, unsigned int nSize, enum bool isInResource)
{
  (void)pzFilename;
  (void)nSize;
  (void)isInResource;
  return nullptr;
}

void Sound_CropFilenameToSamplename(char *pzSamplename, char *pzFilename)
{
  if ( pzSamplename )
    pzSamplename[0] = '\0';
  (void)pzFilename;
}

void Sound_FreeSound(struct Sound_s *ptSound) { (void)ptSound; }
void Sound_CDPause(void) {}
void Sound_CDUnPause(void) {}
void Sound_Open(void) {}
void Sound_Close(void) {}
char *Sound_RemoveSample(char *pzFilename) { (void)pzFilename; return nullptr; }
void Sound_ModifySound(struct Sound_s *ptSound, struct SoundModify_t *ptModify) { (void)ptSound; (void)ptModify; }
struct Sound_s *Sound_PlaySample(struct Sample_s *ptSample, int bFlags, struct SoundModify_t *ptModify)
{
  (void)ptSample;
  (void)bFlags;
  (void)ptModify;
  return nullptr;
}
void Sound_CDPlay(int nTrackNum, enum bool isRepeat) { (void)nTrackNum; (void)isRepeat; }

unsigned int AIL_3D_sample_status(H3DSAMPLE sample)
{
  (void)sample;
  return 0;
}

unsigned int AIL_sample_status(HSAMPLE sample)
{
  (void)sample;
  return 0;
}

int AIL_stream_status(HSTREAM stream)
{
  (void)stream;
  return 0;
}

void AIL_set_3D_speaker_type(HPROVIDER provider, int speakerType)
{
  (void)provider;
  (void)speakerType;
}

void TelnetHost_CreateListenerThread(struct MyThreadContext_s *ptContext) { (void)ptContext; }
void TelnetHost_TerminateListenerThread(struct MyThreadContext_s *ptContext) { (void)ptContext; }
void TelnetHost_PollListenerThread(struct MyThreadContext_s *ptContext) { (void)ptContext; }
void Joypad_Update(void) {}
void Joypad_Open(void) {}
void Joypad_Close(void) {}
void Debug_InitCallbacks(void) {}
void ExceptionHandler_Open(void) {}
void AIL_shutdown(void) {}


void Debug_Close(void) {}
void Debug_ExitFunc(void) { abort(); }
void Debug_LogEnd(void) {}
void Debug_LogStart(void) {}
void Debug_MsgBoxFunc(char *zMessage) { (void)zMessage; }
void Debug_Open(void) {}
void Debug_ParseQuietCmd(char *zUnused) { (void)zUnused; }

void ExceptionHandler_Close(void) {}
void ExceptionHandler_GenerateExceptionReport(struct _EXCEPTION_POINTERS *ptExceptionInfo) { (void)ptExceptionInfo; }
char *ExceptionHandler_GetExceptionString(unsigned int dwCode) { (void)dwCode; return nullptr; }
int ExceptionHandler_GetLogicalAddress(void *addr, char *szModule, unsigned int len, unsigned int *pnSection, unsigned int *pnOffset)
{
  (void)addr;
  if ( szModule && len )
    szModule[0] = '\0';
  if ( pnSection )
    *pnSection = 0;
  if ( pnOffset )
    *pnOffset = 0;
  return 0;
}
void ExceptionHandler_RegisterExceptionCallback(void (*pfExceptionCallback)(void *), void *pxContext)
{
  (void)pfExceptionCallback;
  (void)pxContext;
}
void ExceptionHandler_RemoveExceptionCallback(void (*pfExceptionCallback)(void *)) { (void)pfExceptionCallback; }

struct Result_s *pfSymbolParse__(struct Result_s *ptResult)
{
  ptResult->nResult = dword_6C02F8 != 0;
  ptResult->vResult = ptResult->nResult ? 1.0 : 0.0;
  ptResult->zResult = (char *)&g_zInitialValue;
  dword_6C02F8 = 0;
  return ptResult;
}

#if defined(__ANDROID__) || defined(ANDROID)
/* Safe BSS global allocations to prevent retail 32-bit address collisions on LP64 */
igi2_g_DebugConsole_atActiveConsoleStack DebugConsole_atActiveConsoleStack;
igi2_g_DebugConsole_nAllocID DebugConsole_nAllocID;
igi2_g_DebugConsole_nStackPointer DebugConsole_nStackPointer;
igi2_g_DebugConsole_ptActiveDebugConsole DebugConsole_ptActiveDebugConsole;
igi2_g_DebugConsole_tConsoleList DebugConsole_tConsoleList;
igi2_g_DebugConsole_tDefaultConsoleID DebugConsole_tDefaultConsoleID;

igi2_g_DebugConsoleCommand_tConsoleCommandListList DebugConsoleCommand_tConsoleCommandListList;
igi2_g_DebugConsoleCommand_tGlobalCommandList DebugConsoleCommand_tGlobalCommandList;

igi2_g_RenderMode_atRenderMode RenderMode_atRenderMode;
igi2_g_RenderMode_atRenderModeMethod RenderMode_atRenderModeMethod;
igi2_g_RenderMode_tActiveRenderMode RenderMode_tActiveRenderMode;

igi2_g_RenderContext_tDrawList RenderContext_tDrawList;
igi2_g_RenderContext_ptTestRenderContext RenderContext_ptTestRenderContext;
igi2_g_RenderContext_tActiveRenderContext RenderContext_tActiveRenderContext;

igi2_g_EditVariable_ptParameterList EditVariable_ptParameterList;
igi2_g_EditVariable_ptSerializeParameterList EditVariable_ptSerializeParameterList;

igi2_g_MenuTextSelection_ptParameterList MenuTextSelection_ptParameterList;
igi2_g_MenuText_ptParameterList MenuText_ptParameterList;

igi2_g_Cabinet_ptSerializeParameterList Cabinet_ptSerializeParameterList;
igi2_g_Cabinet_ptParameterList Cabinet_ptParameterList;

igi2_g_dword_73D204 dword_73D204 = 0;
igi2_g_dword_73D208 dword_73D208 = 0;
igi2_g_dword_73D210 dword_73D210 = NULL;
igi2_g_dword_73D218 dword_73D218 = NULL;
igi2_g_dword_73D21C dword_73D21C = 0;
igi2_g_dword_73D220 dword_73D220 = NULL;

igi2_g_Batch_ptIBList Batch_ptIBList = NULL;
igi2_g_Batch_ptVBList Batch_ptVBList = NULL;

igi2_g_Symbol_nMaxReferencesUsed Symbol_nMaxReferencesUsed = 0;
igi2_g_Symbol_nReferencesUsed Symbol_nReferencesUsed = 0;
igi2_g_Symbol_ptSymbolHashTable Symbol_ptSymbolHashTable = NULL;
igi2_g_Symbol_ptSymbolVector Symbol_ptSymbolVector = NULL;
igi2_g_Symbol_tAllocatedReferenceList Symbol_tAllocatedReferenceList;
igi2_g_Symbol_tFreeReferenceList Symbol_tFreeReferenceList;
igi2_g_Symbol_tScriptSymbolReferenceBlockList Symbol_tScriptSymbolReferenceBlockList;

igi2_g_Script_pfErrorCallback Script_pfErrorCallback = NULL;
igi2_g_Script_pfMessageCallback Script_pfMessageCallback = NULL;
igi2_g_Script_pfWarningCallback Script_pfWarningCallback = NULL;
igi2_g_Script_pxErrorContext Script_pxErrorContext = NULL;
igi2_g_Script_pxMessageContext Script_pxMessageContext = NULL;
igi2_g_Script_pxWarningContext Script_pxWarningContext = NULL;

igi2_g_MTP_tMTPList MTP_tMTPList;
igi2_g_MTP_nLODVirModel MTP_nLODVirModel = 0;
igi2_g_MTP_nLODVirModelInOpen MTP_nLODVirModelInOpen = 0;
igi2_g_MTP_zFileName MTP_zFileName;
igi2_g_MTP_zRootDir MTP_zRootDir;
igi2_g_MTP_atLODVirModel MTP_atLODVirModel;

igi2_g_GenericPickup_ptParameterList GenericPickup_ptParameterList = NULL;
igi2_g_GenericPickup_ptSerializeParameterList GenericPickup_ptSerializeParameterList = NULL;

igi2_g_Direct3D_atDynamicVertexBuffer Direct3D_atDynamicVertexBuffer;
igi2_g_Direct3D_tDynamicIndexBuffer Direct3D_tDynamicIndexBuffer;
igi2_g_Direct3D_ptTextureStateBlock Direct3D_ptTextureStateBlock = NULL;
igi2_g_Direct3D_ptBlendStateBlock Direct3D_ptBlendStateBlock = NULL;
igi2_g_Direct3D_ptGenericStateBlock Direct3D_ptGenericStateBlock = NULL;
igi2_g_Direct3D_ptClippingStateBlock Direct3D_ptClippingStateBlock = NULL;
igi2_g_Direct3D_ptRestoreCallback Direct3D_ptRestoreCallback = NULL;
igi2_g_Direct3D_ptDestroyCallback Direct3D_ptDestroyCallback = NULL;
igi2_g_Direct3D_ptSetModeCallback Direct3D_ptSetModeCallback = NULL;
igi2_g_Direct3D_ptUnsetModeCallback Direct3D_ptUnsetModeCallback = NULL;
igi2_g_Direct3D_ptDevice Direct3D_ptDevice = NULL;
igi2_g_Direct3D_ptObject Direct3D_ptObject = NULL;
/* See android_globals.h: these three outgrow their retail slots on LP64. */
igi2_g_Direct3D_tState Direct3D_tState;
igi2_g_Direct3D_atCallback Direct3D_atCallback;
igi2_g_Direct3D_tActiveParameters Direct3D_tActiveParameters;

igi2_g_ParameterList_atParameterType ParameterList_atParameterType;
igi2_g_ParameterList_atParameterEvent ParameterList_atParameterEvent;
igi2_g_ParameterList_ptNameNodeList ParameterList_ptNameNodeList = NULL;
igi2_g_ParameterList_tParameterScalarContextList ParameterList_tParameterScalarContextList;

igi2_g_Level_atQTaskNoteHashTable Level_atQTaskNoteHashTable;
igi2_g_Level_tQTaskRangeList Level_tQTaskRangeList;
uintptr_t dword_7B7A74C = 0;
uintptr_t dword_834E068 = 0; /* last-drawn render primitive, see android_globals.h */

igi2_g_Graph_tGraphStreamCallbackList Graph_tGraphStreamCallbackList;
igi2_g_Graph_tGraphStreamCallbackFreeList Graph_tGraphStreamCallbackFreeList;
igi2_g_Graph_atGraphStreamCallbackItems Graph_atGraphStreamCallbackItems;
igi2_g_Graph_tGraphList Graph_tGraphList;
igi2_g_Graph_atGraphNodeDataSize Graph_atGraphNodeDataSize;
igi2_g_Graph_tLinkPool Graph_tLinkPool;
igi2_g_Graph_tNode Graph_tNode;
igi2_g_Graph_nLinkID1 Graph_nLinkID1 = 0;
igi2_g_Graph_nLinkID2 Graph_nLinkID2 = 0;
igi2_g_Graph_nLinkType Graph_nLinkType = 0;
igi2_g_AIGraphAStarSearch_atTakenAStarSearchNodeBuffer AIGraphAStarSearch_atTakenAStarSearchNodeBuffer;
igi2_g_AIGraphAStarSearch_aptClosedTable AIGraphAStarSearch_aptClosedTable;
igi2_g_AIGraphAStarSearch_aptOpenTable AIGraphAStarSearch_aptOpenTable;
igi2_g_AIGraphAStarSearch_nTakenAStarSearchNodeIndex AIGraphAStarSearch_nTakenAStarSearchNodeIndex = 0;

igi2_g_AISquad_tSquadTypeCategoryEnumList AISquad_tSquadTypeCategoryEnumList;
igi2_g_AmmoType_tEnumList AmmoType_tEnumList;
igi2_g_CarDoor_tAxisEnumList CarDoor_tAxisEnumList;
igi2_g_ColumnViewColumn_tDataTypeEnumList ColumnViewColumn_tDataTypeEnumList;
igi2_g_EditCamera_tFilterEnumList EditCamera_tFilterEnumList;
igi2_g_Grenade_tGrenadeTypeEnumList Grenade_tGrenadeTypeEnumList;
igi2_g_HeliDoor_tAxisEnumList HeliDoor_tAxisEnumList;
igi2_g_MagicObjConfig_tTaskTypeEnumList MagicObjConfig_tTaskTypeEnumList;
igi2_g_OverlayHolder_tOverlayTypeEnumList OverlayHolder_tOverlayTypeEnumList;
igi2_g_Rudder_tRudderTypeEnumList Rudder_tRudderTypeEnumList;
igi2_g_WeaponType_tAIDetectionRangeEnumList WeaponType_tAIDetectionRangeEnumList;
igi2_g_WeaponType_tAmmoDisplayTypeEnumList WeaponType_tAmmoDisplayTypeEnumList;
igi2_g_WeaponType_tSightDisplayTypeEnumList WeaponType_tSightDisplayTypeEnumList;
igi2_g_WeaponType_tTaskTypeEnumList WeaponType_tTaskTypeEnumList;
igi2_g_WeaponType_tWeaponCategoryEnumList WeaponType_tWeaponCategoryEnumList;
igi2_g_WeaponType_tWeaponIDEnumList WeaponType_tWeaponIDEnumList;
igi2_g_WeaponType_tWeaponTypeEnumList WeaponType_tWeaponTypeEnumList;
igi2_g_Water_aptActiveWaterLayer Water_aptActiveWaterLayer;
igi2_g_Resource_tResourcePool Resource_tResourcePool;
igi2_g_Resource_tResourceList Resource_tResourceList;
igi2_g_Main_tWinProcCBList Main_tWinProcCBList;
igi2_g_QTask_tQTaskRefList QTask_tQTaskRefList;
igi2_g_File_tLoadInfoList File_tLoadInfoList;
igi2_g_File_atDevice File_atDevice;
igi2_g_File_tDummyAsyncFile File_tDummyAsyncFile;
igi2_g_devSTD_atFile devSTD_atFile;
igi2_g_BreakPoint_tBreakPointLinkNodeList BreakPoint_tBreakPointLinkNodeList;
igi2_g_ExceptionHandler_tExceptionCallbackList ExceptionHandler_tExceptionCallbackList;
igi2_g_QTask_tQTaskRefPool QTask_tQTaskRefPool;
igi2_g_Sprite3D_tUDPool Sprite3D_tUDPool;
igi2_g_AmmoType_aptAmmoTypeFromIDTable AmmoType_aptAmmoTypeFromIDTable;
igi2_g_WeaponType_tSpriteList WeaponType_tSpriteList;
igi2_g_MissionScoreSettings_azItemRequirementDesc MissionScoreSettings_azItemRequirementDesc;
igi2_g_MissionScoreSettings_azRank MissionScoreSettings_azRank = {
  "Unranked",
  "Rank1",
  "Rank2",
  "Rank3",
  "Rank4",
  "Rank5",
  "Rank6",
  "Rank7",
  "Rank8",
  "Rank9"
};

igi2_g_Config_atInputPortDevice Config_atInputPortDevice = {
  {"INPUTPORT_DEVICE_KEYBOARD", 1},
  {"INPUTPORT_DEVICE_JOYPAD", 2},
  {"INPUTPORT_DEVICE_MOUSE", 3},
};

igi2_g_Config_atInputButton Config_atInputButton = {
  {"TAB-Movement", 0x0ULL},
  {"MoveForwards", 0x4ULL},
  {"MoveBackwards", 0x8ULL},
  {"MoveLeft", 0x1ULL},
  {"MoveRight", 0x2ULL},
  {"TurnLeft", 0x100ULL},
  {"TurnRight", 0x200ULL},
  {"Jump", 0x800ULL},
  {"Crouch", 0x400ULL},
  {"RaiseStance", 0x1000ULL},
  {"LowerStance", 0x2000ULL},
  {"ToggleStandLie", 0x40000000000000ULL},
  {"ToggleWalkRun", 0x4000ULL},
  {"ModifyWalkRun", 0x8000ULL},
  {"TAB-Actions & Equipment", 0x0ULL},
  {"Activate", 0x20000ULL},
  {"Peek", 0x10000ULL},
  {"Binoculars", 0x1000000ULL},
  {"ZoomIn", 0x2000000ULL},
  {"ZoomOut", 0x4000000ULL},
  {"Thermal", 0x8000000ULL},
  {"ComputerMap", 0x10000000ULL},
  {"ComputerLog", 0x100000000000ULL},
  {"ComputerObjectives", 0x200000000000ULL},
  {"ComputerIGIHQ", 0x400000000000ULL},
  {"QuickLoad", 0x40000000000ULL},
  {"TAB-Combat", 0x0ULL},
  {"Fire", 0x80000ULL},
  {"AlternateFire", 0x100000ULL},
  {"NextWeapon", 0x200000ULL},
  {"PrevWeapon", 0x400000ULL},
  {"Reload", 0x40000ULL},
  {"DropWeapon", 0x800000ULL},
  {"WeaponCategory3", 0x400000000ULL},
  {"WeaponCategory2", 0x200000000ULL},
  {"WeaponCategory1", 0x100000000ULL},
  {"WeaponCategory4", 0x800000000ULL},
  {"WeaponCategory5", 0x1000000000ULL},
  {"WeaponCategory6", 0x2000000000ULL},
  {"WeaponCategory7", 0x4000000000ULL},
  {"WeaponCategory9", 0x10000000000ULL},
  {"Inventory", 0x4000000000000ULL},
  {"TAB-Multiplayer", 0x0ULL},
  {"Shop", 0x20000000000ULL},
  {"Radio", 0x20000000ULL},
  {"SquadRadio", 0x20000000000000ULL},
  {"Say", 0x40000000ULL},
  {"TeamSay", 0x80000000ULL},
  {"ChangeTeams", 0x800000000000ULL},
  {"Scores", 0x1000000000000ULL},
  {"Console", 0x2000000000000ULL},
  {"BuyPrimaryAmmo", 0x8000000000000ULL},
  {"BuySecondaryAmmo", 0x10000000000000ULL},
};

igi2_g_Config_atDeviceSource Config_atDeviceSource = {
  {"KEY_ANGLE", 0x40000056UL},
  {"KEY_A", 0x4000001eUL},
  {"KEY_B", 0x40000030UL},
  {"KEY_C", 0x4000002eUL},
  {"KEY_D", 0x40000020UL},
  {"KEY_E", 0x40000012UL},
  {"KEY_F", 0x40000021UL},
  {"KEY_G", 0x40000022UL},
  {"KEY_H", 0x40000023UL},
  {"KEY_I", 0x40000017UL},
  {"KEY_J", 0x40000024UL},
  {"KEY_K", 0x40000025UL},
  {"KEY_L", 0x40000026UL},
  {"KEY_M", 0x40000032UL},
  {"KEY_N", 0x40000031UL},
  {"KEY_O", 0x40000018UL},
  {"KEY_P", 0x40000019UL},
  {"KEY_Q", 0x40000010UL},
  {"KEY_R", 0x40000013UL},
  {"KEY_S", 0x4000001fUL},
  {"KEY_T", 0x40000014UL},
  {"KEY_U", 0x40000016UL},
  {"KEY_V", 0x4000002fUL},
  {"KEY_W", 0x40000011UL},
  {"KEY_X", 0x4000002dUL},
  {"KEY_Y", 0x40000015UL},
  {"KEY_Z", 0x4000002cUL},
  {"KEY_0", 0x4000000bUL},
  {"KEY_1", 0x40000002UL},
  {"KEY_2", 0x40000003UL},
  {"KEY_3", 0x40000004UL},
  {"KEY_4", 0x40000005UL},
  {"KEY_5", 0x40000006UL},
  {"KEY_6", 0x40000007UL},
  {"KEY_7", 0x40000008UL},
  {"KEY_8", 0x40000009UL},
  {"KEY_9", 0x4000000aUL},
  {"KEY_SEPARATOR", 0x40000034UL},
  {"KEY_DECIMAL", 0x40000053UL},
  {"KEY_COMMA", 0x40000033UL},
  {"KEY_SLASH", 0x40000035UL},
  {"KEY_CAPITAL", 0x4000003aUL},
  {"KEY_BACKSLASH", 0x4000002bUL},
  {"KEY_BACKSPACE", 0x4000000eUL},
  {"KEY_UNDERLINE", 0x40000093UL},
  {"KEY_NUMLOCK", 0x40000045UL},
  {"KEY_SCROLL", 0x40000046UL},
  {"KEY_TAB", 0x4000000fUL},
  {"KEY_RETURN", 0x4000001cUL},
  {"KEY_LEFT_SHIFT", 0x4000002aUL},
  {"KEY_RIGHT_SHIFT", 0x40000036UL},
  {"KEY_LEFT_CTRL", 0x4000001dUL},
  {"KEY_RIGHT_CTRL", 0x4000009dUL},
  {"KEY_DIVIDE", 0x400000b5UL},
  {"KEY_MULTIPLY", 0x40000037UL},
  {"KEY_SUBTRACT", 0x4000004aUL},
  {"KEY_ADD", 0x4000004eUL},
  {"KEY_MINUS", 0x4000000cUL},
  {"KEY_EQUALS", 0x4000000dUL},
  {"KEY_LEFT_BRACKET", 0x4000001aUL},
  {"KEY_RIGHT_BRACKET", 0x4000001bUL},
  {"KEY_SEMICOLON", 0x40000027UL},
  {"KEY_APOSTROPHE", 0x40000028UL},
  {"KEY_GRAVE", 0x40000029UL},
  {"KEY_SPACE", 0x40000039UL},
  {"KEY_END", 0x400000cfUL},
  {"KEY_HOME", 0x400000c7UL},
  {"KEY_LEFT", 0x400000cbUL},
  {"KEY_UP", 0x400000c8UL},
  {"KEY_RIGHT", 0x400000cdUL},
  {"KEY_DOWN", 0x400000d0UL},
  {"KEY_INSERT", 0x400000d2UL},
  {"KEY_DELETE", 0x400000d3UL},
  {"KEY_PAGEUP", 0x400000c9UL},
  {"KEY_PAGEDOWN", 0x400000d1UL},
  {"KEY_F1", 0x4000003bUL},
  {"KEY_F2", 0x4000003cUL},
  {"KEY_F3", 0x4000003dUL},
  {"KEY_F4", 0x4000003eUL},
  {"KEY_F5", 0x4000003fUL},
  {"KEY_F6", 0x40000040UL},
  {"KEY_F7", 0x40000041UL},
  {"KEY_F8", 0x40000042UL},
  {"KEY_F9", 0x40000043UL},
  {"KEY_F10", 0x40000044UL},
  {"KEY_F11", 0x40000057UL},
  {"KEY_F12", 0x40000058UL},
  {"KEY_F13", 0x40000064UL},
  {"KEY_F14", 0x40000065UL},
  {"KEY_F15", 0x40000066UL},
  {"KEY_NUMPAD0", 0x40000052UL},
  {"KEY_NUMPAD1", 0x4000004fUL},
  {"KEY_NUMPAD2", 0x40000050UL},
  {"KEY_NUMPAD3", 0x40000051UL},
  {"KEY_NUMPAD4", 0x4000004bUL},
  {"KEY_NUMPAD5", 0x4000004cUL},
  {"KEY_NUMPAD6", 0x4000004dUL},
  {"KEY_NUMPAD7", 0x40000047UL},
  {"KEY_NUMPAD8", 0x40000048UL},
  {"KEY_NUMPAD9", 0x40000049UL},
  {"KEY_NUMPADENTER", 0x4000009cUL},
  {"KEY_NUMPADCOMMA", 0x400000b3UL},
  {"KEY_NUMPADEQUALS", 0x4000008dUL},
  {"MOUSE_BUTTON_1", 0xc0000001UL},
  {"MOUSE_BUTTON_2", 0xc0000002UL},
  {"MOUSE_BUTTON_3", 0xc0000004UL},
  {"MOUSE_BUTTON_4", 0xc0000008UL},
  {"MOUSE_BUTTON_5", 0xc0000010UL},
  {"MOUSE_BUTTON_6", 0xc0000020UL},
  {"MOUSE_BUTTON_7", 0xc0000040UL},
  {"MOUSE_BUTTON_8", 0xc0000080UL},
  {"MOUSE_WHEEL_UP", 0xc0000100UL},
  {"MOUSE_WHEEL_DOWN", 0xc0000200UL},
  {"", 0},
  {"", 0},
  {"", 0},
  {"", 0},
  {"", 0},
  {"", 0},
};

igi2_g_Config_atDefaultRemapButtonTable Config_atDefaultRemapButtonTable = {
  {0x4ULL, 1, 0x11UL},
  {0x4ULL, 1, 0xc8UL},
  {0x8ULL, 1, 0x1fUL},
  {0x8ULL, 1, 0xd0UL},
  {0x1ULL, 1, 0x1eUL},
  {0x1ULL, 1, 0xcbUL},
  {0x2ULL, 1, 0x20UL},
  {0x2ULL, 1, 0xcdUL},
  {0x100ULL, 1, 0x2dUL},
  {0x200ULL, 1, 0x2eUL},
  {0x800ULL, 1, 0x39UL},
  {0x800ULL, 1, 0x52UL},
  {0x400ULL, 1, 0x2aUL},
  {0x400ULL, 1, 0x9dUL},
  {0x1000ULL, 1, 0x10UL},
  {0x1000ULL, 1, 0xd2UL},
  {0x2000ULL, 1, 0x2cUL},
  {0x2000ULL, 1, 0xd3UL},
  {0x4000ULL, 1, 0x3aUL},
  {0x4000ULL, 1, 0xcfUL},
  {0x20000ULL, 1, 0x12UL},
  {0x20000ULL, 1, 0x36UL},
  {0x10000ULL, 1, 0x56UL},
  {0x10000ULL, 1, 0x53UL},
  {0x1000000ULL, 1, 0x30UL},
  {0x1000000ULL, 1, 0xc7UL},
  {0x2000000ULL, 1, 0x23UL},
  {0x2000000ULL, 3, 0x100UL},
  {0x4000000ULL, 1, 0x31UL},
  {0x4000000ULL, 3, 0x200UL},
  {0x8000000ULL, 1, 0x14UL},
  {0x8000000ULL, 1, 0xc9UL},
  {0x10000000ULL, 1, 0x32UL},
  {0x10000000ULL, 1, 0x9cUL},
  {0x100000000000ULL, 1, 0x26UL},
  {0x200000000000ULL, 1, 0x18UL},
  {0x400000000000ULL, 1, 0x17UL},
  {0x40000000000ULL, 1, 0x41UL},
  {0x80000ULL, 1, 0x1dUL},
  {0x80000ULL, 3, 0x1UL},
  {0x100000ULL, 3, 0x2UL},
  {0x200000ULL, 1, 0x21UL},
  {0x200000ULL, 1, 0x1bUL},
  {0x400000ULL, 1, 0x2fUL},
  {0x400000ULL, 1, 0x2bUL},
  {0x40000ULL, 1, 0x13UL},
  {0x40000ULL, 1, 0x1cUL},
  {0x800000ULL, 1, 0x22UL},
  {0x800000ULL, 1, 0xd1UL},
  {0x400000000ULL, 1, 0x2UL},
  {0x400000000ULL, 1, 0x4fUL},
  {0x200000000ULL, 1, 0x3UL},
  {0x200000000ULL, 1, 0x50UL},
  {0x100000000ULL, 1, 0x4UL},
  {0x100000000ULL, 1, 0x51UL},
  {0x800000000ULL, 1, 0x5UL},
  {0x800000000ULL, 1, 0x4bUL},
  {0x1000000000ULL, 1, 0x6UL},
  {0x1000000000ULL, 1, 0x4cUL},
  {0x2000000000ULL, 1, 0x7UL},
  {0x2000000000ULL, 1, 0x4dUL},
  {0x4000000000ULL, 1, 0x8UL},
  {0x4000000000ULL, 1, 0x47UL},
  {0x10000000000ULL, 1, 0xaUL},
  {0x10000000000ULL, 1, 0x49UL},
  {0x4000000000000ULL, 1, 0xbUL},
  {0x4000000000000ULL, 1, 0xb5UL},
  {0x20000000000ULL, 1, 0x24UL},
  {0x20000000000ULL, 1, 0x4eUL},
  {0x20000000ULL, 1, 0x15UL},
  {0x20000000ULL, 1, 0x37UL},
  {0x20000000000000ULL, 1, 0x16UL},
  {0x20000000000000ULL, 1, 0x4aUL},
  {0x40000000ULL, 1, 0x34UL},
  {0x80000000ULL, 1, 0x35UL},
  {0x800000000000ULL, 1, 0x25UL},
  {0x1000000000000ULL, 1, 0xfUL},
  {0x1000000000000ULL, 1, 0xeUL},
  {0x2000000000000ULL, 1, 0x29UL},
  {0x8000000000000ULL, 1, 0x3bUL},
  {0x8000000000000ULL, 1, 0x57UL},
  {0x10000000000000ULL, 1, 0x3cUL},
  {0x10000000000000ULL, 1, 0x58UL},
};

igi2_g_Config_azGameLanguage Config_azGameLanguage = {
  'E', 'N', 'G', 'L', 'I', 'S', 'H', 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'U', 'S', 'A', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'G', 'E', 'R', 'M', 'A', 'N', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'F', 'R', 'E', 'N', 'C', 'H', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'S', 'P', 'A', 'N', 'I', 'S', 'H', 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'I', 'T', 'A', 'L', 'I', 'A', 'N', 0, 0, 0, 0, 0, 0, 0, 0, 0
};

igi2_g_Config_azGameDifficulty Config_azGameDifficulty = {
  'G', 'D', '_', '1', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'G', 'D', '_', '2', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  'G', 'D', '_', '3', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

igi2_g_GfxOptions_atDefaultOptions GfxOptions_atDefaultOptions = {
  /* Detail 0 */ {
    (enum GfxOptTexDetail_e)0, 1.0f, 1, 0,
    1, 1, 1, 1, (enum WaterQualityLevel_e)1, 0.75f
  },
  /* Detail 1 */ {
    (enum GfxOptTexDetail_e)1, 1.0f, 1, 1,
    1, 1, 0, 1, (enum WaterQualityLevel_e)1, 0.5f
  },
  /* Detail 2 */ {
    (enum GfxOptTexDetail_e)2, 0.75f, 0, 1,
    0, 0, 0, 0, (enum WaterQualityLevel_e)0, 0.25f
  },
  /* Detail 3 */ {
    (enum GfxOptTexDetail_e)0, 1.0f, 1, 0,
    1, 1, 1, 1, (enum WaterQualityLevel_e)1, 0.5f
  },
};

const char *Config_zGameOptionsStart = "GOStart";
const char *Config_zGameOptionsPlayer = "GOPlayer";
const char *Config_zGameOptionsPlayerMissionStats = "GOPlayerMissionStats";
const char *Config_zGameOptionsInputRemapButton = "GOInRemap";
const char *Config_zGameOptionsInputInvertMouse = "GOInMouInv";
const char *Config_zGameOptionsInputMouseSentivity = "GOInMouSens";
const char *Config_zGameOptionsGraphicDisplay = "GOGfxDisp";
const char *Config_zGameOptionsGraphicDevice = "GOGfxDevice";
const char *Config_zGameOptionsGraphicGamma = "GOGfxGamma";
const char *Config_zGameOptionsGameLanguage = "GOGameLang";
const char *Config_zGameOptionsGameDifficultyLevel = "GOGameDiff";
const char *Config_zGameOptionsGameBlood = "GOIsBlood";
const char *Config_zGameOptionsGameIsHideInventory = "GOGameIsHideInventory";
const char *Config_zGameOptionsSoundSpeech = "GOSoundSpeech";
const char *Config_zGameOptionsSoundMusic = "GOSoundMusic";
const char *Config_zGameOptionsSoundFX = "GOSoundFX";
const char *Config_zGameOptions3DProvider = "GO3DSoundProvider";
char *off_6BA0C4 = (char *)"GOSpeakerSetup";
const char *Config_zGameOptionsActiveMission = "GOActiveMission";
const char *Config_zGameOptionsContentControlPW = "GOContentControlPW";
const char *Config_zGameOptionsGraphicCrossHairAlpha = "GOGfxCrossHairAlpha";
const char *Config_zGameOptionsGraphicCrossHairThickness = "GoGfxCrossHairThickness";
const char *Config_zGameOptionsGraphicCrossHairColour = "GoGfxCrossHairColour";
const char *Config_zGameOptionsGraphicForceSoftwareVP = "GOGfxForceSoftwareVP";

igi2_g_File_azAccessMode File_azAccessMode = {
  "r",
  "r+",
  "w",
  "w+",
  NULL
};

igi2_g_File_abAccessMode File_abAccessMode = {
  1,
  3,
  2,
  3,
  0
};
#endif
