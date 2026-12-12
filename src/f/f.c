/* f/f.c -- decompiled from the retail exe; do not edit (see overrides/). */
#include "igi2.h"
#if defined(__ANDROID__) || defined(ANDROID)
#include "android_d3d8.h"
#define IGI2_RDR_BC3(stage) Igi2_RendererBreadcrumbV3(stage)
#else
#define IGI2_RDR_BC3(stage) ((void)0)
#endif

// source: f/f.c:33  [anchor-hash]
void __cdecl F_Open()
{
  D_Open();
  E3_Open();
  IGI2_RDR_BC3("F_Open: E3_Open returned");
  SoundSys_Open();
  IGI2_RDR_BC3("F_Open: SoundSys_Open returned");
  SoundDefBase_Open();
  Microphone_Open();
  SoundDefGroup_Open();
  SoundDefSound_Open();
  SoundDefGraph_Open();
  SoundDefTriggerOnce_Open();
  IGI2_RDR_BC3("F_Open: SoundDefTriggerOnce_Open returned");
  Screen_Open();
  IGI2_RDR_BC3("F_Open: Screen_Open returned");
  ViewportQTask_Open();
  IGI2_RDR_BC3("F_Open: ViewportQTask_Open returned");
  FreeCameraQTask_Open();
  IGI2_RDR_BC3("F_Open: FreeCameraQTask_Open returned");
  Resource_Register("LOCAL:debug.fnt", nullptr, DebugText_anFont, 0x507Cu, 3u, nullptr);
  IGI2_RDR_BC3("F_Open: Resource_Register debug.fnt returned");
  FadeOut_Open();
  IGI2_RDR_BC3("F_Open: FadeOut_Open returned");
  ParticleSystem_Open();
  IGI2_RDR_BC3("F_Open: ParticleSystem_Open returned");
  SpriteParticle_eQTaskType = QTask_NewQTaskType("SpriteParticleSystemDynCubeObj", 224, ParticleSystem_eQTaskType, 0, 0);
  SpriteParticle_isInitialised = 1;
  FlashQTask_Open();
  IGI2_RDR_BC3("F_Open: FlashQTask_Open returned");
  Filter_Open();
  IGI2_RDR_BC3("F_Open: Filter_Open returned");
}

// source: f/f.c:67  [layout]
void __cdecl F_Close()
{
  Filter_Close();
  QTask_DeleteQTaskType(FlashQTask_eQTaskType);
  FlashQTask_isInitialised[0] = 0;
  QTask_DeleteQTaskType(SpriteParticle_eQTaskType);
  SpriteParticle_isInitialised = 0;
  QTask_DeleteQTaskType(ParticleSystem_eQTaskType);
  QTask_DeleteQTaskType(FadeOut_eFadeOutStartQTaskType);
  QTask_DeleteQTaskType(FadeOut_eFadeOutEndQTaskType);
  QTask_DeleteQTaskType(FreeCameraQTask_eQTaskType);
  ViewportQTask_Close();
  QTask_DeleteQTaskEventNoContext(Screen_eDrawQTaskEvent);
  Screen_eDrawQTaskEvent = 512;
  QTask_DeleteQTaskType(Screen_eQTaskType);
  Screen_isInitialised = 0;
  QTask_DeleteQTaskType(SoundDefTriggerOnce_eQTaskType);
  SoundDefTriggerOnce_eQTaskType = 512;
  SoundDefTriggerOnce_eCreateQTaskType = 512;
  QTask_DeleteQTaskType(SoundDefGraph_eQTaskType);
  SoundDefGraph_eQTaskType = 512;
  SoundDefGraph_eCreateQTaskType = 512;
  QTask_DeleteQTaskType(SoundDefSound_eQTaskType);
  SoundDefSound_eQTaskType = 512;
  SoundDefSound_eCreateQTaskType = 512;
  QTask_DeleteQTaskType(SoundDefGroup_eQTaskType);
  SoundDefGroup_eQTaskType = 512;
  SoundDefGroup_eCreateQTaskType = 512;
  QTask_DeleteQTaskEvent(Microphone_eTriggerEvent);
  QTask_DeleteQTaskType(Microphone_eQTaskType);
  QTask_DeleteQTaskType(SoundDefBase_eQTaskType);
  SoundSys_Close();
  E3_Close();
  D_Close();
}
