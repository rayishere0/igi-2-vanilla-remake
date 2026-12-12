/* DirectX 8 and Miles Sound System stub functions for Windows build without DX8 SDK.
   These provide linker-resolvable symbols so the exe builds; actual D3D8/audio
   implementation comes from the abstraction layer stubs. */

#include "igi2.h"
#include "mss_api.h"

/* ===== Miles Sound System (mss32.dll) stubs — match mss_api.h prototypes exactly ===== */

/* Driver API */
int __stdcall AIL_startup(void) { return 0; }
void __stdcall AIL_shutdown(void) {}
char *__stdcall AIL_set_redist_directory(const char *dir) { (void)dir; return NULL; }
HDIGDRIVER __stdcall AIL_open_digital_driver(unsigned int frequency, int bits, int channels, unsigned int flags) { (void)frequency; (void)bits; (void)channels; (void)flags; return NULL; }
int __stdcall AIL_enumerate_3D_providers(void *next, void *dest, char **name) { (void)next; (void)dest; (void)name; return 0; }
int __stdcall AIL_open_3D_provider(void *lib) { (void)lib; return 0; }
void __stdcall AIL_close_3D_provider(void *lib) { (void)lib; }
void __stdcall AIL_set_3D_speaker_type(HPROVIDER lib, int speaker_type) { (void)lib; (void)speaker_type; }

/* Stream API */
HSTREAM __stdcall AIL_open_stream(HDIGDRIVER dig, const char *filename, int stream_mem) { (void)dig; (void)filename; (void)stream_mem; return NULL; }
void __stdcall AIL_close_stream(HSTREAM stream) { (void)stream; }
void __stdcall AIL_start_stream(HSTREAM stream) { (void)stream; }
void __stdcall AIL_pause_stream(HSTREAM stream, int onoff) { (void)stream; (void)onoff; }
void __stdcall AIL_set_stream_loop_count(HSTREAM stream, int count) { (void)stream; (void)count; }
void __stdcall AIL_set_stream_volume_pan(HSTREAM stream, MSS_F32BITS volume, MSS_F32BITS pan) { (void)stream; (void)volume; (void)pan; }
int __stdcall AIL_stream_status(HSTREAM stream) { (void)stream; return 0; }

/* Sample API */
HSAMPLE __stdcall AIL_allocate_sample_handle(HDIGDRIVER dig) { (void)dig; return NULL; }
void __stdcall AIL_release_sample_handle(HSAMPLE S) { (void)S; }
void __stdcall AIL_release_3D_sample_handle(H3DSAMPLE S) { (void)S; }
void __stdcall AIL_init_sample(HSAMPLE S) { (void)S; }
int __stdcall AIL_set_named_sample_file(HSAMPLE S, const char *file_type_suffix, const void *file_image, int file_size, int block) { (void)S; (void)file_type_suffix; (void)file_image; (void)file_size; (void)block; return 0; }
void __stdcall AIL_set_sample_address(HSAMPLE S, const void *start, unsigned int len) { (void)S; (void)start; (void)len; }
void __stdcall AIL_set_sample_type(HSAMPLE S, int format, unsigned int flags) { (void)S; (void)format; (void)flags; }
void __stdcall AIL_set_sample_playback_rate(HSAMPLE S, int playback_rate) { (void)S; (void)playback_rate; }
void __stdcall AIL_set_sample_loop_count(HSAMPLE S, int loop_count) { (void)S; (void)loop_count; }
void __stdcall AIL_set_sample_ms_position(HSAMPLE S, int milliseconds) { (void)S; (void)milliseconds; }
void __stdcall AIL_sample_ms_position(HSAMPLE S, int *total_milliseconds, int *current_milliseconds) { (void)S; (void)total_milliseconds; (void)current_milliseconds; }
void __stdcall AIL_set_sample_volume_pan(HSAMPLE S, MSS_F32BITS volume, MSS_F32BITS pan) { (void)S; (void)volume; (void)pan; }
unsigned int __stdcall AIL_sample_status(HSAMPLE S) { (void)S; return 0; }
void __stdcall AIL_stop_sample(HSAMPLE S) { (void)S; }
void __stdcall AIL_resume_sample(HSAMPLE S) { (void)S; }

/* 3D sample API */
H3DSAMPLE __stdcall AIL_allocate_3D_sample_handle(HPROVIDER lib) { (void)lib; return NULL; }
int __stdcall AIL_set_3D_sample_info(H3DSAMPLE S, const AILSOUNDINFO *info) { (void)S; (void)info; return 0; }
void __stdcall AIL_set_3D_sample_offset(H3DSAMPLE S, unsigned int offset) { (void)S; (void)offset; }
unsigned int __stdcall AIL_3D_sample_offset(H3DSAMPLE S) { (void)S; return 0; }
void __stdcall AIL_set_3D_sample_loop_count(H3DSAMPLE S, unsigned int loops) { (void)S; (void)loops; }
void __stdcall AIL_set_3D_sample_distances(H3DSAMPLE S, MSS_F32BITS max_dist, MSS_F32BITS min_dist) { (void)S; (void)max_dist; (void)min_dist; }
void __stdcall AIL_set_3D_sample_volume(H3DSAMPLE S, MSS_F32BITS volume) { (void)S; (void)volume; }
void __stdcall AIL_set_3D_sample_playback_rate(H3DSAMPLE S, int playback_rate) { (void)S; (void)playback_rate; }
void __stdcall AIL_set_3D_sample_occlusion(H3DSAMPLE S, MSS_F32BITS occlusion) { (void)S; (void)occlusion; }
void __stdcall AIL_set_3D_position(void *obj, int X, int Y, int Z) { (void)obj; (void)X; (void)Y; (void)Z; }
void __stdcall AIL_set_3D_velocity(void *obj, int dX, int dY, int dZ, int magnitude) { (void)obj; (void)dX; (void)dY; (void)dZ; (void)magnitude; }
unsigned int __stdcall AIL_3D_sample_status(H3DSAMPLE S) { (void)S; return 0; }
void __stdcall AIL_end_3D_sample(H3DSAMPLE S) { (void)S; }
void __stdcall AIL_stop_3D_sample(H3DSAMPLE S) { (void)S; }
void __stdcall AIL_resume_3D_sample(H3DSAMPLE S) { (void)S; }

/* ===== DirectX 8 D3DX stubs — signatures match decorated names @XX (bytes) ===== */
/* @XX = total bytes of parameters (4 bytes per pointer/param on x86) */

int __stdcall D3DXMatrixLookAtLH(void *out, void *eye, void *at, void *up) { (void)out; (void)eye; (void)at; (void)up; return 0; }
int __stdcall D3DXMatrixMultiply(void *out, void *a, void *b) { (void)out; (void)a; (void)b; return 0; }
int __stdcall D3DXMatrixTranspose(void *out, void *a) { (void)out; (void)a; return 0; }
int __stdcall D3DXMatrixInverse(void *out, void *det, void *m) { (void)out; (void)det; (void)m; return 0; }
int __stdcall D3DXVec4Transform(void *out, void *v, void *m) { (void)out; (void)v; (void)m; return 0; }

/* D3DXCreateTextureFromFileInMemoryEx@56 - 14 params */
int __stdcall D3DXCreateTextureFromFileInMemoryEx(void *device, const void *src, unsigned int size, unsigned int width, unsigned int height, unsigned int levels, unsigned int usage, D3DFORMAT format, D3DPOOL pool, DWORD filter, DWORD mipFilter, D3DCOLOR colorKey, D3DXIMAGE_INFO *info, void *palette, void **texture) { (void)device; (void)src; (void)size; (void)width; (void)height; (void)levels; (void)usage; (void)format; (void)pool; (void)filter; (void)mipFilter; (void)colorKey; (void)info; (void)palette; (void)texture; return 0; }

/* D3DXCreateCubeTextureFromFileInMemoryEx@52 - 13 params */
int __stdcall D3DXCreateCubeTextureFromFileInMemoryEx(void *device, const void *src, unsigned int size, unsigned int size2, unsigned int levels, unsigned int usage, D3DFORMAT format, D3DPOOL pool, DWORD filter, DWORD mipFilter, D3DCOLOR colorKey, D3DXIMAGE_INFO *info, void *palette, void **texture) { (void)device; (void)src; (void)size; (void)size2; (void)levels; (void)usage; (void)format; (void)pool; (void)filter; (void)mipFilter; (void)colorKey; (void)info; (void)palette; (void)texture; return 0; }

/* D3DXCreateTextureFromFileExA@56 / ExW@56 - 14 params */
int __stdcall D3DXCreateTextureFromFileExA(void *device, const char *filename, unsigned int width, unsigned int height, unsigned int levels, unsigned int usage, D3DFORMAT format, D3DPOOL pool, DWORD filter, DWORD mipFilter, D3DCOLOR colorKey, D3DXIMAGE_INFO *info, void *palette, void **texture) { (void)device; (void)filename; (void)width; (void)height; (void)levels; (void)usage; (void)format; (void)pool; (void)filter; (void)mipFilter; (void)colorKey; (void)info; (void)palette; (void)texture; return 0; }
int __stdcall D3DXCreateTextureFromFileExW(void *device, const wchar_t *filename, unsigned int width, unsigned int height, unsigned int levels, unsigned int usage, D3DFORMAT format, D3DPOOL pool, DWORD filter, DWORD mipFilter, D3DCOLOR colorKey, D3DXIMAGE_INFO *info, void *palette, void **texture) { (void)device; (void)filename; (void)width; (void)height; (void)levels; (void)usage; (void)format; (void)pool; (void)filter; (void)mipFilter; (void)colorKey; (void)info; (void)palette; (void)texture; return 0; }

/* D3DXCreateTextureFromResourceExA@60 / ExW@60 - 15 params */
int __stdcall D3DXCreateTextureFromResourceExA(void *device, void *res, const char *name, unsigned int width, unsigned int height, unsigned int levels, unsigned int usage, D3DFORMAT format, D3DPOOL pool, DWORD filter, DWORD mipFilter, D3DCOLOR colorKey, D3DXIMAGE_INFO *info, void *palette, void **texture) { (void)device; (void)res; (void)name; (void)width; (void)height; (void)levels; (void)usage; (void)format; (void)pool; (void)filter; (void)mipFilter; (void)colorKey; (void)info; (void)palette; (void)texture; return 0; }
int __stdcall D3DXCreateTextureFromResourceExW(void *device, void *res, const wchar_t *name, unsigned int width, unsigned int height, unsigned int levels, unsigned int usage, D3DFORMAT format, D3DPOOL pool, DWORD filter, DWORD mipFilter, D3DCOLOR colorKey, D3DXIMAGE_INFO *info, void *palette, void **texture) { (void)device; (void)res; (void)name; (void)width; (void)height; (void)levels; (void)usage; (void)format; (void)pool; (void)filter; (void)mipFilter; (void)colorKey; (void)info; (void)palette; (void)texture; return 0; }

/* D3DXCreateCubeTextureFromFileExA@52 / ExW@52 - 13 params */
int __stdcall D3DXCreateCubeTextureFromFileExA(void *device, const char *filename, unsigned int size, unsigned int levels, unsigned int usage, D3DFORMAT format, D3DPOOL pool, DWORD filter, DWORD mipFilter, D3DCOLOR colorKey, D3DXIMAGE_INFO *info, void **texture, void *unused) { (void)device; (void)filename; (void)size; (void)levels; (void)usage; (void)format; (void)pool; (void)filter; (void)mipFilter; (void)colorKey; (void)info; (void)texture; (void)unused; return 0; }
int __stdcall D3DXCreateCubeTextureFromFileExW(void *device, const wchar_t *filename, unsigned int size, unsigned int levels, unsigned int usage, D3DFORMAT format, D3DPOOL pool, DWORD filter, DWORD mipFilter, D3DCOLOR colorKey, D3DXIMAGE_INFO *info, void **texture, void *unused) { (void)device; (void)filename; (void)size; (void)levels; (void)usage; (void)format; (void)pool; (void)filter; (void)mipFilter; (void)colorKey; (void)info; (void)texture; (void)unused; return 0; }

/* D3DXAssembleShader@24 - 6 params */
int __stdcall D3DXAssembleShader(void *src, unsigned int size, void *defs, void *include, unsigned int flags, void **compiled) { (void)src; (void)size; (void)defs; (void)include; (void)flags; (void)compiled; return 0; }

/* D3DXGetErrorStringA - no decor, 3 params */
const char *__stdcall D3DXGetErrorStringA(HRESULT hr, char *buffer, int bufferSize) { (void)hr; (void)buffer; (void)bufferSize; return ""; }

/* D3DXCreateFontIndirect@12 - 3 params */
void *__stdcall D3DXCreateFontIndirect(void *device, const void *desc, void *unused) { (void)device; (void)desc; (void)unused; return NULL; }

/* D3DXCreateSprite@8 - 2 params */
void *__stdcall D3DXCreateSprite(void *device, void *unused) { (void)device; (void)unused; return NULL; }

/* D3DXLoadVolumeFromVolume@32 - 8 params */
void __stdcall D3DXLoadVolumeFromVolume(void *dest, void *destPal, void *destRect, void *src, void *srcPal, void *srcRect, DWORD filter, D3DCOLOR colorKey) { (void)dest; (void)destPal; (void)destRect; (void)src; (void)srcPal; (void)srcRect; (void)filter; (void)colorKey; }

/* D3DXFilterTexture@16 - 4 params */
void __stdcall D3DXFilterTexture(void *texture, void *palette, DWORD filter, int levels) { (void)texture; (void)palette; (void)filter; (void)levels; }

/* D3DXLoadSurfaceFromFileInMemory@36 - 9 params */
void __stdcall D3DXLoadSurfaceFromFileInMemory(void *dest, void *destPal, void *destRect, const void *src, unsigned int size, void *palette, DWORD filter, D3DCOLOR colorKey, void *info) { (void)dest; (void)destPal; (void)destRect; (void)src; (void)size; (void)palette; (void)filter; (void)colorKey; (void)info; }

/* D3DXLoadSurfaceFromMemory@40 - 10 params */
void __stdcall D3DXLoadSurfaceFromMemory(void *dest, void *destPal, void *destRect, const void *src, unsigned int size, void *palette, DWORD filter, D3DCOLOR colorKey, void *info, int format) { (void)dest; (void)destPal; (void)destRect; (void)src; (void)size; (void)palette; (void)filter; (void)colorKey; (void)info; (void)format; }

/* D3DXLoadVolumeFromMemory@44 - 11 params */
void __stdcall D3DXLoadVolumeFromMemory(void *dest, void *destPal, void *destBox, const void *src, unsigned int size, void *srcBox, void *palette, DWORD filter, D3DCOLOR colorKey, void *info, int format) { (void)dest; (void)destPal; (void)destBox; (void)src; (void)size; (void)srcBox; (void)palette; (void)filter; (void)colorKey; (void)info; (void)format; }

/* D3DXCheckTextureRequirements@28 - 7 params */
void __stdcall D3DXCheckTextureRequirements(void *device, unsigned int *width, unsigned int *height, unsigned int *levels, unsigned int *usage, D3DFORMAT *format, D3DPOOL *pool) { (void)device; (void)width; (void)height; (void)levels; (void)usage; (void)format; (void)pool; }

/* D3DXCheckCubeTextureRequirements@24 - 6 params */
void __stdcall D3DXCheckCubeTextureRequirements(void *device, unsigned int *size, unsigned int *levels, unsigned int *usage, D3DFORMAT *format, D3DPOOL *pool) { (void)device; (void)size; (void)levels; (void)usage; (void)format; (void)pool; }

/* D3DXCheckVolumeTextureRequirements@32 - 8 params */
void __stdcall D3DXCheckVolumeTextureRequirements(void *device, unsigned int *width, unsigned int *height, unsigned int *depth, unsigned int *levels, unsigned int *usage, D3DFORMAT *format, D3DPOOL *pool) { (void)device; (void)width; (void)height; (void)depth; (void)levels; (void)usage; (void)format; (void)pool; }

/* D3DXCreateTexture@32 - 8 params (hint says @28 = 7 params) */
void *__stdcall D3DXCreateTexture(void *device, unsigned int width, unsigned int height, unsigned int levels, unsigned int usage, D3DFORMAT format, D3DPOOL pool) { (void)device; (void)width; (void)height; (void)levels; (void)usage; (void)format; (void)pool; return NULL; }

/* D3DXLoadSurfaceFromFileInMemory@36 - 9 params */
void __stdcall D3DXLoadSurfaceFromFileInMemory(void *dest, void *destPal, void *destRect, const void *src, unsigned int size, void *palette, DWORD filter, D3DCOLOR colorKey, void *info) { (void)dest; (void)destPal; (void)destRect; (void)src; (void)size; (void)palette; (void)filter; (void)colorKey; (void)info; }

/* IGI2_asset_path definition */
const char *IGI2_asset_path = "";