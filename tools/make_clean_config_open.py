code = '''void __cdecl Config_Open()
{
  /* Register 24 GameOptions script variables */
  Symbol_Register(Config_zGameOptionsStart, Config_GameOptionsStart, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsPlayer, Config_GameOptionsPlayer, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsInputRemapButton, Config_GameOptionsInputRemapButton, nullptr, 3, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsInputInvertMouse, Config_GameOptionsInputInvertMouse, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsInputMouseSentivity, Config_GameOptionsInputMouseSensitivity, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGraphicDisplay, Config_GameOptionsGraphicDisplay, nullptr, 3, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGraphicDevice, Config_GameOptionsGraphicDevice, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGraphicGamma, Config_GameOptionsGraphicGamma, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGraphicCrossHairAlpha, Config_GameOptionsGraphicCrossHairAlpha, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGameLanguage, Config_GameOptionsGameLanguage, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGameDifficultyLevel, Config_GameOptionsGameDifficultyLevel, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGameBlood, Config_GameOptionsGameBlood, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGameIsHideInventory, Config_GameOptionsIsHideInventory, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsSoundSpeech, Config_GameOptionsSoundsSpeech, nullptr, 2, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsSoundMusic, Config_GameOptionsSoundsMusic, nullptr, 2, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsSoundFX, Config_GameOptionsSoundsFX, nullptr, 2, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptions3DProvider, Config_GameOptions3DSoundProvider, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(off_6BA0C4, sub_42A160, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsActiveMission, Config_GameOptionsActiveMission, nullptr, 2, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsContentControlPW, Config_GameOptionsContentControlPW, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsPlayerMissionStats, Config_ParsePlayerMissionData, nullptr, 25, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGraphicCrossHairThickness, Config_GameOptionsCrosshairThickness, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGraphicCrossHairColour, Config_GameOptionsCrosshairColour, nullptr, 3, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register(Config_zGameOptionsGraphicForceSoftwareVP, Config_GameOptionsForceSoftwareVertexProcessing, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);

  /* Register configuration script functions */
  Symbol_Register("GOVersion", Config_ParseVersion, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_FillPlayerProfileListBox", Config_FillPlayerProfileListBox, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetActivePlayerProfileIndex", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GetActivePlayerProfileIndexScriptFunction, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SetActivePlayerProfileIndex", Config_SetActivePlayerProfileIndexScriptFunction, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_CreateNewPlayerProfile", Config_CreateNewPlayerProfile, nullptr, 2, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_DeletePlayerProfile", Config_DeletePlayerProfile, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_PlayerGetActiveMission", Config_PlayerGetActiveMission, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetNumberOfPlayerProfiles", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GetNumberOfPlayerProfiles, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_FillDifficultyLevelListBox", Config_FillDifficultyLevelListBox, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetActiveDifficultyLevel", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GetActiveDifficultyLevelScriptFunction, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SetActiveDifficultyLevel", Config_SetActiveDifficultyLevelScriptFunction, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_Fill3DProviderScrollListBox", Config_Fill3DProviderScrollListBox, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetActive3DProvider", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GetActive3DProvider, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SetActive3DProvider", Config_SetActive3DProvider, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_FillSpeakerSetupListBox", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))sub_42A050, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetActiveSpeakerSetup", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))sub_42A500, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SetActiveSpeakerSetup", sub_42A550, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_FillMissionSelectionBox", Config_FillMissionSelectionBox, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_FillMissionPictureBox", Config_FillMissionPictureBox, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_FillMissionTextBox", Config_FillMissionTextBox, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_FillScreenResolutionListBox", Config_FillScreenResolutionListBox, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_FillRenderDeviceListBox", Config_FillRenderDeviceListBox, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_TestFillListBox", Config_TestFillListBox, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetLanguageName", Config_LanguageScriptCB, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetNumberOfLanguages", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GameOptionsInputGetInvertMouse, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GameOptionsInputGetInvertMouse", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GameOptionsInputGetMouseSensitivity, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GameOptionsInputGetMouseSensitivity", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GameOptionsInputGetBloodEnabled, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GameOptionsInputGetBloodEnabled", Config_GameOptionsGraphicsSetThickCrosshair, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GameOptionsGraphicsSetThickCrosshair", Config_GameOptionsGraphicsGetThickCrosshair, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GameOptionsGraphicsGetThickCrosshair", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GameOptionsGfxGetForceSoftwareVertexProcessing, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GameOptionsGfxGetForceSoftwareVertexProcessing", Config_GameOptionsGfxSetForceSoftwareVertexProcessing, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GameOptionsGfxSetForceSoftwareVertexProcessing", Config_GameOptionsInputSetInvertMouse, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GameOptionsInputSetInvertMouse", Config_GameOptionsInputSetMouseSensitivity, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GameOptionsInputSetMouseSensitivity", Config_GameOptionsInputSetBloodEnabled, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GameOptionsInputSetBloodEnabled", Config_GraphicOptionsSetResolution, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsSetResolution", Config_GraphicOptionsSetTransparency, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsSetTransparency", Config_GraphicOptionsSetDevice, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsSetDevice", Config_GraphicOptionsSetGamma, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_FLOAT, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsSetGamma", Config_GraphicOptionsGetResolution, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsGetResolution", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GraphicOptionsGetTransparency, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsGetTransparency", Config_GraphicOptionsGetDevice, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsGetDevice", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GraphicOptionsGetGamma, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsGetGamma", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GraphicOptionsGetCrossHairAlpha, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsGetCrossHairAlpha", Config_GraphicOptionsSetCrossHairAlpha, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsSetCrossHairAlpha", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GraphicOptionsGetCrossHairColourR, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsGetCrossHairColourR", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GraphicOptionsGetCrossHairColourG, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsGetCrossHairColourG", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GraphicOptionsGetCrossHairColourB, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsGetCrossHairColourB", Config_GraphicOptionsSetCrossHairColourR, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsSetCrossHairColourR", Config_GraphicOptionsSetCrossHairColourG, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsSetCrossHairColourG", Config_GraphicOptionsSetCrossHairColourB, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GraphicOptionsSetCrossHairColourB", Config_SoundOptionsSetSoundEffects, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsSetSoundsEffects", Config_SoundOptionsSetSoundEffectsVolume, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsSetSoundsEffectsVolume", Config_SoundOptionsSetMusic, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsSetMusic", Config_SoundOptionsSetMusicVolume, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsSetMusicVolume", Config_SoundOptionsSetSpeech, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsSetSpeech", Config_SoundOptionsSetSpeechVolume, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsSetSpeechVolume", Config_SoundOptionsSetReverseStereo, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsSetReverseStereo", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_SoundOptionsGetSoundEffects, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsGetSoundsEffects", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_SoundOptionsGetSoundEffectsVolume, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsGetSoundsEffectsVolume", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_SoundOptionsGetMusic, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsGetMusic", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_SoundOptionsGetMusicVolume, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsGetMusicVolume", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_SoundOptionsGetSpeech, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsGetSpeech", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_SoundOptionsGetSpeechVolume, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsGetSpeechVolume", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_SoundOptionsGetReverseStereo, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SoundOptionsGetReverseStereo", Config_SetContentControlPassword, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SetContentControlPassword", Config_GetContentControlPassword, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetContentControlPassword", Config_VerifyContentControlPassword, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_VerifyContentControlPassword", Config_IsContentControlPasswordEnabled, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_IsContentControlPasswordEnabled", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_IsGermany, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_IsGermany", Config_ResetGraphicOptions, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_ResetGraphicOptions", Config_GetCrossHairs, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetCrossHairs", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GetActiveCrossHair, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetActiveCrossHair", (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Config_GetRGBA, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_GetRGBA", Config_LoadConfig, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_LoadConfig", Config_SaveConfig, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("Config_SaveConfig", nullptr, nullptr, 1, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  Symbol_Register("DefineGameOptions", nullptr, nullptr, 0, QSCRIPT_SYMBOLCLASS_FUNCTION, QSCRIPT_SYMBOLTYPE_VOID, QSCRIPT_SYMBOLLIFESPAN_INFINITE);

  /* Register input buttons (53 items) */
  for (int i = 0; i < 53; ++i)
  {
    Symbol_Register(
      Config_atInputButton[i].zButton,
      (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Script_ConstInt,
      (void *)(intptr_t)i,
      4,
      QSCRIPT_SYMBOLCLASS_CONSTANT,
      QSCRIPT_SYMBOLTYPE_INT,
      QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  }

  Symbol_Register(
    "QuickSave",
    (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Script_ConstInt,
    (void *)(intptr_t)-1,
    4,
    QSCRIPT_SYMBOLCLASS_CONSTANT,
    QSCRIPT_SYMBOLTYPE_INT,
    QSCRIPT_SYMBOLLIFESPAN_INFINITE);

  /* Register input port devices (3 items) */
  for (int i = 0; i < 3; ++i)
  {
    Symbol_Register(
      Config_atInputPortDevice[i].zInputPortDevice,
      (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Script_ConstInt,
      (void *)(intptr_t)Config_atInputPortDevice[i].eInputPortDevice,
      4,
      QSCRIPT_SYMBOLCLASS_CONSTANT,
      QSCRIPT_SYMBOLTYPE_INT,
      QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  }

  /* Register device sources (113 items) */
  for (int i = 0; i < 113; ++i)
  {
    Symbol_Register(
      Config_atDeviceSource[i].zDeviceSource,
      (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Script_ConstInt,
      (void *)(intptr_t)Config_atDeviceSource[i].nDeviceSource,
      4,
      QSCRIPT_SYMBOLCLASS_CONSTANT,
      QSCRIPT_SYMBOLTYPE_INT,
      QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  }

  /* Register game languages (6 items) */
  for (int i = 0; i < 6; ++i)
  {
    Symbol_Register(
      &Config_azGameLanguage[i * 16],
      (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Script_ConstInt,
      (void *)(intptr_t)i,
      4,
      QSCRIPT_SYMBOLCLASS_CONSTANT,
      QSCRIPT_SYMBOLTYPE_INT,
      QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  }

  /* Register game difficulties (3 items) */
  for (int i = 0; i < 3; ++i)
  {
    Symbol_Register(
      &Config_azGameDifficulty[i * 16],
      (struct Result_s *(__cdecl *)(struct Result_s *, void *, struct ArgList_s *))Script_ConstInt,
      (void *)(intptr_t)i,
      4,
      QSCRIPT_SYMBOLCLASS_CONSTANT,
      QSCRIPT_SYMBOLTYPE_INT,
      QSCRIPT_SYMBOLLIFESPAN_INFINITE);
  }

  /* RenderMode and display devices initialization */
  enum RenderMode_enum eOldMode = RenderMode_eActiveRenderMode;
  RenderMode_aeRenderModeStack[--RenderMode_nSP] = RenderMode_eActiveRenderMode;
  if (Direct3D_eRenderMode != eOldMode)
  {
    eOldMode = Direct3D_eRenderMode;
    RenderMode_eActiveRenderMode = Direct3D_eRenderMode;
  }

  struct DisplayDevice_t atTempDevices[5];
  memset(atTempDevices, 0, sizeof(atTempDevices));
  int nNumDevices = 0;
  struct EnumDisplayDevicesContext_t enumContext;
  enumContext.ptDisplayDevice = atTempDevices;
  enumContext.pnNumDisplayDevices = &nNumDevices;
  enumContext.nMaxDisplayDevices = 5;

  void (__cdecl *pfnEnumDevices)(void *) = RenderMode_tActiveRenderMode.apfRenderModeMethod[Display_eEnumDevicesMethod];
  if (pfnEnumDevices)
  {
    ((void (*)(struct EnumDisplayDevicesContext_t *))pfnEnumDevices)(&enumContext);
    eOldMode = RenderMode_eActiveRenderMode;
  }
  Config_nNumDisplayDevices = nNumDevices;
  if (nNumDevices > 0)
  {
    for (int i = 0; i < nNumDevices && i < 5; ++i)
    {
      qmemcpy(&Config_atDisplayDevice[i].tDisplayDevice, &atTempDevices[i], sizeof(struct DisplayDevice_t));
      Config_atDisplayDevice[i].nNumDisplayModes = 0;
    }
  }

  if (Display_nModes > 0)
  {
    for (int i = 0; i < Display_nModes; ++i)
    {
      if (Display_tActiveMode.eRenderMode == Display_atMode[i].eRenderMode && Config_EnumDisplayModeCB)
        Config_EnumDisplayModeCB(&Display_atMode[i]);
    }
  }

  enum RenderMode_enum eStackMode = RenderMode_aeRenderModeStack[RenderMode_nSP];
  if (eStackMode == -1)
  {
    RenderMode_eActiveRenderMode = -1;
  }
  else
  {
    ++RenderMode_nSP;
    if (eStackMode != eOldMode)
    {
      RenderMode_eActiveRenderMode = eStackMode;
    }
  }

  /* Player profile graphic options defaults */
  Config_tConfig.zContentControlPassword[0] = 0;
  for (int i = 0; i < 16; ++i)
  {
    memset(&Config_tConfig.atPlayerProfile[i], 0, sizeof(struct PlayerProfile_s));
    qmemcpy(&Config_tConfig.atPlayerProfile[i].tGraphicOptions.tGfxOptions, &GfxOptions_atDefaultOptions[3], sizeof(struct GfxOptions_s));
    Config_tConfig.atPlayerProfile[i].tGraphicOptions.vCrossHairThickness = 1.0f;
    Config_tConfig.atPlayerProfile[i].tGraphicOptions.vCrossHairR = 1.0f;
    Config_tConfig.atPlayerProfile[i].tGraphicOptions.vCrossHairG = 0.25f;
    Config_tConfig.atPlayerProfile[i].tGraphicOptions.vCrossHairB = 0.0f;
    Config_tConfig.atPlayerProfile[i].tGraphicOptions.tGfxOptions.isStencilShadows = true;
    Config_tConfig.atPlayerProfile[i].tGraphicOptions.tGfxOptions.isTextureCompression = true;
    Config_tConfig.atPlayerProfile[i].tGraphicOptions.tGfxOptions.isHighQualityForests = true;
    Config_tConfig.atPlayerProfile[i].tGraphicOptions.tGfxOptions.isWindOnForests = false;
    Config_tConfig.atPlayerProfile[i].tGraphicOptions.tGfxOptions.eWaterQualityLevel = WATERRENDER_QUALITY_NORMAL;
    Config_tConfig.atPlayerProfile[i].tGraphicOptions.tGfxOptions.vTerrainDetail = 0.0f;
  }
}
'''

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/igi2-decomp/tools/clean_config_open.c', 'w') as f:
    f.write(code)

print("Wrote tools/clean_config_open.c")
