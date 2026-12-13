/* Android Direct3D 8 front end (runtime/android_d3d8.c).
 *
 * The renderer logic is adapted from IGI-WEB (MIT License,
 * Copyright (c) 2026 Dhaiwat Pandya; see LICENSE-IGIWEB at the repo root).
 */
#pragma once

struct IDirect3D8;

/* Drop-in replacement for d3d8.dll's Direct3DCreate8 on Android. The game
 * calls it through Direct3D_pfDirect3DCreate8 with D3D_SDK_VERSION (0xDC);
 * the returned object is a real LP64 COM object using this tree's generated
 * vtables. Never returns NULL for a plausible SDK version: every call site
 * dereferences the result without a null check. */
struct IDirect3D8 *Igi2_Direct3DCreate8(unsigned int sdkVersion);
void Igi2_RendererBreadcrumb(const char *stage);
void Igi2_RendererBreadcrumbV3(const char *stage);
void Igi2_RendererBreadcrumbV4(const char *stage);
void Igi2_RendererBreadcrumbV5(const char *stage);
void Igi2_RendererBreadcrumbV6(const char *stage);
void Igi2_RendererBreadcrumbV7(const char *stage);
void Igi2_RendererBreadcrumbV8(const char *stage);
void Igi2_RendererBreadcrumbV9(const char *stage);
void Igi2_RendererBreadcrumbV10(const char *stage);
void Igi2_RendererBreadcrumbV11(const char *stage);
void Igi2_RendererLogV11Font(const char *path, const char *prefix, int width);
void Igi2_RendererLogV11Loading(int mission, int items);
void Igi2_RendererBreadcrumbV12(const char *stage);
void Igi2_RendererLogV12Sprite(const char *path, unsigned int magic, unsigned int word1, unsigned int word4);
void Igi2_RendererLogV12SpriteDone(const char *path, int frames, int textures, int tilemap);
