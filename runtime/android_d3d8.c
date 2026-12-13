/* Android Direct3D 8 front end: LP64 COM objects behind the game's own
 * Direct3D_pfDirect3DCreate8 pointer, a CPU recorder, and the minimum D3DX
 * the game calls. Drawing is replayed into the swapchain by
 * android_d3d8_wgpu.c; see android_d3d8_internal.h for why a frame is
 * recorded whole (retail presents at the start of the next frame).
 *
 * Adapted from IGI-WEB host/d3d8.c, host/render_rec.c and host/texconv.c:
 * the state shape and raw D3D state numbering, documented D3D8 defaults,
 * FVF layout, primitive expansion, sampler keys, clear quads, texture
 * conversion and the odd-handle shader scheme are its logic. Its 32-bit
 * guest COM dispatch is not: vtables here are this tree's generated LP64
 * structs filled with designated initialisers, objects are host allocations
 * whose first word is the vtable, and state reference-counts what it holds
 * (a stale host pointer would be a use-after-free where the guest version
 * merely failed a marker check).
 *
 * Deliberate gaps, all logged and counted rather than faked: vertex-shader
 * draws (our D3DXAssembleShader stores retail source text; there is no
 * vs.1.1 assembler here, so terrain/water shader draws are skipped), pixel
 * shaders (the game never creates one), render-target drawing (CPU clears
 * and CPU-written textures work, GPU draws into a target do not), cube
 * sampling, stencil test/ops, fog, texture transforms, state blocks,
 * patches, volume textures, swap chains, MSAA, gamma, and GPU readback
 * (GetFrontBuffer returns the CPU clear colour).
 *
 * MIT License
 * Copyright (c) 2026 Dhaiwat Pandya
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "igi2.h"

#if defined(__ANDROID__) || defined(ANDROID)

#include <android/log.h>
#include <math.h>
#include "android_d3d8.h"
#include "android_d3d8_internal.h"
#include "wgpu_backend.h"

/* The generated CopyRects slot names struct tagPOINT, which no header in
 * this tree defines (platform_types.h calls it _POINT). */
struct tagPOINT { int32_t x; int32_t y; };

#define LOG_TAG "IGI2-D3D8"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)

#define HR_OK 0
#define HR_NOTIMPL ((int32_t)0x80004001u)
#define HR_INVALIDCALL ((int32_t)0x8876086Cu)
#define HR_NOTAVAILABLE ((int32_t)0x8876086Au)
#define HR_OUTOFMEMORY ((int32_t)0x8007000Eu)

void Igi2_RendererBreadcrumb(const char *stage) {
    LOGI("IGI2_RENDERER_V2 %s", stage ? stage : "(null)");
}
void Igi2_RendererBreadcrumbV3(const char *stage) {
    LOGI("IGI2_RENDERER_V3 %s", stage ? stage : "(null)");
}
void Igi2_RendererBreadcrumbV4(const char *stage) {
    LOGI("IGI2_RENDERER_V4 %s", stage ? stage : "(null)");
}
void Igi2_RendererBreadcrumbV5(const char *stage) {
    LOGI("IGI2_RENDERER_V5 %s", stage ? stage : "(null)");
}
void Igi2_RendererBreadcrumbV6(const char *stage) {
    LOGI("IGI2_RENDERER_V6 %s", stage ? stage : "(null)");
}
void Igi2_RendererBreadcrumbV7(const char *stage) {
    LOGI("IGI2_RENDERER_V7 %s", stage ? stage : "(null)");
}
void Igi2_RendererBreadcrumbV8(const char *stage) {
    LOGI("IGI2_RENDERER_V8 %s", stage ? stage : "(null)");
}
void Igi2_RendererBreadcrumbV9(const char *stage) {
    LOGI("IGI2_RENDERER_V9 %s", stage ? stage : "(null)");
}
void Igi2_RendererBreadcrumbV10(const char *stage) {
    LOGI("IGI2_RENDERER_V10 %s", stage ? stage : "(null)");
}
void Igi2_RendererBreadcrumbV11(const char *stage) {
    LOGI("IGI2_RENDERER_V11 %s", stage ? stage : "(null)");
}
void Igi2_RendererLogV11Font(const char *path, const char *prefix, int width) {
    LOGI("IGI2_RENDERER_V11 load font width=%d prefix=\"%.16s\" path=\"%.96s\"",
         width, prefix ? prefix : "(null)", path ? path : "(null)");
}
void Igi2_RendererLogV11Loading(int mission, int items) {
    LOGI("IGI2_RENDERER_V11 LoadingScreen_New mission=%d items=%d", mission, items);
}
void Igi2_RendererBreadcrumbV12(const char *stage) {
    LOGI("IGI2_RENDERER_V12 %s", stage ? stage : "(null)");
}
void Igi2_RendererLogV12Sprite(const char *path, unsigned int magic, unsigned int word1, unsigned int word4) {
    /* Format words only: ILFF/FONT versus LOOP and its version. */
    LOGI("IGI2_RENDERER_V12 QSprite_Load path=\"%.96s\" magic=%08x word1=%u word4=%08x",
         path ? path : "(null)", magic, word1, word4);
}
void Igi2_RendererLogV12SpriteDone(const char *path, int frames, int textures, int tilemap) {
    LOGI("IGI2_RENDERER_V12 QSprite_Load returned path=\"%.96s\" frames=%d textures=%d tilemap=%d",
         path ? path : "(null)", frames, textures, tilemap);
}
void Igi2_RendererLogV13Container(const char *path, unsigned int file_size,
                                  unsigned int size, unsigned int alignment,
                                  unsigned int next_offset) {
    LOGI("IGI2_RENDERER_V13 ILFF path=\"%.96s\" file_size=%u container_size=%u alignment=%u next=%u",
         path ? path : "(null)", file_size, size, alignment, next_offset);
}
void Igi2_RendererLogV13Chunk(const char *path, int index, unsigned int id,
                              unsigned int offset, unsigned int data_size,
                              unsigned int alignment, unsigned int next_offset) {
    char name[5];
    for (int i = 0; i < 4; i++) {
        unsigned int c = (id >> (i * 8)) & 0xffu;
        name[i] = (c >= 32u && c < 127u) ? (char)c : '?';
    }
    name[4] = 0;
    LOGI("IGI2_RENDERER_V13 chunk path=\"%.96s\" index=%d id=%s (%08x) offset=%u data_size=%u alignment=%u next=%u",
         path ? path : "(null)", index, name, id, offset, data_size, alignment, next_offset);
}
void Igi2_RendererLogV13ChunkWalkStop(const char *path, int chunks, const char *reason) {
    LOGI("IGI2_RENDERER_V13 chunk walk path=\"%.96s\" chunks=%d stop=%s",
         path ? path : "(null)", chunks, reason ? reason : "(null)");
}
void Igi2_RendererLogV13Font(const char *path, int fnth, int fnth_data,
                             int tran, int tran_data, int trn2, int trn2_data,
                             int anmf, int anmf_data, int textures) {
    LOGI("IGI2_RENDERER_V13 FONT path=\"%.96s\" FNTH=%d/%d TRAN=%d/%d TRN2=%d/%d ANMF=%d/%d textures=%d",
         path ? path : "(null)", fnth, fnth_data, tran, tran_data,
         trn2, trn2_data, anmf, anmf_data, textures);
}
void Igi2_RendererLogV13Map(const char *path, const char *chunk,
                            unsigned int glyphs, unsigned int entries,
                            unsigned int mapped) {
    LOGI("IGI2_RENDERER_V13 character map path=\"%.96s\" chunk=%s glyphs=%u entries=%u mapped=%u",
         path ? path : "(null)", chunk ? chunk : "(null)", glyphs, entries, mapped);
}
static void log_once(const char *what) {
    /* Small fixed table: stub logs must be loud once, not per frame. */
    static const char *seen[64];
    static int n;
    for (int i = 0; i < n; i++) if (seen[i] == what) return;
    if (n < 64) seen[n++] = what;
    LOGW("IGI2_RENDERER_V1 stubbed: %s", what);
}

/* ------------------------------------------------------------------ objects */

typedef struct RdrDev RdrDev;
typedef struct RdrTex RdrTex;
typedef struct RdrSurf RdrSurf;
typedef struct RdrBuf RdrBuf;

/* Every object starts { vtable, refs }, so AddRef is generic. */
typedef struct { void *lpVtbl; int32_t refs; } RdrObj;
static uint32_t obj_addref(void *o) { return o ? (uint32_t)++((RdrObj *)o)->refs : 0; }

struct RdrSurf {
    void *lpVtbl; int32_t refs;
    RdrDev *dev;                 /* weak: the device allocation is never freed */
    uint32_t format, w, h, pitch, usage, pool;
    uint8_t *mem; int own_mem;
    RdrTex *container;           /* held by reference when set */
    uint32_t face, level;
    int is_rt, is_depth;
};

struct RdrTex {
    void *lpVtbl; int32_t refs;
    RdrDev *dev;
    int cube;
    uint32_t format, usage, pool, w, h, levels, faces;
    uint8_t *mem[6][14];
    uint32_t pitch[14], lw[14], lh[14], size[14];
    RdrSurf *surfaces[6][14];    /* weak cache; a surface clears its slot on free */
    uint32_t version, sent_version, gpu_id, lod, priority;
};

struct RdrBuf {
    void *lpVtbl; int32_t refs;
    RdrDev *dev;
    int index;
    uint32_t size, usage, pool, fvf_or_format, priority;
    uint8_t *mem;
};

typedef struct {
    int used, pixel;
    uint32_t *decl; size_t decl_n;
    uint32_t *code; size_t code_n;   /* token stream, when one was handed over */
    char *source;                    /* retail shader source, the usual case here */
} RdrShader;

struct RdrDev {
    void *lpVtbl; int32_t refs;
    void *d3d;                   /* weak, never freed */
    int dead;
    uint32_t width, height, backbuffer_format, depth_format, behavior;
    struct HWND__ *hwnd;
    RdrSurf *backbuffer, *depth; /* held by reference */
    /* State, raw D3D numbering throughout (rs[7] is ZENABLE and so on). */
    uint32_t rs[256], tss[8][32];
    float transform[512][16];
    struct _D3DVIEWPORT8 viewport;
    struct _D3DMATERIAL8 material;
    struct _D3DLIGHT8 lights[16]; int light_enabled[16], light_set[16];
    float clip_planes[6][4];
    struct _D3DCLIPSTATUS8 clip_status;
    struct _D3DGAMMARAMP gamma;
    RdrTex *texture[8];          /* all state pointers below are held by reference */
    RdrBuf *stream_vb[16]; uint32_t stream_stride[16];
    RdrBuf *ib; uint32_t base_vertex;
    RdrSurf *render_target, *depth_stencil;
    uint32_t vs, ps;             /* vs: FVF, or an odd shader handle */
    float vs_const[96][4], ps_const[32][4];
    uint32_t palette_current;
    int in_scene;
    /* The frame being recorded. */
    Igi2Draw *draws; uint32_t ndraws, capdraws;
    uint32_t clear_flags, clear_color, clear_stencil; float clear_z;
    /* Proof counters, logged under IGI2_RENDERER_V1. */
    uint64_t n_clear, n_draw, n_draw_shader_skipped, n_draw_rt_skipped,
             n_draw_invalid, n_present, n_present_ok;
};

static uint32_t g_next_gpu_id = 1;
static RdrShader g_shaders[1024];
static uint8_t g_palettes[16][1024];   /* 256 RGBA entries each */
static int g_palette_set[16];
static uint64_t g_n_devices;

static RdrShader *shader_get(uint32_t handle) {
    if (!(handle & 1) || handle < 0x10001u) return NULL;
    uint32_t i = (handle - 0x10001u) / 2;
    return i < 1024 && g_shaders[i].used ? &g_shaders[i] : NULL;
}

/* ------------------------------------------------------------------ formats */

static int format_is_dxt(uint32_t f) {
    return f == (uint32_t)D3DFMT_DXT1 || f == (uint32_t)D3DFMT_DXT2 || f == (uint32_t)D3DFMT_DXT3 ||
           f == (uint32_t)D3DFMT_DXT4 || f == (uint32_t)D3DFMT_DXT5;
}
static uint32_t format_bpp(uint32_t f) {
    switch (f) {
    case D3DFMT_A8R8G8B8: case D3DFMT_X8R8G8B8: case D3DFMT_A2B10G10R10:
    case D3DFMT_G16R16: case D3DFMT_D24S8: case D3DFMT_D24X8: case D3DFMT_D24X4S4:
    case D3DFMT_D32: case D3DFMT_INDEX32: case D3DFMT_X8L8V8U8: case D3DFMT_Q8W8V8U8:
    case D3DFMT_V16U16: return 32;
    case D3DFMT_R8G8B8: return 24;
    case D3DFMT_R5G6B5: case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5: case D3DFMT_A4R4G4B4:
    case D3DFMT_X4R4G4B4: case D3DFMT_A8P8: case D3DFMT_A8L8: case D3DFMT_V8U8:
    case D3DFMT_L6V5U5: case D3DFMT_D16: case D3DFMT_D16_LOCKABLE: case D3DFMT_D15S1:
    case D3DFMT_INDEX16: return 16;
    case D3DFMT_A8: case D3DFMT_P8: case D3DFMT_L8: case D3DFMT_A4L4:
    case D3DFMT_R3G3B2: case D3DFMT_A8R3G3B2: return 8;
    default: return format_is_dxt(f) ? 0 : 32;
    }
}
static uint32_t level_pitch(uint32_t fmt, uint32_t w) {
    if (format_is_dxt(fmt)) return ((w + 3) / 4) * (fmt == (uint32_t)D3DFMT_DXT1 ? 8 : 16);
    return (w * format_bpp(fmt) / 8 + 3) & ~3u;
}
static uint32_t level_rows(uint32_t fmt, uint32_t h) { return format_is_dxt(fmt) ? (h + 3) / 4 : h; }

/* Texture conversion, adapted from IGI-WEB host/texconv.c. */
static void rgb565(uint16_t v, uint8_t *o) {
    o[0] = (uint8_t)(((v >> 11) & 31) * 255 / 31);
    o[1] = (uint8_t)(((v >> 5) & 63) * 255 / 63);
    o[2] = (uint8_t)((v & 31) * 255 / 31);
}
static void decode_dxt_block(const uint8_t *b, uint32_t fmt, uint8_t out[16][4]) {
    const uint8_t *cb = fmt == (uint32_t)D3DFMT_DXT1 ? b : b + 8;
    uint16_t c0 = (uint16_t)(cb[0] | cb[1] << 8), c1 = (uint16_t)(cb[2] | cb[3] << 8);
    uint8_t pal[4][4];
    rgb565(c0, pal[0]); rgb565(c1, pal[1]);
    pal[0][3] = pal[1][3] = 255;
    if (c0 > c1 || fmt != (uint32_t)D3DFMT_DXT1) {
        for (int k = 0; k < 3; k++) {
            pal[2][k] = (uint8_t)((2 * pal[0][k] + pal[1][k]) / 3);
            pal[3][k] = (uint8_t)((pal[0][k] + 2 * pal[1][k]) / 3);
        }
        pal[2][3] = pal[3][3] = 255;
    } else {
        for (int k = 0; k < 3; k++) pal[2][k] = (uint8_t)((pal[0][k] + pal[1][k]) / 2);
        pal[2][3] = 255;
        pal[3][0] = pal[3][1] = pal[3][2] = pal[3][3] = 0;
    }
    uint32_t idx = (uint32_t)cb[4] | (uint32_t)cb[5] << 8 | (uint32_t)cb[6] << 16 | (uint32_t)cb[7] << 24;
    for (int i = 0; i < 16; i++) memcpy(out[i], pal[(idx >> (2 * i)) & 3], 4);
    if (fmt == (uint32_t)D3DFMT_DXT2 || fmt == (uint32_t)D3DFMT_DXT3) {
        for (int i = 0; i < 16; i++) out[i][3] = (uint8_t)(((b[i / 2] >> (4 * (i & 1))) & 15) * 17);
    } else if (fmt == (uint32_t)D3DFMT_DXT4 || fmt == (uint32_t)D3DFMT_DXT5) {
        uint8_t a0 = b[0], a1 = b[1], ap[8];
        ap[0] = a0; ap[1] = a1;
        if (a0 > a1) for (int i = 1; i < 7; i++) ap[i + 1] = (uint8_t)(((7 - i) * a0 + i * a1) / 7);
        else { for (int i = 1; i < 5; i++) ap[i + 1] = (uint8_t)(((5 - i) * a0 + i * a1) / 5); ap[6] = 0; ap[7] = 255; }
        uint64_t bits = 0;
        for (int i = 0; i < 6; i++) bits |= (uint64_t)b[2 + i] << (8 * i);
        for (int i = 0; i < 16; i++) out[i][3] = ap[(bits >> (3 * i)) & 7];
    }
}
/* src: level data with `pitch` bytes per row (per block row for DXT); dst: w*h*4 RGBA8.
 * palette: 256 RGBA entries for P8 (may be NULL). Returns 0 for unsupported formats. */
static int texture_to_rgba8(uint32_t fmt, const uint8_t *src, uint32_t pitch, uint32_t w, uint32_t h,
                            uint8_t *dst, const uint8_t *palette) {
    if (!src) return 0;
    if (format_is_dxt(fmt)) {
        uint32_t bs = fmt == (uint32_t)D3DFMT_DXT1 ? 8 : 16;
        uint8_t blk[16][4];
        for (uint32_t by = 0; by < (h + 3) / 4; by++)
            for (uint32_t bx = 0; bx < (w + 3) / 4; bx++) {
                decode_dxt_block(src + (size_t)by * pitch + (size_t)bx * bs, fmt, blk);
                for (uint32_t y = 0; y < 4; y++)
                    for (uint32_t x = 0; x < 4; x++) {
                        uint32_t px = bx * 4 + x, py = by * 4 + y;
                        if (px < w && py < h) memcpy(dst + 4 * ((size_t)py * w + px), blk[y * 4 + x], 4);
                    }
            }
        return 1;
    }
    for (uint32_t y = 0; y < h; y++) {
        const uint8_t *s = src + (size_t)y * pitch;
        uint8_t *o = dst + (size_t)4 * y * w;
        for (uint32_t x = 0; x < w; x++, o += 4) {
            switch (fmt) {
            case D3DFMT_A8R8G8B8: o[0] = s[4*x+2]; o[1] = s[4*x+1]; o[2] = s[4*x]; o[3] = s[4*x+3]; break;
            case D3DFMT_X8R8G8B8: o[0] = s[4*x+2]; o[1] = s[4*x+1]; o[2] = s[4*x]; o[3] = 255; break;
            case D3DFMT_R8G8B8: o[0] = s[3*x+2]; o[1] = s[3*x+1]; o[2] = s[3*x]; o[3] = 255; break;
            case D3DFMT_R5G6B5: rgb565((uint16_t)(s[2*x] | s[2*x+1] << 8), o); o[3] = 255; break;
            case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5: {
                uint16_t v = (uint16_t)(s[2*x] | s[2*x+1] << 8);
                o[0] = (uint8_t)(((v >> 10) & 31) * 255 / 31); o[1] = (uint8_t)(((v >> 5) & 31) * 255 / 31);
                o[2] = (uint8_t)((v & 31) * 255 / 31);
                o[3] = fmt == (uint32_t)D3DFMT_A1R5G5B5 ? ((v >> 15) ? 255 : 0) : 255;
                break;
            }
            case D3DFMT_A4R4G4B4: case D3DFMT_X4R4G4B4: {
                uint16_t v = (uint16_t)(s[2*x] | s[2*x+1] << 8);
                o[0] = (uint8_t)(((v >> 8) & 15) * 17); o[1] = (uint8_t)(((v >> 4) & 15) * 17);
                o[2] = (uint8_t)((v & 15) * 17);
                o[3] = fmt == (uint32_t)D3DFMT_A4R4G4B4 ? (uint8_t)((v >> 12) * 17) : 255;
                break;
            }
            case D3DFMT_A8: o[0] = o[1] = o[2] = 255; o[3] = s[x]; break;
            case D3DFMT_L8: o[0] = o[1] = o[2] = s[x]; o[3] = 255; break;
            case D3DFMT_A8L8: o[0] = o[1] = o[2] = s[2*x]; o[3] = s[2*x+1]; break;
            case D3DFMT_P8:
                if (palette) memcpy(o, palette + 4 * s[x], 4);
                else { o[0] = o[1] = o[2] = s[x]; o[3] = 255; }
                break;
            default: return 0;
            }
        }
    }
    return 1;
}
/* RGBA8 (tight) into a CPU surface/level, nearest-scaled, honouring pitch.
 * Only the formats the game creates; anything else is left alone. */
static void rgba8_to_surface(const uint8_t *rgba, uint32_t sw, uint32_t sh,
                             uint8_t *dst, uint32_t fmt, uint32_t pitch, uint32_t dw, uint32_t dh) {
    if (!rgba || !dst || !sw || !sh || format_is_dxt(fmt)) return;
    for (uint32_t y = 0; y < dh; y++) {
        const uint8_t *s = rgba + (size_t)(sh == dh ? y : y * sh / dh) * sw * 4;
        uint8_t *o = dst + (size_t)y * pitch;
        for (uint32_t x = 0; x < dw; x++) {
            const uint8_t *p = s + (size_t)(sw == dw ? x : x * sw / dw) * 4;
            uint16_t v;
            switch (fmt) {
            case D3DFMT_A8R8G8B8: o[4*x] = p[2]; o[4*x+1] = p[1]; o[4*x+2] = p[0]; o[4*x+3] = p[3]; break;
            case D3DFMT_X8R8G8B8: o[4*x] = p[2]; o[4*x+1] = p[1]; o[4*x+2] = p[0]; o[4*x+3] = 255; break;
            case D3DFMT_R8G8B8: o[3*x] = p[2]; o[3*x+1] = p[1]; o[3*x+2] = p[0]; break;
            case D3DFMT_R5G6B5:
                v = (uint16_t)(((p[0] >> 3) << 11) | ((p[1] >> 2) << 5) | (p[2] >> 3));
                memcpy(o + 2*x, &v, 2); break;
            case D3DFMT_A1R5G5B5: case D3DFMT_X1R5G5B5:
                v = (uint16_t)((p[3] >= 128 ? 0x8000 : 0) | ((p[0] >> 3) << 10) | ((p[1] >> 3) << 5) | (p[2] >> 3));
                memcpy(o + 2*x, &v, 2); break;
            case D3DFMT_A4R4G4B4: case D3DFMT_X4R4G4B4:
                v = (uint16_t)(((p[3] >> 4) << 12) | ((p[0] >> 4) << 8) | ((p[1] >> 4) << 4) | (p[2] >> 4));
                memcpy(o + 2*x, &v, 2); break;
            case D3DFMT_A8: o[x] = p[3]; break;
            case D3DFMT_L8: o[x] = p[0]; break;
            default: return;
            }
        }
    }
}

/* ------------------------------------------------------------------ resources */

static struct IDirect3DTexture8Vtbl g_tex_vtbl;
static struct IDirect3DCubeTexture8Vtbl g_cube_vtbl;
static struct IDirect3DSurface8Vtbl g_surf_vtbl;
static struct IDirect3DVertexBuffer8Vtbl g_vb_vtbl;
static struct IDirect3DIndexBuffer8Vtbl g_ib_vtbl;
static struct IDirect3DDevice8Vtbl g_dev_vtbl;
static struct IDirect3D8Vtbl g_d3d_vtbl;

static uint32_t tex_release(RdrTex *t);
static uint32_t surf_release(RdrSurf *s);
static uint32_t buf_release(RdrBuf *b);

static RdrSurf *surf_new(RdrDev *dev, uint32_t fmt, uint32_t w, uint32_t h, uint32_t usage,
                         uint32_t pool, int is_rt, int is_depth) {
    RdrSurf *s = calloc(1, sizeof *s);
    if (!s) return NULL;
    s->lpVtbl = &g_surf_vtbl; s->refs = 1; s->dev = dev;
    s->format = fmt; s->w = w ? w : 1; s->h = h ? h : 1;
    s->pitch = level_pitch(fmt, s->w); s->usage = usage; s->pool = pool;
    s->is_rt = is_rt; s->is_depth = is_depth;
    s->mem = calloc(1, (size_t)s->pitch * level_rows(fmt, s->h) + 16);
    s->own_mem = 1;
    return s;
}
static uint32_t surf_release(RdrSurf *s) {
    if (!s) return 0;
    if (--s->refs > 0) return (uint32_t)s->refs;
    if (s->container) {
        if (s->container->surfaces[s->face][s->level] == s)
            s->container->surfaces[s->face][s->level] = NULL;
        tex_release(s->container);
    }
    if (s->own_mem) free(s->mem);
    free(s);
    return 0;
}
static void surf_desc(const RdrSurf *s, struct _D3DSURFACE_DESC *d) {
    memset(d, 0, sizeof *d);
    d->Format = (enum _D3DFORMAT)s->format;
    d->Type = D3DRTYPE_SURFACE;
    d->Usage = s->usage; d->Pool = (enum _D3DPOOL)s->pool;
    d->Size = s->pitch * level_rows(s->format, s->h);
    d->Width = s->w; d->Height = s->h;
}
static void surf_touch(RdrSurf *s) { if (s && s->container) s->container->version++; }

static RdrTex *tex_new(RdrDev *dev, int cube, uint32_t w, uint32_t h, uint32_t levels,
                       uint32_t usage, uint32_t fmt, uint32_t pool) {
    if (!w) w = 1;
    if (!h) h = cube ? w : 1;
    uint32_t full = 1;
    for (uint32_t a = w, b = h; (a > 1 || b > 1) && full < 14; full++) { a = a > 1 ? a / 2 : 1; b = b > 1 ? b / 2 : 1; }
    if (!levels || levels > full) levels = full;   /* wgpu rejects a chain past 1x1 */
    RdrTex *t = calloc(1, sizeof *t);
    if (!t) return NULL;
    t->lpVtbl = cube ? (void *)&g_cube_vtbl : (void *)&g_tex_vtbl;
    t->refs = 1; t->dev = dev; t->cube = cube;
    t->format = fmt; t->usage = usage; t->pool = pool;
    t->w = w; t->h = h; t->levels = levels; t->faces = cube ? 6 : 1;
    t->gpu_id = g_next_gpu_id++;
    t->sent_version = 0xFFFFFFFFu;   /* first use always uploads */
    for (uint32_t l = 0; l < levels; l++) {
        t->lw[l] = w >> l ? w >> l : 1;
        t->lh[l] = h >> l ? h >> l : 1;
        t->pitch[l] = level_pitch(fmt, t->lw[l]);
        t->size[l] = t->pitch[l] * level_rows(fmt, t->lh[l]);
        for (uint32_t f = 0; f < t->faces; f++)
            t->mem[f][l] = calloc(1, (size_t)t->size[l] + 16);
    }
    return t;
}
static uint32_t tex_release(RdrTex *t) {
    if (!t) return 0;
    if (--t->refs > 0) return (uint32_t)t->refs;
    /* Level surfaces hold a reference on the container, so none can outlive it. */
    igi2_gpu_destroy_texture(t->gpu_id);
    for (int f = 0; f < 6; f++) for (int l = 0; l < 14; l++) free(t->mem[f][l]);
    free(t);
    return 0;
}
static RdrSurf *tex_surface(RdrTex *t, uint32_t face, uint32_t level) {
    if (face >= t->faces || level >= t->levels) return NULL;
    RdrSurf *s = t->surfaces[face][level];
    if (!s) {
        s = calloc(1, sizeof *s);
        if (!s) return NULL;
        s->lpVtbl = &g_surf_vtbl; s->dev = t->dev;
        s->format = t->format; s->w = t->lw[level]; s->h = t->lh[level];
        s->pitch = t->pitch[level]; s->usage = t->usage; s->pool = t->pool;
        s->mem = t->mem[face][level]; s->own_mem = 0;
        s->container = t; s->face = face; s->level = level;
        s->is_rt = (t->usage & 1) != 0; s->is_depth = (t->usage & 2) != 0;
        obj_addref(t);
        t->surfaces[face][level] = s;
    }
    obj_addref(s);
    return s;
}
static RdrBuf *buf_new(RdrDev *dev, int index, uint32_t size, uint32_t usage, uint32_t fvf_or_format,
                       uint32_t pool) {
    RdrBuf *b = calloc(1, sizeof *b);
    if (!b) return NULL;
    b->lpVtbl = index ? (void *)&g_ib_vtbl : (void *)&g_vb_vtbl;
    b->refs = 1; b->dev = dev; b->index = index;
    b->size = size; b->usage = usage; b->pool = pool; b->fvf_or_format = fvf_or_format;
    b->mem = calloc(1, size ? size : 1);
    return b;
}
static uint32_t buf_release(RdrBuf *b) {
    if (!b) return 0;
    if (--b->refs > 0) return (uint32_t)b->refs;
    free(b->mem); free(b);
    return 0;
}

/* COM boilerplate shared by the resource interfaces. QueryInterface ignores
 * the IID and returns the same object (IGI-WEB's policy; the game never
 * calls it on D3D objects). Private data is accepted, not stored. */
#define RDR_RESOURCE_COMMON(P, IFACE, OBJ, RELEASE)                                                     \
static int32_t P##_QueryInterface(struct IFACE *o, const struct _GUID * const iid, void **out) {      \
    (void)iid; if (!out) return HR_INVALIDCALL; *out = o; obj_addref(o); return HR_OK; }               \
static uint32_t P##_AddRef(struct IFACE *o) { return obj_addref(o); }                                   \
static uint32_t P##_Release(struct IFACE *o) { return RELEASE((OBJ *)o); }                              \
static int32_t P##_GetDevice(struct IFACE *o, struct IDirect3DDevice8 **out) {                         \
    if (!out) return HR_INVALIDCALL; *out = (struct IDirect3DDevice8 *)((OBJ *)o)->dev;                 \
    obj_addref(*out); return HR_OK; }                                                                   \
static int32_t P##_SetPrivateData(struct IFACE *o, const struct _GUID * const g, const void *d,        \
                                  uint32_t n, uint32_t f) { (void)o;(void)g;(void)d;(void)n;(void)f;     \
    log_once("private data is not stored"); return HR_OK; }                                             \
static int32_t P##_GetPrivateData(struct IFACE *o, const struct _GUID * const g, void *d, uint32_t *n){\
    (void)o;(void)g;(void)d;(void)n; return HR_NOTAVAILABLE; }                                          \
static int32_t P##_FreePrivateData(struct IFACE *o, const struct _GUID * const g) {                     \
    (void)o;(void)g; return HR_OK; }

RDR_RESOURCE_COMMON(tex, IDirect3DTexture8, RdrTex, tex_release)
RDR_RESOURCE_COMMON(cube, IDirect3DCubeTexture8, RdrTex, tex_release)
RDR_RESOURCE_COMMON(surf, IDirect3DSurface8, RdrSurf, surf_release)
RDR_RESOURCE_COMMON(vb, IDirect3DVertexBuffer8, RdrBuf, buf_release)
RDR_RESOURCE_COMMON(ib, IDirect3DIndexBuffer8, RdrBuf, buf_release)

static int32_t lock_rect_common(uint8_t *mem, uint32_t fmt, uint32_t pitch,
                                struct _D3DLOCKED_RECT *out, const struct tagRECT *r) {
    if (!out || !mem) return HR_INVALIDCALL;
    out->Pitch = (int)pitch;
    out->pBits = mem;
    if (r && !format_is_dxt(fmt))
        out->pBits = mem + (size_t)r->top * pitch + (size_t)r->left * format_bpp(fmt) / 8;
    return HR_OK;
}
static int32_t tex_level_desc(RdrTex *t, unsigned int level, struct _D3DSURFACE_DESC *d) {
    if (!d || level >= t->levels) return HR_INVALIDCALL;
    memset(d, 0, sizeof *d);
    d->Format = (enum _D3DFORMAT)t->format;
    d->Type = t->cube ? D3DRTYPE_CUBETEXTURE : D3DRTYPE_TEXTURE;
    d->Usage = t->usage; d->Pool = (enum _D3DPOOL)t->pool;
    d->Size = t->size[level]; d->Width = t->lw[level]; d->Height = t->lh[level];
    return HR_OK;
}

#define RDR_TEX_COMMON(P, IFACE)                                                                        \
static uint32_t P##_SetPriority(struct IFACE *o, uint32_t p) { RdrTex *t = (RdrTex *)o;                 \
    uint32_t old = t->priority; t->priority = p; return old; }                                         \
static uint32_t P##_GetPriority(struct IFACE *o) { return ((RdrTex *)o)->priority; }                   \
static void P##_PreLoad(struct IFACE *o) { (void)o; }                                                   \
static uint32_t P##_SetLOD(struct IFACE *o, uint32_t l) { RdrTex *t = (RdrTex *)o;                      \
    uint32_t old = t->lod; t->lod = l; return old; }                                                   \
static uint32_t P##_GetLOD(struct IFACE *o) { return ((RdrTex *)o)->lod; }                              \
static uint32_t P##_GetLevelCount(struct IFACE *o) { return ((RdrTex *)o)->levels; }                    \
static int32_t P##_GetLevelDesc(struct IFACE *o, unsigned int l, struct _D3DSURFACE_DESC *d) {         \
    return tex_level_desc((RdrTex *)o, l, d); }
RDR_TEX_COMMON(tex, IDirect3DTexture8)
RDR_TEX_COMMON(cube, IDirect3DCubeTexture8)

static enum _D3DRESOURCETYPE tex_GetType(struct IDirect3DTexture8 *o) { (void)o; return D3DRTYPE_TEXTURE; }
static enum _D3DRESOURCETYPE cube_GetType(struct IDirect3DCubeTexture8 *o) { (void)o; return D3DRTYPE_CUBETEXTURE; }
static int32_t tex_GetSurfaceLevel(struct IDirect3DTexture8 *o, unsigned int l, struct IDirect3DSurface8 **out) {
    RdrSurf *s = tex_surface((RdrTex *)o, 0, l);
    if (!out || !s) return HR_INVALIDCALL;
    *out = (struct IDirect3DSurface8 *)s; return HR_OK;
}
static int32_t tex_LockRect(struct IDirect3DTexture8 *o, unsigned int l, struct _D3DLOCKED_RECT *out,
                            const struct tagRECT *r, uint32_t f) {
    RdrTex *t = (RdrTex *)o; (void)f;
    return l < t->levels ? lock_rect_common(t->mem[0][l], t->format, t->pitch[l], out, r) : HR_INVALIDCALL;
}
static int32_t tex_UnlockRect(struct IDirect3DTexture8 *o, unsigned int l) {
    (void)l; ((RdrTex *)o)->version++; return HR_OK;
}
static int32_t tex_AddDirtyRect(struct IDirect3DTexture8 *o, const struct tagRECT *r) {
    (void)r; ((RdrTex *)o)->version++; return HR_OK;
}
static int32_t cube_GetCubeMapSurface(struct IDirect3DCubeTexture8 *o, enum _D3DCUBEMAP_FACES face,
                                      unsigned int l, struct IDirect3DSurface8 **out) {
    RdrSurf *s = tex_surface((RdrTex *)o, (uint32_t)face, l);
    if (!out || !s) return HR_INVALIDCALL;
    *out = (struct IDirect3DSurface8 *)s; return HR_OK;
}
static int32_t cube_LockRect(struct IDirect3DCubeTexture8 *o, enum _D3DCUBEMAP_FACES face, unsigned int l,
                             struct _D3DLOCKED_RECT *out, const struct tagRECT *r, uint32_t f) {
    RdrTex *t = (RdrTex *)o; (void)f;
    return (uint32_t)face < t->faces && l < t->levels
        ? lock_rect_common(t->mem[face][l], t->format, t->pitch[l], out, r) : HR_INVALIDCALL;
}
static int32_t cube_UnlockRect(struct IDirect3DCubeTexture8 *o, enum _D3DCUBEMAP_FACES face, unsigned int l) {
    (void)face; (void)l; ((RdrTex *)o)->version++; return HR_OK;
}
static int32_t cube_AddDirtyRect(struct IDirect3DCubeTexture8 *o, enum _D3DCUBEMAP_FACES face,
                                 const struct tagRECT *r) {
    (void)face; (void)r; ((RdrTex *)o)->version++; return HR_OK;
}

static int32_t surf_GetContainer(struct IDirect3DSurface8 *o, const struct _GUID * const g, void **out) {
    RdrSurf *s = (RdrSurf *)o; (void)g;
    if (!out) return HR_INVALIDCALL;
    *out = s->container; obj_addref(s->container);
    return s->container ? HR_OK : HR_NOTAVAILABLE;
}
static int32_t surf_GetDesc(struct IDirect3DSurface8 *o, struct _D3DSURFACE_DESC *d) {
    if (!d) return HR_INVALIDCALL;
    surf_desc((RdrSurf *)o, d); return HR_OK;
}
static int32_t surf_LockRect(struct IDirect3DSurface8 *o, struct _D3DLOCKED_RECT *out,
                             const struct tagRECT *r, uint32_t f) {
    RdrSurf *s = (RdrSurf *)o; (void)f;
    if (s->is_rt && !s->container) log_once("locking a render target returns CPU contents, no GPU readback");
    return lock_rect_common(s->mem, s->format, s->pitch, out, r);
}
static int32_t surf_UnlockRect(struct IDirect3DSurface8 *o) { surf_touch((RdrSurf *)o); return HR_OK; }

static int32_t buf_lock(RdrBuf *b, unsigned int off, unsigned int size, unsigned char **out) {
    /* CPU storage, so DISCARD/NOOVERWRITE need no rotation: recorded draws
     * already copied the vertices they used. Bounds are checked, unlike a
     * blind port of the guest version. */
    if (!out || !b->mem || off > b->size || (size && size > b->size - off)) return HR_INVALIDCALL;
    *out = b->mem + off;
    return HR_OK;
}
#define RDR_BUF_COMMON(P, IFACE, TYPE)                                                                  \
static uint32_t P##_SetPriority(struct IFACE *o, uint32_t p) { RdrBuf *b = (RdrBuf *)o;                 \
    uint32_t old = b->priority; b->priority = p; return old; }                                         \
static uint32_t P##_GetPriority(struct IFACE *o) { return ((RdrBuf *)o)->priority; }                   \
static void P##_PreLoad(struct IFACE *o) { (void)o; }                                                   \
static enum _D3DRESOURCETYPE P##_GetType(struct IFACE *o) { (void)o; return TYPE; }                     \
static int32_t P##_Lock(struct IFACE *o, unsigned int off, unsigned int size, unsigned char **out,     \
                        uint32_t f) { (void)f; return buf_lock((RdrBuf *)o, off, size, out); }          \
static int32_t P##_Unlock(struct IFACE *o) { (void)o; return HR_OK; }
RDR_BUF_COMMON(vb, IDirect3DVertexBuffer8, D3DRTYPE_VERTEXBUFFER)
RDR_BUF_COMMON(ib, IDirect3DIndexBuffer8, D3DRTYPE_INDEXBUFFER)

static int32_t vb_GetDesc(struct IDirect3DVertexBuffer8 *o, struct _D3DVERTEXBUFFER_DESC *d) {
    RdrBuf *b = (RdrBuf *)o;
    if (!d) return HR_INVALIDCALL;
    memset(d, 0, sizeof *d);
    d->Format = D3DFMT_VERTEXDATA; d->Type = D3DRTYPE_VERTEXBUFFER;
    d->Usage = b->usage; d->Pool = (enum _D3DPOOL)b->pool; d->Size = b->size; d->FVF = b->fvf_or_format;
    return HR_OK;
}
static int32_t ib_GetDesc(struct IDirect3DIndexBuffer8 *o, struct _D3DINDEXBUFFER_DESC *d) {
    RdrBuf *b = (RdrBuf *)o;
    if (!d) return HR_INVALIDCALL;
    memset(d, 0, sizeof *d);
    d->Format = (enum _D3DFORMAT)b->fvf_or_format; d->Type = D3DRTYPE_INDEXBUFFER;
    d->Usage = b->usage; d->Pool = (enum _D3DPOOL)b->pool; d->Size = b->size;
    return HR_OK;
}

static struct IDirect3DTexture8Vtbl g_tex_vtbl = {
    .QueryInterface = tex_QueryInterface, .AddRef = tex_AddRef, .Release = tex_Release,
    .GetDevice = tex_GetDevice, .SetPrivateData = tex_SetPrivateData,
    .GetPrivateData = tex_GetPrivateData, .FreePrivateData = tex_FreePrivateData,
    .SetPriority = tex_SetPriority, .GetPriority = tex_GetPriority, .PreLoad = tex_PreLoad,
    .GetType = tex_GetType, .SetLOD = tex_SetLOD, .GetLOD = tex_GetLOD,
    .GetLevelCount = tex_GetLevelCount, .GetLevelDesc = tex_GetLevelDesc,
    .GetSurfaceLevel = tex_GetSurfaceLevel, .LockRect = tex_LockRect,
    .UnlockRect = tex_UnlockRect, .AddDirtyRect = tex_AddDirtyRect,
};
static struct IDirect3DCubeTexture8Vtbl g_cube_vtbl = {
    .QueryInterface = cube_QueryInterface, .AddRef = cube_AddRef, .Release = cube_Release,
    .GetDevice = cube_GetDevice, .SetPrivateData = cube_SetPrivateData,
    .GetPrivateData = cube_GetPrivateData, .FreePrivateData = cube_FreePrivateData,
    .SetPriority = cube_SetPriority, .GetPriority = cube_GetPriority, .PreLoad = cube_PreLoad,
    .GetType = cube_GetType, .SetLOD = cube_SetLOD, .GetLOD = cube_GetLOD,
    .GetLevelCount = cube_GetLevelCount, .GetLevelDesc = cube_GetLevelDesc,
    .GetCubeMapSurface = cube_GetCubeMapSurface, .LockRect = cube_LockRect,
    .UnlockRect = cube_UnlockRect, .AddDirtyRect = cube_AddDirtyRect,
};
static struct IDirect3DSurface8Vtbl g_surf_vtbl = {
    .QueryInterface = surf_QueryInterface, .AddRef = surf_AddRef, .Release = surf_Release,
    .GetDevice = surf_GetDevice, .SetPrivateData = surf_SetPrivateData,
    .GetPrivateData = surf_GetPrivateData, .FreePrivateData = surf_FreePrivateData,
    .GetContainer = surf_GetContainer, .GetDesc = surf_GetDesc,
    .LockRect = surf_LockRect, .UnlockRect = surf_UnlockRect,
};
static struct IDirect3DVertexBuffer8Vtbl g_vb_vtbl = {
    .QueryInterface = vb_QueryInterface, .AddRef = vb_AddRef, .Release = vb_Release,
    .GetDevice = vb_GetDevice, .SetPrivateData = vb_SetPrivateData,
    .GetPrivateData = vb_GetPrivateData, .FreePrivateData = vb_FreePrivateData,
    .SetPriority = vb_SetPriority, .GetPriority = vb_GetPriority, .PreLoad = vb_PreLoad,
    .GetType = vb_GetType, .Lock = vb_Lock, .Unlock = vb_Unlock, .GetDesc = vb_GetDesc,
};
static struct IDirect3DIndexBuffer8Vtbl g_ib_vtbl = {
    .QueryInterface = ib_QueryInterface, .AddRef = ib_AddRef, .Release = ib_Release,
    .GetDevice = ib_GetDevice, .SetPrivateData = ib_SetPrivateData,
    .GetPrivateData = ib_GetPrivateData, .FreePrivateData = ib_FreePrivateData,
    .SetPriority = ib_SetPriority, .GetPriority = ib_GetPriority, .PreLoad = ib_PreLoad,
    .GetType = ib_GetType, .Lock = ib_Lock, .Unlock = ib_Unlock, .GetDesc = ib_GetDesc,
};

/* ------------------------------------------------------------------ recorder */

typedef struct { uint32_t stride, pos_type, has_normal, has_psize, has_diffuse, has_specular, ntex,
                 off_normal, off_diffuse, off_specular, off_tex[8], tex_floats[8]; } FvfLayout;

static void fvf_layout(uint32_t fvf, FvfLayout *L) {
    memset(L, 0, sizeof *L);
    uint32_t off = 0;
    L->pos_type = fvf & 0xE;
    switch (L->pos_type) {
    case 0x2: off = 12; break;              /* XYZ */
    case 0x4: off = 16; break;              /* XYZRHW */
    case 0x6: off = 16; break; case 0x8: off = 20; break; case 0xA: off = 24; break;
    case 0xC: off = 28; break; case 0xE: off = 32; break;   /* XYZB1-5: weights ignored */
    }
    if (fvf & 0x10) { L->has_normal = 1; L->off_normal = off; off += 12; }
    if (fvf & 0x20) { L->has_psize = 1; off += 4; }
    if (fvf & 0x40) { L->has_diffuse = 1; L->off_diffuse = off; off += 4; }
    if (fvf & 0x80) { L->has_specular = 1; L->off_specular = off; off += 4; }
    L->ntex = (fvf >> 8) & 0xF;
    for (uint32_t i = 0; i < L->ntex && i < 8; i++) {
        L->off_tex[i] = off;
        uint32_t f = (fvf >> (16 + 2 * i)) & 3;
        L->tex_floats[i] = f == 0 ? 2 : f == 1 ? 3 : f == 2 ? 4 : 1;
        off += L->tex_floats[i] * 4;
    }
    L->stride = off;
}

static void unpack_color(uint32_t c, float *o) {
    o[0] = ((c >> 16) & 255) / 255.f; o[1] = ((c >> 8) & 255) / 255.f;
    o[2] = (c & 255) / 255.f; o[3] = ((c >> 24) & 255) / 255.f;
}
static uint32_t pack_color(const float *f) {
    uint32_t b[4];
    for (int i = 0; i < 4; i++) {
        float v = f[i] < 0 ? 0 : f[i] > 1 ? 1 : f[i];
        b[i] = (uint32_t)(v * 255.f + 0.5f);
    }
    return b[2] | b[1] << 8 | b[0] << 16 | b[3] << 24;
}
static void mat_mul(const float *a, const float *b, float *r) {
    float t[16];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            float s = 0;
            for (int k = 0; k < 4; k++) s += a[i * 4 + k] * b[k * 4 + j];
            t[i * 4 + j] = s;
        }
    memcpy(r, t, sizeof t);
}

/* Fixed-function lighting for vertices with normals: ambient + emissive +
 * enabled directional/point/spot diffuse, material sources honoured.
 * Specular lighting is not computed (a vertex specular colour passes
 * through); IGI-WEB does no dynamic lighting at all. */
static void light_vertex(RdrDev *d, const float *pos, const float *normal,
                         uint32_t vdiffuse, uint32_t vspecular, const FvfLayout *L, Igi2CVert *o) {
    const float *world = d->transform[256];
    float wp[3], wn[3];
    for (int j = 0; j < 3; j++) {
        wp[j] = pos[0] * world[j] + pos[1] * world[4 + j] + pos[2] * world[8 + j] + world[12 + j];
        wn[j] = normal[0] * world[j] + normal[1] * world[4 + j] + normal[2] * world[8 + j];
    }
    float nl = sqrtf(wn[0]*wn[0] + wn[1]*wn[1] + wn[2]*wn[2]);
    if (nl > 0) { wn[0] /= nl; wn[1] /= nl; wn[2] /= nl; }
    float c1[4], c2[4];
    unpack_color(L->has_diffuse ? vdiffuse : 0xFFFFFFFFu, c1);
    unpack_color(L->has_specular ? vspecular : 0, c2);
    const float *mat[4] = { &d->material.Diffuse.r, &d->material.Ambient.r,
                            &d->material.Specular.r, &d->material.Emissive.r };
    /* sources: 145 diffuse, 147 ambient, 148 emissive; 0 material, 1 colour1, 2 colour2 */
    const float *src[3];
    uint32_t rs_src[3] = { d->rs[145], d->rs[147], d->rs[148] };
    int mat_idx[3] = { 0, 1, 3 };
    for (int i = 0; i < 3; i++)
        src[i] = !d->rs[141] || rs_src[i] == 0 ? mat[mat_idx[i]]
               : rs_src[i] == 2 && L->has_specular ? c2
               : L->has_diffuse ? c1 : mat[mat_idx[i]];
    float amb[4], out[4];
    unpack_color(d->rs[139], amb);
    for (int i = 0; i < 3; i++) out[i] = src[2][i] + amb[i] * src[1][i];
    out[3] = src[0][3];
    for (int i = 0; i < 16; i++) {
        if (!d->light_enabled[i] || !d->light_set[i]) continue;
        const struct _D3DLIGHT8 *li = &d->lights[i];
        float dir[3], atten = 1.f;
        if (li->Type == 3) {          /* D3DLIGHT_DIRECTIONAL */
            dir[0] = -li->Direction.x; dir[1] = -li->Direction.y; dir[2] = -li->Direction.z;
        } else {                      /* point / spot: spot cone not applied */
            dir[0] = li->Position.x - wp[0]; dir[1] = li->Position.y - wp[1]; dir[2] = li->Position.z - wp[2];
            float dist = sqrtf(dir[0]*dir[0] + dir[1]*dir[1] + dir[2]*dir[2]);
            if (li->Range > 0 && dist > li->Range) continue;
            float den = li->Attenuation0 + li->Attenuation1 * dist + li->Attenuation2 * dist * dist;
            atten = den > 0 ? 1.f / den : 1.f;
            if (dist > 0) { dir[0] /= dist; dir[1] /= dist; dir[2] /= dist; }
        }
        float dl = sqrtf(dir[0]*dir[0] + dir[1]*dir[1] + dir[2]*dir[2]);
        if (dl > 0) { dir[0] /= dl; dir[1] /= dl; dir[2] /= dl; }
        float ndl = wn[0]*dir[0] + wn[1]*dir[1] + wn[2]*dir[2];
        const float *lc = &li->Diffuse.r, *la = &li->Ambient.r;
        for (int k = 0; k < 3; k++)
            out[k] += atten * (la[k] * src[1][k] + (ndl > 0 ? ndl * lc[k] * src[0][k] : 0));
    }
    o->diffuse = pack_color(out);
}

static void convert_vertex(RdrDev *d, const uint8_t *v, const FvfLayout *L, Igi2CVert *o) {
    float f[4] = { 0, 0, 0, 1 };
    memcpy(f, v, L->pos_type == 0x4 ? 16 : 12);
    o->x = f[0]; o->y = f[1]; o->z = f[2]; o->w = L->pos_type == 0x4 ? f[3] : 1.f;
    o->diffuse = 0xFFFFFFFFu; o->specular = 0;
    if (L->has_diffuse) memcpy(&o->diffuse, v + L->off_diffuse, 4);
    if (L->has_specular) memcpy(&o->specular, v + L->off_specular, 4);
    memset(o->tc, 0, sizeof o->tc);
    for (uint32_t t = 0; t < 4; t++) {
        o->tc[t][3] = 1.f;
        if (t < L->ntex) memcpy(o->tc[t], v + L->off_tex[t], L->tex_floats[t] * 4);
    }
    if (d->rs[137] && L->has_normal && L->pos_type != 0x4) {
        float n[3];
        memcpy(n, v + L->off_normal, 12);
        light_vertex(d, f, n, o->diffuse, o->specular, L, o);
    }
}

static uint32_t sampler_key(const uint32_t *tss) {
    uint32_t mag = tss[16] >= 2, min = tss[17] >= 2, mip = tss[18];
    return mag | min << 1 | (mip & 3) << 2 | (tss[13] & 7) << 4 | (tss[14] & 7) << 7;
}

static void sync_texture(RdrDev *d, RdrTex *t) {
    if (t->sent_version == t->version || t->cube) return;
    size_t total = 0;
    for (uint32_t l = 0; l < t->levels; l++) total += (size_t)t->lw[l] * t->lh[l] * 4;
    uint8_t *rgba = malloc(total ? total : 4);
    if (!rgba) return;
    const uint8_t *pal = d->palette_current < 16 && g_palette_set[d->palette_current]
                       ? g_palettes[d->palette_current] : NULL;
    uint8_t *out = rgba;
    for (uint32_t l = 0; l < t->levels; l++) {
        if (!texture_to_rgba8(t->format, t->mem[0][l], t->pitch[l], t->lw[l], t->lh[l], out, pal)) {
            log_once("unsupported texture format uploads as white");
            memset(out, 255, (size_t)t->lw[l] * t->lh[l] * 4);
        }
        out += (size_t)t->lw[l] * t->lh[l] * 4;
    }
    if (igi2_gpu_upload_texture(t->gpu_id, t->levels, t->lw, t->lh, rgba))
        t->sent_version = t->version;   /* stays dirty while wgpu is unavailable */
    free(rgba);
}

static Igi2Draw *frame_add_draw(RdrDev *d, uint32_t nverts) {
    if (d->ndraws == d->capdraws) {
        uint32_t cap = d->capdraws ? d->capdraws * 2 : 256;
        Igi2Draw *p = realloc(d->draws, (size_t)cap * sizeof *p);
        if (!p) return NULL;
        d->draws = p; d->capdraws = cap;
    }
    Igi2Draw *c = &d->draws[d->ndraws];
    memset(c, 0, sizeof *c);
    c->verts = calloc(nverts ? nverts : 1, sizeof(Igi2CVert));
    if (!c->verts) return NULL;
    c->nverts = nverts;
    d->ndraws++;
    return c;
}
static void frame_discard(RdrDev *d) {
    for (uint32_t i = 0; i < d->ndraws; i++) free(d->draws[i].verts);
    d->ndraws = 0; d->clear_flags = 0; d->clear_color = 0xFF000000u; d->clear_z = 1.f; d->clear_stencil = 0;
}

static void clear_quad(RdrDev *d, float x1, float y1, float x2, float y2, uint32_t flags,
                       uint32_t color, float z) {
    if (x2 <= x1 || y2 <= y1 || !(flags & 3)) return;
    Igi2Draw *c = frame_add_draw(d, 6);
    if (!c) return;
    c->key = (Igi2PKey){ 0, 2, 1, 1, 1, (flags & 2) ? 1u : 0u, 8, 1, (flags & 1) ? 0xFu : 0u, 4 };
    c->full_viewport = 1;
    c->minz = 0.f; c->maxz = 1.f;
    for (int i = 0; i < 4; i++) c->samp_key[i] = sampler_key(d->tss[i]);
    c->u.vp[2] = (float)d->width; c->u.vp[3] = (float)d->height;
    c->u.flags[0] = 1;   /* pre-transformed */
    c->u.st0[0] = 1;     /* stage disabled: output = diffuse */
    const float px[6] = { x1, x2, x1, x1, x2, x2 }, py[6] = { y1, y1, y2, y2, y1, y2 };
    for (int i = 0; i < 6; i++) {
        c->verts[i].x = px[i] - 0.5f; c->verts[i].y = py[i] - 0.5f;
        c->verts[i].z = z; c->verts[i].w = 1.f; c->verts[i].diffuse = color;
    }
}

static void rec_draw(RdrDev *d, uint32_t prim, uint32_t prim_count, uint32_t start_vertex,
                     const uint8_t *vertices_up, uint32_t up_stride, uint32_t up_bytes,
                     const void *indices, int index32, uint32_t index_bytes, uint32_t start_index) {
    if (!prim_count) return;
    if (d->render_target && d->render_target != d->backbuffer) {
        d->n_draw_rt_skipped++;
        log_once("draws into a render target are skipped (CPU clears/writes still work)");
        return;
    }
    if (d->vs & 1) {
        d->n_draw_shader_skipped++;
        log_once("vertex-shader draws are skipped: shader source is stored, no vs.1.1 assembler");
        return;
    }
    if (d->ps) log_once("pixel shader set but fixed function is used");
    if (prim_count > (1u << 20)) { d->n_draw_invalid++; return; }
    FvfLayout L;
    fvf_layout(d->vs, &L);
    if (!L.pos_type) { d->n_draw_invalid++; return; }
    const uint8_t *vb = vertices_up;
    uint32_t stride = vertices_up ? up_stride : d->stream_stride[0];
    uint32_t vb_bytes = up_bytes;
    if (!vertices_up) {
        if (!d->stream_vb[0]) { d->n_draw_invalid++; return; }
        vb = d->stream_vb[0]->mem;
        vb_bytes = d->stream_vb[0]->size;
    }
    if (!stride) stride = L.stride;
    if (!vb || !stride || stride < L.stride) { d->n_draw_invalid++; return; }
    uint32_t base = indices && !vertices_up ? d->base_vertex : 0;

    uint32_t need = prim == 1 ? prim_count : prim == 2 ? 2 * prim_count
                  : prim == 3 ? prim_count + 1 : prim == 4 ? 3 * prim_count : prim_count + 2;
    if (indices) {
        uint64_t last = ((uint64_t)start_index + need) * (index32 ? 4 : 2);
        if (index_bytes && last > index_bytes) { d->n_draw_invalid++; return; }
    }
    uint32_t topo, n = 0;
    uint32_t *idx = malloc(4 * (size_t)(prim_count * 3 + 4));
    if (!idx) return;
#define RDR_IDX(i) (indices ? (index32 ? ((const uint32_t *)indices)[start_index + (i)] \
                                       : ((const uint16_t *)indices)[start_index + (i)]) + base \
                            : start_vertex + (i))
    switch (prim) {
    case 1: topo = 1; for (uint32_t i = 0; i < prim_count; i++) idx[n++] = RDR_IDX(i); break;
    case 2: topo = 2; for (uint32_t i = 0; i < 2 * prim_count; i++) idx[n++] = RDR_IDX(i); break;
    case 3: topo = 2;
        for (uint32_t i = 0; i < prim_count; i++) { idx[n++] = RDR_IDX(i); idx[n++] = RDR_IDX(i + 1); } break;
    case 4: topo = 4; for (uint32_t i = 0; i < 3 * prim_count; i++) idx[n++] = RDR_IDX(i); break;
    case 5: topo = 4;
        for (uint32_t i = 0; i < prim_count; i++) {
            if (i & 1) { idx[n++] = RDR_IDX(i + 1); idx[n++] = RDR_IDX(i); idx[n++] = RDR_IDX(i + 2); }
            else { idx[n++] = RDR_IDX(i); idx[n++] = RDR_IDX(i + 1); idx[n++] = RDR_IDX(i + 2); }
        }
        break;
    case 6: topo = 4;
        for (uint32_t i = 0; i < prim_count; i++) { idx[n++] = RDR_IDX(0); idx[n++] = RDR_IDX(i + 1); idx[n++] = RDR_IDX(i + 2); }
        break;
    default: free(idx); d->n_draw_invalid++; return;
    }
#undef RDR_IDX
    if (vb_bytes) {
        for (uint32_t i = 0; i < n; i++)
            if ((uint64_t)idx[i] * stride + L.stride > vb_bytes) {
                free(idx); d->n_draw_invalid++;
                log_once("draw referencing vertices outside its buffer was skipped");
                return;
            }
    }
    for (int s = 0; s < 4; s++) if (d->texture[s]) sync_texture(d, d->texture[s]);

    Igi2Draw *c = frame_add_draw(d, n);
    if (!c) { free(idx); return; }
    for (uint32_t i = 0; i < n; i++) convert_vertex(d, vb + (size_t)idx[i] * stride, &L, &c->verts[i]);
    free(idx);
    for (int s = 0; s < 4; s++) {
        c->samp_key[s] = sampler_key(d->tss[s]);
        if (d->texture[s] && !d->texture[s]->cube) c->slot_id[s] = d->texture[s]->gpu_id;
        else if (d->texture[s]) log_once("cube textures are stored but never sampled");
    }
    Igi2Uniforms *u = &c->u;
    if (L.pos_type != 0x4) {
        float wv[16];
        mat_mul(d->transform[256], d->transform[2], wv);
        mat_mul(wv, d->transform[3], u->mvp);
    }
    u->vp[0] = (float)d->viewport.X; u->vp[1] = (float)d->viewport.Y;
    u->vp[2] = (float)(d->viewport.Width ? d->viewport.Width : d->width);
    u->vp[3] = (float)(d->viewport.Height ? d->viewport.Height : d->height);
    u->flags[0] = L.pos_type == 0x4;
    u->flags[1] = d->rs[15] ? d->rs[25] : 0;
    u->flags[2] = d->rs[29] != 0;
    u->flags[3] = L.pos_type != 0x4 && d->rs[137] && !L.has_normal;
    for (int s = 0; s < 2; s++) {
        const uint32_t *t = d->tss[s];
        uint32_t *a = s ? u->st1 : u->st0, *b = s ? u->st1b : u->st0b;
        a[0] = t[1]; a[1] = t[2]; a[2] = t[3]; a[3] = t[4];
        b[0] = t[5]; b[1] = t[6]; b[2] = t[11] & 7; b[3] = (t[26] & 255) | (t[27] & 255) << 8;
    }
    unpack_color(d->rs[60], u->tfactor);
    u->misc[0] = (d->rs[24] & 255) / 255.f;
    for (int i = 0; i < 4; i++) u->mat_diffuse[i] = 1.f;
    if (u->flags[3]) {
        /* No normals: lit colour is emissive + ambient * material ambient. */
        float amb[4];
        unpack_color(d->rs[139], amb);
        const float *ma = &d->material.Ambient.r, *me = &d->material.Emissive.r;
        for (int i = 0; i < 3; i++) { u->mat_diffuse[i] = 0.f; u->ambient[i] = amb[i] * ma[i] + me[i]; }
        if (d->rs[141] && L.has_diffuse && d->rs[147] == 1)
            for (int i = 0; i < 3; i++) { u->mat_diffuse[i] = amb[i]; u->ambient[i] = me[i]; }
    }
    if (d->rs[28]) log_once("fog is not applied");          /* FOGENABLE */
    if (d->rs[52]) log_once("stencil test is not applied"); /* STENCILENABLE */
    Igi2PKey k = { d->rs[27] != 0, d->rs[19], d->rs[20], d->rs[171] ? d->rs[171] : 1,
                   d->rs[7] != 0 && d->depth_stencil != NULL, d->rs[14], d->rs[23], d->rs[22],
                   d->rs[168] & 0xF, topo };
    if (L.pos_type == 0x4) k.cull = 1;
    else if (k.cull == 2) k.cull = 3;
    else if (k.cull == 3) k.cull = 2;   /* D3D CW/CCW with a CW front face in wgpu */
    c->key = k;
    memcpy(c->vp, u->vp, sizeof c->vp);
    c->minz = d->viewport.MinZ;
    c->maxz = d->viewport.MaxZ > d->viewport.MinZ ? d->viewport.MaxZ : 1.f;
    d->n_draw++;
}

/* ------------------------------------------------------------------ device */

static void fill_caps(struct _D3DCAPS8 *c) {
    /* IGI-WEB's caps values, with the bits this renderer does not honour
     * removed: no shader versions (source is stored, not run), no stencil
     * caps (no stencil test), no cube-map texture cap, two blend stages.
     * The game requires TextureOpCaps & 0x10 and MaxSimultaneousTextures >= 2
     * and reads the filter/raster bits below to pick filter modes. */
    memset(c, 0, sizeof *c);
    c->DeviceType = D3DDEVTYPE_HAL;
    c->Caps = 0x00020000;
    c->Caps2 = 0x20000000 | 0x00080000;
    c->Caps3 = 0x20;
    c->PresentationIntervals = 0x80000001u;
    c->DevCaps = 0x001BBEF0;
    c->PrimitiveMiscCaps = 0x0000FFF2;
    c->RasterCaps = 0x00732191 & ~0x00020000u;   /* no anisotropic filtering */
    c->ZCmpCaps = 0xFF; c->SrcBlendCaps = 0x1FFF; c->DestBlendCaps = 0x1FFF; c->AlphaCmpCaps = 0xFF;
    c->ShadeCaps = 0x00084208;
    c->TextureCaps = 0x0001EC45 & ~0x800u;       /* no cube maps */
    c->TextureFilterCaps = 0x07030700;
    c->CubeTextureFilterCaps = 0x07030700;
    c->VolumeTextureFilterCaps = 0;
    c->TextureAddressCaps = 0x3F; c->VolumeTextureAddressCaps = 0; c->LineCaps = 0x1F;
    c->MaxTextureWidth = 4096; c->MaxTextureHeight = 4096; c->MaxVolumeExtent = 0;
    c->MaxTextureRepeat = 8192; c->MaxTextureAspectRatio = 4096; c->MaxAnisotropy = 1;
    c->MaxVertexW = 1e10f;
    c->GuardBandLeft = -8192.f; c->GuardBandTop = -8192.f;
    c->GuardBandRight = 8192.f; c->GuardBandBottom = 8192.f;
    c->StencilCaps = 0;
    c->FVFCaps = 8 | 0x00100000;
    c->TextureOpCaps = 0x03FFFFFF;
    c->MaxTextureBlendStages = 2; c->MaxSimultaneousTextures = 2;
    c->VertexProcessingCaps = 0x7B;
    c->MaxActiveLights = 16; c->MaxUserClipPlanes = 0;
    c->MaxVertexBlendMatrices = 0; c->MaxVertexBlendMatrixIndex = 0;
    c->MaxPointSize = 1.f;
    c->MaxPrimitiveCount = 0xFFFFF; c->MaxVertexIndex = 0xFFFFF;
    c->MaxStreams = 16; c->MaxStreamStride = 1024;
    c->VertexShaderVersion = 0; c->MaxVertexShaderConst = 96;
    c->PixelShaderVersion = 0; c->MaxPixelShaderValue = 0;
}

static void dev_default_state(RdrDev *d) {
    uint32_t *rs = d->rs;
    rs[7] = d->depth ? 1 : 0;
    rs[8] = 3; rs[9] = 2; rs[14] = 1;
    rs[19] = 2; rs[20] = 1;
    rs[22] = 3; rs[23] = 4; rs[25] = 8;
    rs[53] = rs[54] = rs[55] = 1; rs[56] = 8;
    rs[58] = rs[59] = 0xFFFFFFFFu;
    rs[60] = 0xFFFFFFFFu;
    rs[136] = 1; rs[137] = 1; rs[141] = 1;
    rs[145] = 1; rs[146] = 2;
    rs[154] = 0x3F800000; rs[155] = 0x3F800000;
    rs[161] = 1; rs[162] = 0xFFFFFFFFu;
    rs[168] = 0xF; rs[171] = 1;
    for (int s = 0; s < 8; s++) {
        uint32_t *t = d->tss[s];
        t[1] = s == 0 ? 4 : 1;
        t[2] = 2; t[3] = 1;
        t[4] = s == 0 ? 2 : 1;
        t[5] = 2; t[6] = 1;
        t[11] = (uint32_t)s;
        t[13] = t[14] = t[25] = 1;
        t[16] = t[17] = 1; t[18] = 0;
        t[26] = 1;
    }
    for (int i = 0; i < 512; i++)
        for (int k = 0; k < 4; k++) d->transform[i][k * 5] = 1.f;
    d->viewport.Width = d->width; d->viewport.Height = d->height; d->viewport.MaxZ = 1.f;
    d->material.Diffuse = (struct _D3DCOLORVALUE){ 1, 1, 1, 1 };
    d->material.Ambient = (struct _D3DCOLORVALUE){ 1, 1, 1, 1 };
    for (int i = 0; i < 256; i++)
        d->gamma.red[i] = d->gamma.green[i] = d->gamma.blue[i] = (unsigned short)(i * 257);
    d->clear_color = 0xFF000000u; d->clear_z = 1.f;
}

static void dev_drop_state_refs(RdrDev *d) {
    for (int i = 0; i < 8; i++) { tex_release(d->texture[i]); d->texture[i] = NULL; }
    for (int i = 0; i < 16; i++) { buf_release(d->stream_vb[i]); d->stream_vb[i] = NULL; }
    buf_release(d->ib); d->ib = NULL;
    surf_release(d->render_target); d->render_target = NULL;
    surf_release(d->depth_stencil); d->depth_stencil = NULL;
}

static int32_t dev_QueryInterface(struct IDirect3DDevice8 *o, const struct _GUID * const g, void **out) {
    (void)g; if (!out) return HR_INVALIDCALL; *out = o; obj_addref(o); return HR_OK;
}
static uint32_t dev_AddRef(struct IDirect3DDevice8 *o) { return obj_addref(o); }
static uint32_t dev_Release(struct IDirect3DDevice8 *o) {
    RdrDev *d = (RdrDev *)o;
    LOGI("IGI2_RENDERER_V2 IDirect3DDevice8::Release refs=%d", d->refs);
    if (--d->refs > 0) return (uint32_t)d->refs;
    /* UnsetMode drains the count with while (Release(device)) ; and resources
     * may still name the device, so the allocation is deliberately leaked and
     * only its references are dropped. wgpu is never torn down here. */
    if (!d->dead) {
        d->dead = 1;
        frame_discard(d);
        dev_drop_state_refs(d);
        surf_release(d->backbuffer); d->backbuffer = NULL;
        surf_release(d->depth); d->depth = NULL;
        LOGI("IGI2_RENDERER_V1 device released: clears=%llu draws=%llu presents=%llu ok=%llu",
             (unsigned long long)d->n_clear, (unsigned long long)d->n_draw,
             (unsigned long long)d->n_present, (unsigned long long)d->n_present_ok);
    }
    d->refs = 0;
    return 0;
}
static int32_t dev_TestCooperativeLevel(struct IDirect3DDevice8 *o) { (void)o; return HR_OK; }
static unsigned int dev_GetAvailableTextureMem(struct IDirect3DDevice8 *o) { (void)o; return 256u << 20; }
static int32_t dev_ResourceManagerDiscardBytes(struct IDirect3DDevice8 *o, uint32_t n) { (void)o; (void)n; return HR_OK; }
static int32_t dev_GetDirect3D(struct IDirect3DDevice8 *o, struct IDirect3D8 **out) {
    if (!out) return HR_INVALIDCALL;
    *out = (struct IDirect3D8 *)((RdrDev *)o)->d3d; obj_addref(*out); return HR_OK;
}
static int32_t dev_GetDeviceCaps(struct IDirect3DDevice8 *o, struct _D3DCAPS8 *c) {
    (void)o; if (!c) return HR_INVALIDCALL; fill_caps(c); return HR_OK;
}
static int32_t dev_GetDisplayMode(struct IDirect3DDevice8 *o, struct _D3DDISPLAYMODE *m) {
    RdrDev *d = (RdrDev *)o;
    if (!m) return HR_INVALIDCALL;
    m->Width = d->width; m->Height = d->height; m->RefreshRate = 60;
    m->Format = (enum _D3DFORMAT)d->backbuffer_format;
    return HR_OK;
}
static int32_t dev_GetCreationParameters(struct IDirect3DDevice8 *o, struct _D3DDEVICE_CREATION_PARAMETERS *p) {
    RdrDev *d = (RdrDev *)o;
    if (!p) return HR_INVALIDCALL;
    memset(p, 0, sizeof *p);
    p->DeviceType = D3DDEVTYPE_HAL; p->hFocusWindow = d->hwnd; p->BehaviorFlags = d->behavior;
    return HR_OK;
}
static int32_t dev_SetCursorProperties(struct IDirect3DDevice8 *o, unsigned int x, unsigned int y,
                                       struct IDirect3DSurface8 *s) {
    (void)o;(void)x;(void)y;(void)s; log_once("hardware cursor"); return HR_OK;
}
static void dev_SetCursorPosition(struct IDirect3DDevice8 *o, unsigned int x, unsigned int y, uint32_t f) {
    (void)o;(void)x;(void)y;(void)f;
}
static int dev_ShowCursor(struct IDirect3DDevice8 *o, int show) { (void)o; (void)show; return 0; }
static int32_t dev_CreateAdditionalSwapChain(struct IDirect3DDevice8 *o, struct _D3DPRESENT_PARAMETERS_ *p,
                                             struct IDirect3DSwapChain8 **out) {
    (void)o;(void)p; if (out) *out = NULL; log_once("additional swap chains"); return HR_NOTAVAILABLE;
}

static void dev_make_targets(RdrDev *d) {
    surf_release(d->backbuffer);
    surf_release(d->depth);
    d->backbuffer = surf_new(d, d->backbuffer_format, d->width, d->height, 1, 0, 1, 0);
    d->depth = d->depth_format ? surf_new(d, d->depth_format, d->width, d->height, 2, 0, 0, 1) : NULL;
    surf_release(d->render_target); d->render_target = d->backbuffer; obj_addref(d->render_target);
    surf_release(d->depth_stencil); d->depth_stencil = d->depth; obj_addref(d->depth_stencil);
    d->viewport = (struct _D3DVIEWPORT8){ 0, 0, d->width, d->height, 0.f, 1.f };
}
static int32_t dev_Reset(struct IDirect3DDevice8 *o, struct _D3DPRESENT_PARAMETERS_ *p) {
    RdrDev *d = (RdrDev *)o;
    if (!p) return HR_INVALIDCALL;
    if (p->BackBufferWidth) d->width = p->BackBufferWidth;
    if (p->BackBufferHeight) d->height = p->BackBufferHeight;
    if (p->BackBufferFormat) d->backbuffer_format = (uint32_t)p->BackBufferFormat;
    d->depth_format = p->EnableAutoDepthStencil ? (uint32_t)p->AutoDepthStencilFormat : d->depth_format;
    frame_discard(d);
    dev_make_targets(d);
    LOGI("IGI2_RENDERER_V1 Reset %ux%u (resources kept; D3D would drop the default pool)",
         d->width, d->height);
    return HR_OK;
}
static int32_t dev_Present(struct IDirect3DDevice8 *o, const struct tagRECT *src, const struct tagRECT *dst,
                           struct HWND__ *hwnd, const struct _RGNDATA *dirty) {
    RdrDev *d = (RdrDev *)o;
    (void)src;(void)dst;(void)hwnd;(void)dirty;
    Igi2Frame f = { d->width, d->height, d->clear_flags, d->clear_color, d->clear_z,
                    d->clear_stencil, d->draws, d->ndraws };
    int ok = igi2_gpu_present_frame(&f);
    d->n_present++;
    if (ok) d->n_present_ok++;
    else log_once("present had no wgpu surface (EGL fallback or window lost); frame dropped");
    if (d->n_present <= 10 || d->n_present % 300 == 0)
        LOGI("IGI2_RENDERER_V1 present=%llu ok=%llu frame_draws=%u clears=%llu draws=%llu "
             "shader_skipped=%llu rt_skipped=%llu invalid=%llu size=%ux%u clear=%08x/%u",
             (unsigned long long)d->n_present, (unsigned long long)d->n_present_ok, d->ndraws,
             (unsigned long long)d->n_clear, (unsigned long long)d->n_draw,
             (unsigned long long)d->n_draw_shader_skipped, (unsigned long long)d->n_draw_rt_skipped,
             (unsigned long long)d->n_draw_invalid, d->width, d->height, d->clear_color, d->clear_flags);
    frame_discard(d);
    return HR_OK;   /* never DEVICELOST: the reset path is unproven on device */
}
static int32_t dev_GetBackBuffer(struct IDirect3DDevice8 *o, unsigned int i, enum _D3DBACKBUFFER_TYPE t,
                                 struct IDirect3DSurface8 **out) {
    RdrDev *d = (RdrDev *)o; (void)i; (void)t;
    if (!out || !d->backbuffer) return HR_INVALIDCALL;
    *out = (struct IDirect3DSurface8 *)d->backbuffer; obj_addref(d->backbuffer); return HR_OK;
}
static int32_t dev_GetRasterStatus(struct IDirect3DDevice8 *o, struct _D3DRASTER_STATUS *s) {
    (void)o; if (!s) return HR_INVALIDCALL; memset(s, 0, sizeof *s); return HR_OK;
}
static void dev_SetGammaRamp(struct IDirect3DDevice8 *o, uint32_t f, const struct _D3DGAMMARAMP *g) {
    (void)f;
    if (g) { ((RdrDev *)o)->gamma = *g; log_once("gamma ramp is stored, not applied"); }
}
static void dev_GetGammaRamp(struct IDirect3DDevice8 *o, struct _D3DGAMMARAMP *g) {
    if (g) *g = ((RdrDev *)o)->gamma;
}
static int32_t dev_CreateTexture(struct IDirect3DDevice8 *o, unsigned int w, unsigned int h, unsigned int levels,
                                 uint32_t usage, enum _D3DFORMAT fmt, enum _D3DPOOL pool,
                                 struct IDirect3DTexture8 **out) {
    if (!out) return HR_INVALIDCALL;
    RdrTex *t = tex_new((RdrDev *)o, 0, w, h, levels, usage, (uint32_t)fmt, (uint32_t)pool);
    *out = (struct IDirect3DTexture8 *)t;
    return t ? HR_OK : HR_OUTOFMEMORY;
}
static int32_t dev_CreateVolumeTexture(struct IDirect3DDevice8 *o, unsigned int w, unsigned int h, unsigned int dep,
                                       unsigned int levels, uint32_t usage, enum _D3DFORMAT fmt, enum _D3DPOOL pool,
                                       struct IDirect3DVolumeTexture8 **out) {
    (void)o;(void)w;(void)h;(void)dep;(void)levels;(void)usage;(void)fmt;(void)pool;
    if (out) *out = NULL; log_once("volume textures"); return HR_NOTAVAILABLE;
}
static int32_t dev_CreateCubeTexture(struct IDirect3DDevice8 *o, unsigned int edge, unsigned int levels,
                                     uint32_t usage, enum _D3DFORMAT fmt, enum _D3DPOOL pool,
                                     struct IDirect3DCubeTexture8 **out) {
    if (!out) return HR_INVALIDCALL;
    RdrTex *t = tex_new((RdrDev *)o, 1, edge, edge, levels, usage, (uint32_t)fmt, (uint32_t)pool);
    *out = (struct IDirect3DCubeTexture8 *)t;
    return t ? HR_OK : HR_OUTOFMEMORY;
}
static int32_t dev_CreateVertexBuffer(struct IDirect3DDevice8 *o, unsigned int size, uint32_t usage, uint32_t fvf,
                                      enum _D3DPOOL pool, struct IDirect3DVertexBuffer8 **out) {
    if (!out) return HR_INVALIDCALL;
    RdrBuf *b = buf_new((RdrDev *)o, 0, size, usage, fvf, (uint32_t)pool);
    *out = (struct IDirect3DVertexBuffer8 *)b;
    return b ? HR_OK : HR_OUTOFMEMORY;
}
static int32_t dev_CreateIndexBuffer(struct IDirect3DDevice8 *o, unsigned int size, uint32_t usage,
                                     enum _D3DFORMAT fmt, enum _D3DPOOL pool, struct IDirect3DIndexBuffer8 **out) {
    if (!out) return HR_INVALIDCALL;
    RdrBuf *b = buf_new((RdrDev *)o, 1, size, usage, (uint32_t)fmt, (uint32_t)pool);
    *out = (struct IDirect3DIndexBuffer8 *)b;
    return b ? HR_OK : HR_OUTOFMEMORY;
}
static int32_t dev_CreateRenderTarget(struct IDirect3DDevice8 *o, unsigned int w, unsigned int h,
                                      enum _D3DFORMAT fmt, enum _D3DMULTISAMPLE_TYPE ms, int lockable,
                                      struct IDirect3DSurface8 **out) {
    (void)ms; (void)lockable;
    if (!out) return HR_INVALIDCALL;
    RdrSurf *s = surf_new((RdrDev *)o, (uint32_t)fmt, w, h, 1, 0, 1, 0);
    *out = (struct IDirect3DSurface8 *)s;
    return s ? HR_OK : HR_OUTOFMEMORY;
}
static int32_t dev_CreateDepthStencilSurface(struct IDirect3DDevice8 *o, unsigned int w, unsigned int h,
                                             enum _D3DFORMAT fmt, enum _D3DMULTISAMPLE_TYPE ms,
                                             struct IDirect3DSurface8 **out) {
    (void)ms;
    if (!out) return HR_INVALIDCALL;
    RdrSurf *s = surf_new((RdrDev *)o, (uint32_t)fmt, w, h, 2, 0, 0, 1);
    *out = (struct IDirect3DSurface8 *)s;
    return s ? HR_OK : HR_OUTOFMEMORY;
}
static int32_t dev_CreateImageSurface(struct IDirect3DDevice8 *o, unsigned int w, unsigned int h,
                                      enum _D3DFORMAT fmt, struct IDirect3DSurface8 **out) {
    if (!out) return HR_INVALIDCALL;
    RdrSurf *s = surf_new((RdrDev *)o, (uint32_t)fmt, w, h, 0, 2, 0, 0);
    *out = (struct IDirect3DSurface8 *)s;
    return s ? HR_OK : HR_OUTOFMEMORY;
}
static int32_t dev_CopyRects(struct IDirect3DDevice8 *o, struct IDirect3DSurface8 *src_o,
                             const struct tagRECT *rects, unsigned int count, struct IDirect3DSurface8 *dst_o,
                             const struct tagPOINT *points) {
    (void)o;
    RdrSurf *src = (RdrSurf *)src_o, *dst = (RdrSurf *)dst_o;
    if (!src || !dst || !src->mem || !dst->mem) return HR_INVALIDCALL;
    if (format_is_dxt(src->format) || format_bpp(src->format) != format_bpp(dst->format)) {
        log_once("CopyRects between different pixel sizes");
        return HR_OK;
    }
    uint32_t bpp = format_bpp(src->format) / 8;
    for (unsigned int i = 0; i < (count ? count : 1); i++) {
        int32_t x1 = 0, y1 = 0, x2 = (int32_t)src->w, y2 = (int32_t)src->h, dx = 0, dy = 0;
        if (count && rects) { x1 = rects[i].left; y1 = rects[i].top; x2 = rects[i].right; y2 = rects[i].bottom; }
        if (points) { dx = points[i].x; dy = points[i].y; }
        if (x1 < 0) { dx -= x1; x1 = 0; }
        if (y1 < 0) { dy -= y1; y1 = 0; }
        if (x2 > (int32_t)src->w) x2 = (int32_t)src->w;
        if (y2 > (int32_t)src->h) y2 = (int32_t)src->h;
        if (dx + (x2 - x1) > (int32_t)dst->w) x2 = x1 + (int32_t)dst->w - dx;
        if (dy + (y2 - y1) > (int32_t)dst->h) y2 = y1 + (int32_t)dst->h - dy;
        if (x2 <= x1 || y2 <= y1 || dx < 0 || dy < 0) continue;
        for (int32_t y = y1; y < y2; y++)
            memcpy(dst->mem + (size_t)(dy + y - y1) * dst->pitch + (size_t)dx * bpp,
                   src->mem + (size_t)y * src->pitch + (size_t)x1 * bpp, (size_t)(x2 - x1) * bpp);
    }
    surf_touch(dst);
    return HR_OK;
}
static int32_t dev_UpdateTexture(struct IDirect3DDevice8 *o, struct IDirect3DBaseTexture8 *src_o,
                                 struct IDirect3DBaseTexture8 *dst_o) {
    (void)o;
    RdrTex *src = (RdrTex *)src_o, *dst = (RdrTex *)dst_o;
    if (!src || !dst || src->format != dst->format) return HR_INVALIDCALL;
    for (uint32_t f = 0; f < src->faces && f < dst->faces; f++)
        for (uint32_t l = 0; l < src->levels && l < dst->levels; l++)
            memcpy(dst->mem[f][l], src->mem[f][l], src->size[l] < dst->size[l] ? src->size[l] : dst->size[l]);
    dst->version++;
    return HR_OK;
}
static int32_t dev_GetFrontBuffer(struct IDirect3DDevice8 *o, struct IDirect3DSurface8 *dst_o) {
    RdrDev *d = (RdrDev *)o;
    RdrSurf *dst = (RdrSurf *)dst_o;
    if (!dst) return HR_INVALIDCALL;
    log_once("GetFrontBuffer returns the CPU clear colour, no GPU readback");
    if (d->backbuffer)
        dev_CopyRects(o, (struct IDirect3DSurface8 *)d->backbuffer, NULL, 0, dst_o, NULL);
    return HR_OK;
}
static int32_t dev_SetRenderTarget(struct IDirect3DDevice8 *o, struct IDirect3DSurface8 *rt_o,
                                   struct IDirect3DSurface8 *ds_o) {
    RdrDev *d = (RdrDev *)o;
    RdrSurf *rt = (RdrSurf *)rt_o, *ds = (RdrSurf *)ds_o;
    obj_addref(rt); obj_addref(ds);
    surf_release(d->render_target); surf_release(d->depth_stencil);
    d->render_target = rt; d->depth_stencil = ds;
    if (rt) d->viewport = (struct _D3DVIEWPORT8){ 0, 0, rt->w, rt->h, 0.f, 1.f };  /* D3D resets it */
    return HR_OK;
}
static int32_t dev_GetRenderTarget(struct IDirect3DDevice8 *o, struct IDirect3DSurface8 **out) {
    if (!out) return HR_INVALIDCALL;
    *out = (struct IDirect3DSurface8 *)((RdrDev *)o)->render_target; obj_addref(*out); return HR_OK;
}
static int32_t dev_GetDepthStencilSurface(struct IDirect3DDevice8 *o, struct IDirect3DSurface8 **out) {
    if (!out) return HR_INVALIDCALL;
    *out = (struct IDirect3DSurface8 *)((RdrDev *)o)->depth_stencil; obj_addref(*out); return HR_OK;
}
static int32_t dev_BeginScene(struct IDirect3DDevice8 *o) { ((RdrDev *)o)->in_scene = 1; return HR_OK; }
static int32_t dev_EndScene(struct IDirect3DDevice8 *o) { ((RdrDev *)o)->in_scene = 0; return HR_OK; }

static void surf_cpu_clear(RdrSurf *s, uint32_t color) {
    if (!s || !s->mem) return;
    uint8_t rgba[4] = { (uint8_t)(color >> 16), (uint8_t)(color >> 8), (uint8_t)color, (uint8_t)(color >> 24) };
    uint8_t *row = malloc((size_t)s->w * 4);
    if (!row) return;
    for (uint32_t x = 0; x < s->w; x++) memcpy(row + 4 * x, rgba, 4);
    rgba8_to_surface(row, s->w, 1, s->mem, s->format, s->pitch, s->w, s->h);
    free(row);
    surf_touch(s);
}
static int32_t dev_Clear(struct IDirect3DDevice8 *o, uint32_t count, const struct _D3DRECT *rects,
                         uint32_t flags, uint32_t color, float z, uint32_t stencil) {
    RdrDev *d = (RdrDev *)o;
    d->n_clear++;
    color |= 0xFF000000u;   /* the game passes 0x00RRGGBB for its background */
    if (d->render_target && d->render_target != d->backbuffer) {
        if (flags & 1) surf_cpu_clear(d->render_target, color);
        return HR_OK;
    }
    float vx1 = (float)d->viewport.X, vy1 = (float)d->viewport.Y;
    float vx2 = vx1 + (float)(d->viewport.Width ? d->viewport.Width : d->width);
    float vy2 = vy1 + (float)(d->viewport.Height ? d->viewport.Height : d->height);
    int full = !count && vx1 <= 0 && vy1 <= 0 && vx2 >= (float)d->width && vy2 >= (float)d->height;
    if (full && !d->ndraws) {
        d->clear_flags |= flags & 7;
        if (flags & 1) { d->clear_color = color; surf_cpu_clear(d->backbuffer, color); }
        if (flags & 2) d->clear_z = z;
        if (flags & 4) d->clear_stencil = stencil;
        return HR_OK;
    }
    /* A partial clear, or one after draws: quads, so ordering is kept.
     * Stencil is only honoured on the frame clear above. */
    for (uint32_t i = 0; i < (count ? count : 1); i++) {
        float x1 = vx1, y1 = vy1, x2 = vx2, y2 = vy2;
        if (count && rects) {
            if (rects[i].x1 > x1) x1 = (float)rects[i].x1;
            if (rects[i].y1 > y1) y1 = (float)rects[i].y1;
            if (rects[i].x2 < x2) x2 = (float)rects[i].x2;
            if (rects[i].y2 < y2) y2 = (float)rects[i].y2;
        }
        clear_quad(d, x1, y1, x2, y2, flags, color, z);
    }
    return HR_OK;
}

static uint32_t ts_index(uint32_t t) { return t < 512 ? t : 511; }
static int32_t dev_SetTransform(struct IDirect3DDevice8 *o, enum _D3DTRANSFORMSTATETYPE t,
                                const struct _D3DMATRIX *m) {
    if (!m) return HR_INVALIDCALL;
    memcpy(((RdrDev *)o)->transform[ts_index((uint32_t)t)], m->m, 64);
    return HR_OK;
}
static int32_t dev_GetTransform(struct IDirect3DDevice8 *o, enum _D3DTRANSFORMSTATETYPE t, struct _D3DMATRIX *m) {
    if (!m) return HR_INVALIDCALL;
    memcpy(m->m, ((RdrDev *)o)->transform[ts_index((uint32_t)t)], 64);
    return HR_OK;
}
static int32_t dev_MultiplyTransform(struct IDirect3DDevice8 *o, enum _D3DTRANSFORMSTATETYPE t,
                                     const struct _D3DMATRIX *m) {
    RdrDev *d = (RdrDev *)o;
    if (!m) return HR_INVALIDCALL;
    mat_mul((const float *)m->m, d->transform[ts_index((uint32_t)t)], d->transform[ts_index((uint32_t)t)]);
    return HR_OK;
}
static int32_t dev_SetViewport(struct IDirect3DDevice8 *o, const struct _D3DVIEWPORT8 *v) {
    if (!v) return HR_INVALIDCALL;
    ((RdrDev *)o)->viewport = *v; return HR_OK;
}
static int32_t dev_GetViewport(struct IDirect3DDevice8 *o, struct _D3DVIEWPORT8 *v) {
    if (!v) return HR_INVALIDCALL;
    *v = ((RdrDev *)o)->viewport; return HR_OK;
}
static int32_t dev_SetMaterial(struct IDirect3DDevice8 *o, const struct _D3DMATERIAL8 *m) {
    if (!m) return HR_INVALIDCALL;
    ((RdrDev *)o)->material = *m; return HR_OK;
}
static int32_t dev_GetMaterial(struct IDirect3DDevice8 *o, struct _D3DMATERIAL8 *m) {
    if (!m) return HR_INVALIDCALL;
    *m = ((RdrDev *)o)->material; return HR_OK;
}
static int32_t dev_SetLight(struct IDirect3DDevice8 *o, uint32_t i, const struct _D3DLIGHT8 *l) {
    RdrDev *d = (RdrDev *)o;
    if (!l || i >= 16) return i >= 16 ? HR_OK : HR_INVALIDCALL;
    d->lights[i] = *l; d->light_set[i] = 1; return HR_OK;
}
static int32_t dev_GetLight(struct IDirect3DDevice8 *o, uint32_t i, struct _D3DLIGHT8 *l) {
    if (!l || i >= 16) return HR_INVALIDCALL;
    *l = ((RdrDev *)o)->lights[i]; return HR_OK;
}
static int32_t dev_LightEnable(struct IDirect3DDevice8 *o, uint32_t i, int enable) {
    if (i < 16) ((RdrDev *)o)->light_enabled[i] = enable != 0;
    return HR_OK;
}
static int32_t dev_GetLightEnable(struct IDirect3DDevice8 *o, uint32_t i, int *enable) {
    if (!enable || i >= 16) return HR_INVALIDCALL;
    *enable = ((RdrDev *)o)->light_enabled[i]; return HR_OK;
}
static int32_t dev_SetClipPlane(struct IDirect3DDevice8 *o, uint32_t i, const float *p) {
    if (i < 6 && p) memcpy(((RdrDev *)o)->clip_planes[i], p, 16);
    log_once("clip planes are stored, not applied");
    return HR_OK;
}
static int32_t dev_GetClipPlane(struct IDirect3DDevice8 *o, uint32_t i, float *p) {
    if (!p || i >= 6) return HR_INVALIDCALL;
    memcpy(p, ((RdrDev *)o)->clip_planes[i], 16); return HR_OK;
}
static int32_t dev_SetRenderState(struct IDirect3DDevice8 *o, enum _D3DRENDERSTATETYPE s, uint32_t v) {
    if ((uint32_t)s < 256) ((RdrDev *)o)->rs[s] = v;
    return HR_OK;   /* state setters never fail: the game aborts on failure */
}
static int32_t dev_GetRenderState(struct IDirect3DDevice8 *o, enum _D3DRENDERSTATETYPE s, uint32_t *v) {
    if (!v) return HR_INVALIDCALL;
    *v = (uint32_t)s < 256 ? ((RdrDev *)o)->rs[s] : 0; return HR_OK;
}
static uint32_t g_next_state_block = 1;
static int32_t dev_BeginStateBlock(struct IDirect3DDevice8 *o) { (void)o; log_once("state blocks"); return HR_OK; }
static int32_t dev_EndStateBlock(struct IDirect3DDevice8 *o, uint32_t *token) {
    (void)o; log_once("state blocks"); if (token) *token = g_next_state_block++; return HR_OK;
}
static int32_t dev_ApplyStateBlock(struct IDirect3DDevice8 *o, uint32_t t) { (void)o;(void)t; log_once("state blocks"); return HR_OK; }
static int32_t dev_CaptureStateBlock(struct IDirect3DDevice8 *o, uint32_t t) { (void)o;(void)t; log_once("state blocks"); return HR_OK; }
static int32_t dev_DeleteStateBlock(struct IDirect3DDevice8 *o, uint32_t t) { (void)o;(void)t; return HR_OK; }
static int32_t dev_CreateStateBlock(struct IDirect3DDevice8 *o, enum _D3DSTATEBLOCKTYPE t, uint32_t *token) {
    (void)o;(void)t; log_once("state blocks"); if (token) *token = g_next_state_block++; return HR_OK;
}
static int32_t dev_SetClipStatus(struct IDirect3DDevice8 *o, const struct _D3DCLIPSTATUS8 *s) {
    if (s) ((RdrDev *)o)->clip_status = *s;
    return HR_OK;
}
static int32_t dev_GetClipStatus(struct IDirect3DDevice8 *o, struct _D3DCLIPSTATUS8 *s) {
    if (!s) return HR_INVALIDCALL;
    *s = ((RdrDev *)o)->clip_status; return HR_OK;
}
static int32_t dev_GetTexture(struct IDirect3DDevice8 *o, uint32_t s, struct IDirect3DBaseTexture8 **out) {
    if (!out || s >= 8) return HR_INVALIDCALL;
    *out = (struct IDirect3DBaseTexture8 *)((RdrDev *)o)->texture[s]; obj_addref(*out); return HR_OK;
}
static int32_t dev_SetTexture(struct IDirect3DDevice8 *o, uint32_t s, struct IDirect3DBaseTexture8 *t_o) {
    RdrDev *d = (RdrDev *)o;
    if (s >= 8) return HR_OK;
    obj_addref(t_o);
    tex_release(d->texture[s]);
    d->texture[s] = (RdrTex *)t_o;
    return HR_OK;
}
static int32_t dev_GetTextureStageState(struct IDirect3DDevice8 *o, uint32_t s,
                                        enum _D3DTEXTURESTAGESTATETYPE t, uint32_t *v) {
    if (!v) return HR_INVALIDCALL;
    *v = s < 8 && (uint32_t)t < 32 ? ((RdrDev *)o)->tss[s][t] : 0; return HR_OK;
}
static int32_t dev_SetTextureStageState(struct IDirect3DDevice8 *o, uint32_t s,
                                        enum _D3DTEXTURESTAGESTATETYPE t, uint32_t v) {
    if (s < 8 && (uint32_t)t < 32) ((RdrDev *)o)->tss[s][t] = v;
    return HR_OK;
}
static int32_t dev_ValidateDevice(struct IDirect3DDevice8 *o, uint32_t *passes) {
    (void)o; if (passes) *passes = 1; return HR_OK;
}
static int32_t dev_GetInfo(struct IDirect3DDevice8 *o, uint32_t i, void *p, uint32_t n) {
    (void)o;(void)i;(void)p;(void)n; return 1;   /* S_FALSE, as IGI-WEB */
}
static int32_t dev_SetPaletteEntries(struct IDirect3DDevice8 *o, unsigned int i,
                                     const struct tagPALETTEENTRY *e) {
    (void)o;
    if (i >= 16 || !e) return HR_OK;
    for (int k = 0; k < 256; k++) {
        g_palettes[i][4*k] = e[k].peRed; g_palettes[i][4*k+1] = e[k].peGreen;
        g_palettes[i][4*k+2] = e[k].peBlue; g_palettes[i][4*k+3] = e[k].peFlags ? e[k].peFlags : 255;
    }
    g_palette_set[i] = 1;
    return HR_OK;
}
static int32_t dev_GetPaletteEntries(struct IDirect3DDevice8 *o, unsigned int i, struct tagPALETTEENTRY *e) {
    (void)o;
    if (i >= 16 || !e) return HR_INVALIDCALL;
    for (int k = 0; k < 256; k++) {
        e[k].peRed = g_palettes[i][4*k]; e[k].peGreen = g_palettes[i][4*k+1];
        e[k].peBlue = g_palettes[i][4*k+2]; e[k].peFlags = g_palettes[i][4*k+3];
    }
    return HR_OK;
}
static int32_t dev_SetCurrentTexturePalette(struct IDirect3DDevice8 *o, unsigned int i) {
    ((RdrDev *)o)->palette_current = i; return HR_OK;
}
static int32_t dev_GetCurrentTexturePalette(struct IDirect3DDevice8 *o, unsigned int *i) {
    if (!i) return HR_INVALIDCALL;
    *i = ((RdrDev *)o)->palette_current; return HR_OK;
}
static int32_t dev_DrawPrimitive(struct IDirect3DDevice8 *o, enum _D3DPRIMITIVETYPE p,
                                 unsigned int start, unsigned int count) {
    rec_draw((RdrDev *)o, (uint32_t)p, count, start, NULL, 0, 0, NULL, 0, 0, 0);
    return HR_OK;
}
static int32_t dev_DrawIndexedPrimitive(struct IDirect3DDevice8 *o, enum _D3DPRIMITIVETYPE p,
                                        unsigned int min_index, unsigned int num_vertices,
                                        unsigned int start_index, unsigned int count) {
    RdrDev *d = (RdrDev *)o;
    (void)min_index; (void)num_vertices;   /* D3D8 form: the base vertex comes from SetIndices */
    if (!d->ib) { d->n_draw_invalid++; return HR_OK; }
    rec_draw(d, (uint32_t)p, count, 0, NULL, 0, 0, d->ib->mem,
             d->ib->fvf_or_format == (uint32_t)D3DFMT_INDEX32, d->ib->size, start_index);
    return HR_OK;
}
static int32_t dev_DrawPrimitiveUP(struct IDirect3DDevice8 *o, enum _D3DPRIMITIVETYPE p, unsigned int count,
                                   const void *verts, unsigned int stride) {
    rec_draw((RdrDev *)o, (uint32_t)p, count, 0, verts, stride, 0, NULL, 0, 0, 0);
    return HR_OK;
}
static int32_t dev_DrawIndexedPrimitiveUP(struct IDirect3DDevice8 *o, enum _D3DPRIMITIVETYPE p,
                                          unsigned int min_index, unsigned int num_vertices,
                                          unsigned int count, const void *indices, enum _D3DFORMAT fmt,
                                          const void *verts, unsigned int stride) {
    (void)min_index;
    rec_draw((RdrDev *)o, (uint32_t)p, count, 0, verts, stride,
             num_vertices && stride ? num_vertices * stride : 0, indices,
             fmt == D3DFMT_INDEX32, 0, 0);
    return HR_OK;
}
static int32_t dev_ProcessVertices(struct IDirect3DDevice8 *o, unsigned int a, unsigned int b, unsigned int c,
                                   struct IDirect3DVertexBuffer8 *vb, uint32_t f) {
    (void)o;(void)a;(void)b;(void)c;(void)vb;(void)f; log_once("ProcessVertices"); return HR_NOTIMPL;
}

/* Shaders are stored, never freed (handles stay valid, IGI-WEB's policy) and
 * never run: our D3DXAssembleShader hands over source text behind this magic,
 * and there is no vs.1.1 assembler or ps translator in this slice. Handles
 * are odd, which is the whole FVF-versus-shader discriminator. */
#define RDR_SHADER_SOURCE_MAGIC "IGI2VSRC"
static uint32_t shader_store(int pixel, const uint32_t *decl, const uint32_t *code) {
    for (uint32_t i = 0; i < 1024; i++) {
        if (g_shaders[i].used) continue;
        RdrShader *s = &g_shaders[i];
        memset(s, 0, sizeof *s);
        s->used = 1; s->pixel = pixel;
        if (decl) {
            size_t n = 0;
            while (n < 256 && decl[n] != 0xFFFFFFFFu) n++;
            s->decl_n = n + 1;
            s->decl = malloc(s->decl_n * 4);
            if (s->decl) memcpy(s->decl, decl, s->decl_n * 4);
        }
        if (code && !memcmp(code, RDR_SHADER_SOURCE_MAGIC, 8)) {
            uint32_t len;
            memcpy(&len, (const uint8_t *)code + 8, 4);
            if (len > (1u << 20)) len = 1u << 20;
            s->source = malloc((size_t)len + 1);
            if (s->source) { memcpy(s->source, (const uint8_t *)code + 12, len); s->source[len] = 0; }
        } else if (code) {
            size_t n = 0;
            while (n < 65536 && code[n] != 0x0000FFFFu) n++;
            s->code_n = n + 1;
            s->code = malloc(s->code_n * 4);
            if (s->code) memcpy(s->code, code, s->code_n * 4);
        }
        return 0x10001u + 2 * i;
    }
    return 0;
}
static int32_t dev_CreateVertexShader(struct IDirect3DDevice8 *o, const uint32_t *decl, const uint32_t *code,
                                      uint32_t *handle, uint32_t usage) {
    (void)o; (void)usage;
    if (!handle) return HR_INVALIDCALL;
    *handle = shader_store(0, decl, code);
    LOGI("IGI2_RENDERER_V1 CreateVertexShader handle=%x stored (draws with it are skipped)", *handle);
    return *handle ? HR_OK : HR_OUTOFMEMORY;
}
static int32_t dev_SetVertexShader(struct IDirect3DDevice8 *o, uint32_t h) { ((RdrDev *)o)->vs = h; return HR_OK; }
static int32_t dev_GetVertexShader(struct IDirect3DDevice8 *o, uint32_t *h) {
    if (!h) return HR_INVALIDCALL; *h = ((RdrDev *)o)->vs; return HR_OK;
}
static int32_t dev_DeleteVertexShader(struct IDirect3DDevice8 *o, uint32_t h) { (void)o;(void)h; return HR_OK; }
static int32_t dev_SetVertexShaderConstant(struct IDirect3DDevice8 *o, uint32_t reg, const void *data, uint32_t n) {
    RdrDev *d = (RdrDev *)o;
    if (data && reg < 96) {
        if (n > 96 - reg) n = 96 - reg;
        memcpy(d->vs_const[reg], data, (size_t)n * 16);
    }
    return HR_OK;
}
static int32_t dev_GetVertexShaderConstant(struct IDirect3DDevice8 *o, uint32_t reg, void *data, uint32_t n) {
    RdrDev *d = (RdrDev *)o;
    if (!data || reg >= 96) return HR_INVALIDCALL;
    if (n > 96 - reg) n = 96 - reg;
    memcpy(data, d->vs_const[reg], (size_t)n * 16);
    return HR_OK;
}
static int32_t shader_blob(uint32_t h, int decl, void *out, uint32_t *size) {
    RdrShader *s = shader_get(h);
    if (!s || !size) return HR_INVALIDCALL;
    const uint32_t *p = decl ? s->decl : s->code;
    size_t n = (decl ? s->decl_n : s->code_n) * 4;
    if (out && p) memcpy(out, p, n < *size ? n : *size);
    *size = (uint32_t)n;
    return HR_OK;
}
static int32_t dev_GetVertexShaderDeclaration(struct IDirect3DDevice8 *o, uint32_t h, void *p, uint32_t *n) {
    (void)o; return shader_blob(h, 1, p, n);
}
static int32_t dev_GetVertexShaderFunction(struct IDirect3DDevice8 *o, uint32_t h, void *p, uint32_t *n) {
    (void)o; return shader_blob(h, 0, p, n);
}
static int32_t dev_SetStreamSource(struct IDirect3DDevice8 *o, unsigned int s,
                                   struct IDirect3DVertexBuffer8 *vb, unsigned int stride) {
    RdrDev *d = (RdrDev *)o;
    if (s >= 16) return HR_OK;
    obj_addref(vb);
    buf_release(d->stream_vb[s]);
    d->stream_vb[s] = (RdrBuf *)vb; d->stream_stride[s] = stride;
    return HR_OK;
}
static int32_t dev_GetStreamSource(struct IDirect3DDevice8 *o, unsigned int s,
                                   struct IDirect3DVertexBuffer8 **out, unsigned int *stride) {
    RdrDev *d = (RdrDev *)o;
    if (s >= 16) return HR_INVALIDCALL;
    if (out) { *out = (struct IDirect3DVertexBuffer8 *)d->stream_vb[s]; obj_addref(*out); }
    if (stride) *stride = d->stream_stride[s];
    return HR_OK;
}
static int32_t dev_SetIndices(struct IDirect3DDevice8 *o, struct IDirect3DIndexBuffer8 *ib, unsigned int base) {
    RdrDev *d = (RdrDev *)o;
    obj_addref(ib);
    buf_release(d->ib);
    d->ib = (RdrBuf *)ib; d->base_vertex = base;
    return HR_OK;
}
static int32_t dev_GetIndices(struct IDirect3DDevice8 *o, struct IDirect3DIndexBuffer8 **out, unsigned int *base) {
    RdrDev *d = (RdrDev *)o;
    if (out) { *out = (struct IDirect3DIndexBuffer8 *)d->ib; obj_addref(*out); }
    if (base) *base = d->base_vertex;
    return HR_OK;
}
static int32_t dev_CreatePixelShader(struct IDirect3DDevice8 *o, const uint32_t *code, uint32_t *handle) {
    (void)o;
    if (!handle) return HR_INVALIDCALL;
    *handle = shader_store(1, NULL, code);
    log_once("pixel shaders are stored, fixed function is used");
    return *handle ? HR_OK : HR_OUTOFMEMORY;
}
static int32_t dev_SetPixelShader(struct IDirect3DDevice8 *o, uint32_t h) { ((RdrDev *)o)->ps = h; return HR_OK; }
static int32_t dev_GetPixelShader(struct IDirect3DDevice8 *o, uint32_t *h) {
    if (!h) return HR_INVALIDCALL; *h = ((RdrDev *)o)->ps; return HR_OK;
}
static int32_t dev_DeletePixelShader(struct IDirect3DDevice8 *o, uint32_t h) { (void)o;(void)h; return HR_OK; }
static int32_t dev_SetPixelShaderConstant(struct IDirect3DDevice8 *o, uint32_t reg, const void *data, uint32_t n) {
    RdrDev *d = (RdrDev *)o;
    if (data && reg < 32) {
        if (n > 32 - reg) n = 32 - reg;
        memcpy(d->ps_const[reg], data, (size_t)n * 16);
    }
    return HR_OK;
}
static int32_t dev_GetPixelShaderConstant(struct IDirect3DDevice8 *o, uint32_t reg, void *data, uint32_t n) {
    RdrDev *d = (RdrDev *)o;
    if (!data || reg >= 32) return HR_INVALIDCALL;
    if (n > 32 - reg) n = 32 - reg;
    memcpy(data, d->ps_const[reg], (size_t)n * 16);
    return HR_OK;
}
static int32_t dev_GetPixelShaderFunction(struct IDirect3DDevice8 *o, uint32_t h, void *p, uint32_t *n) {
    (void)o; return shader_blob(h, 0, p, n);
}
static int32_t dev_DrawRectPatch(struct IDirect3DDevice8 *o, unsigned int h, const float *s,
                                 const struct _D3DRECTPATCH_INFO *i) {
    (void)o;(void)h;(void)s;(void)i; log_once("patches"); return HR_NOTIMPL;
}
static int32_t dev_DrawTriPatch(struct IDirect3DDevice8 *o, unsigned int h, const float *s,
                                const struct _D3DTRIPATCH_INFO *i) {
    (void)o;(void)h;(void)s;(void)i; log_once("patches"); return HR_NOTIMPL;
}
static int32_t dev_DeletePatch(struct IDirect3DDevice8 *o, unsigned int h) { (void)o;(void)h; return HR_OK; }

/* Present/CopyRects need the casts: the generated vtable first names
 * struct _RGNDATA and struct tagPOINT inside those prototypes, so they are
 * prototype-scope types no definition can spell. Layouts match. */
static struct IDirect3DDevice8Vtbl g_dev_vtbl = {
    .QueryInterface = dev_QueryInterface, .AddRef = dev_AddRef, .Release = dev_Release,
    .TestCooperativeLevel = dev_TestCooperativeLevel, .GetAvailableTextureMem = dev_GetAvailableTextureMem, .ResourceManagerDiscardBytes = dev_ResourceManagerDiscardBytes,
    .GetDirect3D = dev_GetDirect3D, .GetDeviceCaps = dev_GetDeviceCaps, .GetDisplayMode = dev_GetDisplayMode,
    .GetCreationParameters = dev_GetCreationParameters, .SetCursorProperties = dev_SetCursorProperties, .SetCursorPosition = dev_SetCursorPosition,
    .ShowCursor = dev_ShowCursor, .CreateAdditionalSwapChain = dev_CreateAdditionalSwapChain, .Reset = dev_Reset,
    .Present = (__typeof__(g_dev_vtbl.Present))dev_Present, .GetBackBuffer = dev_GetBackBuffer, .GetRasterStatus = dev_GetRasterStatus,
    .SetGammaRamp = dev_SetGammaRamp, .GetGammaRamp = dev_GetGammaRamp, .CreateTexture = dev_CreateTexture,
    .CreateVolumeTexture = dev_CreateVolumeTexture, .CreateCubeTexture = dev_CreateCubeTexture, .CreateVertexBuffer = dev_CreateVertexBuffer,
    .CreateIndexBuffer = dev_CreateIndexBuffer, .CreateRenderTarget = dev_CreateRenderTarget, .CreateDepthStencilSurface = dev_CreateDepthStencilSurface,
    .CreateImageSurface = dev_CreateImageSurface, .CopyRects = (__typeof__(g_dev_vtbl.CopyRects))dev_CopyRects, .UpdateTexture = dev_UpdateTexture,
    .GetFrontBuffer = dev_GetFrontBuffer, .SetRenderTarget = dev_SetRenderTarget, .GetRenderTarget = dev_GetRenderTarget,
    .GetDepthStencilSurface = dev_GetDepthStencilSurface, .BeginScene = dev_BeginScene, .EndScene = dev_EndScene,
    .Clear = dev_Clear, .SetTransform = dev_SetTransform, .GetTransform = dev_GetTransform,
    .MultiplyTransform = dev_MultiplyTransform, .SetViewport = dev_SetViewport, .GetViewport = dev_GetViewport,
    .SetMaterial = dev_SetMaterial, .GetMaterial = dev_GetMaterial, .SetLight = dev_SetLight,
    .GetLight = dev_GetLight, .LightEnable = dev_LightEnable, .GetLightEnable = dev_GetLightEnable,
    .SetClipPlane = dev_SetClipPlane, .GetClipPlane = dev_GetClipPlane, .SetRenderState = dev_SetRenderState,
    .GetRenderState = dev_GetRenderState, .BeginStateBlock = dev_BeginStateBlock, .EndStateBlock = dev_EndStateBlock,
    .ApplyStateBlock = dev_ApplyStateBlock, .CaptureStateBlock = dev_CaptureStateBlock, .DeleteStateBlock = dev_DeleteStateBlock,
    .CreateStateBlock = dev_CreateStateBlock, .SetClipStatus = dev_SetClipStatus, .GetClipStatus = dev_GetClipStatus,
    .GetTexture = dev_GetTexture, .SetTexture = dev_SetTexture, .GetTextureStageState = dev_GetTextureStageState,
    .SetTextureStageState = dev_SetTextureStageState, .ValidateDevice = dev_ValidateDevice, .GetInfo = dev_GetInfo,
    .SetPaletteEntries = dev_SetPaletteEntries, .GetPaletteEntries = dev_GetPaletteEntries, .SetCurrentTexturePalette = dev_SetCurrentTexturePalette,
    .GetCurrentTexturePalette = dev_GetCurrentTexturePalette, .DrawPrimitive = dev_DrawPrimitive, .DrawIndexedPrimitive = dev_DrawIndexedPrimitive,
    .DrawPrimitiveUP = dev_DrawPrimitiveUP, .DrawIndexedPrimitiveUP = dev_DrawIndexedPrimitiveUP, .ProcessVertices = dev_ProcessVertices,
    .CreateVertexShader = dev_CreateVertexShader, .SetVertexShader = dev_SetVertexShader, .GetVertexShader = dev_GetVertexShader,
    .DeleteVertexShader = dev_DeleteVertexShader, .SetVertexShaderConstant = dev_SetVertexShaderConstant, .GetVertexShaderConstant = dev_GetVertexShaderConstant,
    .GetVertexShaderDeclaration = dev_GetVertexShaderDeclaration, .GetVertexShaderFunction = dev_GetVertexShaderFunction, .SetStreamSource = dev_SetStreamSource,
    .GetStreamSource = dev_GetStreamSource, .SetIndices = dev_SetIndices, .GetIndices = dev_GetIndices,
    .CreatePixelShader = dev_CreatePixelShader, .SetPixelShader = dev_SetPixelShader, .GetPixelShader = dev_GetPixelShader,
    .DeletePixelShader = dev_DeletePixelShader, .SetPixelShaderConstant = dev_SetPixelShaderConstant, .GetPixelShaderConstant = dev_GetPixelShaderConstant,
    .GetPixelShaderFunction = dev_GetPixelShaderFunction, .DrawRectPatch = dev_DrawRectPatch, .DrawTriPatch = dev_DrawTriPatch,
    .DeletePatch = dev_DeletePatch,
};

/* ------------------------------------------------------------------ IDirect3D8 */

typedef struct { void *lpVtbl; int32_t refs; } RdrD3D;

/* At least one 16 bpp and one 32 bpp mode, or Display_CheckMode (same-bpp
 * nearest by area) hands back the wrong depth. The native surface size is
 * appended when the backend knows it. */
static const uint32_t g_mode_sizes[][2] = {
    { 640, 480 }, { 800, 600 }, { 1024, 768 }, { 1280, 720 }, { 1280, 960 }, { 1920, 1080 },
};
static uint32_t mode_count(void) {
    int w = 0, h = 0;
    wgpu_backend_surface_size(&w, &h);
    return (uint32_t)(sizeof g_mode_sizes / sizeof *g_mode_sizes) * 2 + (w > 0 && h > 0 ? 2 : 0);
}
static int32_t d3d_QueryInterface(struct IDirect3D8 *o, const struct _GUID * const g, void **out) {
    (void)g; if (!out) return HR_INVALIDCALL; *out = o; obj_addref(o); return HR_OK;
}
static uint32_t d3d_AddRef(struct IDirect3D8 *o) { return obj_addref(o); }
static uint32_t d3d_Release(struct IDirect3D8 *o) {
    RdrD3D *d = (RdrD3D *)o;
    LOGI("IGI2_RENDERER_V2 IDirect3D8::Release refs=%d", d->refs);
    if (--d->refs > 0) return (uint32_t)d->refs;
    d->refs = 0;   /* leaked on purpose: devices name it, and the game drains the count */
    return 0;
}
static int32_t d3d_RegisterSoftwareDevice(struct IDirect3D8 *o, void *p) {
    (void)o;(void)p; log_once("software devices"); return HR_NOTAVAILABLE;
}
static unsigned int d3d_GetAdapterCount(struct IDirect3D8 *o) { (void)o; LOGI("IGI2_RENDERER_V2 GetAdapterCount -> 1"); return 1; }
static int32_t d3d_GetAdapterIdentifier(struct IDirect3D8 *o, unsigned int adapter, uint32_t flags,
                                        struct _D3DADAPTER_IDENTIFIER8 *id) {
    (void)o; LOGI("IGI2_RENDERER_V2 GetAdapterIdentifier adapter=%u flags=%u id=%p", adapter, flags, (void *)id);
    if (!id || adapter) return HR_INVALIDCALL;
    memset(id, 0, sizeof *id);
    /* Both strings are strcpy'd into 128-byte game fields. No vendor
     * impersonation: 4153/4139 would take SiS/overlay quirks, and claiming a
     * GeForce would claim shader paths this renderer does not run. */
    strcpy(id->Driver, "igi2_wgpu");
    strcpy(id->Description, "IGI 2 Android wgpu Direct3D 8");
    id->VendorId = 0; id->DeviceId = 1; id->Revision = 1;
    id->DeviceIdentifier.Data1 = 0x49474932u;   /* "IGI2" */
    id->DeviceIdentifier.Data2 = 0x4433; id->DeviceIdentifier.Data3 = 0x4438;
    id->DeviceIdentifier.Data4[0] = 1;
    return HR_OK;
}
static unsigned int d3d_GetAdapterModeCount(struct IDirect3D8 *o, unsigned int adapter) {
    (void)o; LOGI("IGI2_RENDERER_V2 GetAdapterModeCount adapter=%u -> %u", adapter, adapter ? 0 : mode_count()); return adapter ? 0 : mode_count();
}
static int32_t d3d_EnumAdapterModes(struct IDirect3D8 *o, unsigned int adapter, unsigned int i,
                                    struct _D3DDISPLAYMODE *m) {
    (void)o;
    LOGI("IGI2_RENDERER_V2 EnumAdapterModes adapter=%u index=%u mode=%p", adapter, i, (void *)m);
    if (!m || adapter || i >= mode_count()) return HR_INVALIDCALL;
    uint32_t fixed = (uint32_t)(sizeof g_mode_sizes / sizeof *g_mode_sizes);
    int w = 0, h = 0;
    wgpu_backend_surface_size(&w, &h);
    m->RefreshRate = 60;
    m->Format = (i & 1) ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
    if (i / 2 < fixed) { m->Width = g_mode_sizes[i / 2][0]; m->Height = g_mode_sizes[i / 2][1]; }
    else { m->Width = (uint32_t)w; m->Height = (uint32_t)h; }
    return HR_OK;
}
static int32_t d3d_GetAdapterDisplayMode(struct IDirect3D8 *o, unsigned int adapter, struct _D3DDISPLAYMODE *m) {
    (void)o;
    if (!m || adapter) return HR_INVALIDCALL;
    int w = 0, h = 0;
    wgpu_backend_surface_size(&w, &h);
    m->Width = w > 0 ? (uint32_t)w : 640; m->Height = h > 0 ? (uint32_t)h : 480;
    m->RefreshRate = 60; m->Format = D3DFMT_X8R8G8B8;
    return HR_OK;
}
static int32_t d3d_CheckDeviceType(struct IDirect3D8 *o, unsigned int a, enum _D3DDEVTYPE t,
                                   enum _D3DFORMAT display, enum _D3DFORMAT back, int windowed) {
    (void)o;(void)display;(void)back;(void)windowed;
    return !a && t == D3DDEVTYPE_HAL ? HR_OK : HR_NOTAVAILABLE;
}
static int32_t d3d_CheckDeviceFormat(struct IDirect3D8 *o, unsigned int a, enum _D3DDEVTYPE t,
                                     enum _D3DFORMAT adapter_fmt, uint32_t usage, enum _D3DRESOURCETYPE rtype,
                                     enum _D3DFORMAT fmt) {
    (void)o; LOGI("IGI2_RENDERER_V2 CheckDeviceFormat adapter=%u type=%d adapter_fmt=%d usage=%u rtype=%d fmt=%d", a, t, adapter_fmt, usage, rtype, fmt);
    if (a || t != D3DDEVTYPE_HAL) return HR_NOTAVAILABLE;
    if (rtype == D3DRTYPE_VOLUME || rtype == D3DRTYPE_VOLUMETEXTURE) return HR_NOTAVAILABLE;
    switch (fmt) {
    case D3DFMT_A8R8G8B8: case D3DFMT_X8R8G8B8: case D3DFMT_R8G8B8: case D3DFMT_R5G6B5:
    case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5: case D3DFMT_A4R4G4B4: case D3DFMT_X4R4G4B4:
    case D3DFMT_A8: case D3DFMT_L8: case D3DFMT_A8L8: case D3DFMT_P8:
    case D3DFMT_DXT1: case D3DFMT_DXT2: case D3DFMT_DXT3: case D3DFMT_DXT4: case D3DFMT_DXT5:
    case D3DFMT_D24S8: case D3DFMT_D24X8: case D3DFMT_D16: case D3DFMT_D32:
    case D3DFMT_INDEX16: case D3DFMT_INDEX32: case D3DFMT_VERTEXDATA:
        return HR_OK;   /* D24S8 first in the game's search, and what wgpu gives us */
    default:
        return HR_NOTAVAILABLE;
    }
}
static int32_t d3d_CheckDeviceMultiSampleType(struct IDirect3D8 *o, unsigned int a, enum _D3DDEVTYPE t,
                                              enum _D3DFORMAT fmt, int windowed, enum _D3DMULTISAMPLE_TYPE ms) {
    (void)o; LOGI("IGI2_RENDERER_V2 CheckDeviceMultiSampleType adapter=%u type=%d fmt=%d windowed=%d ms=%d", a, t, fmt, windowed, ms);
    /* Failing for >= 2 is load-bearing: success all the way up the game's
     * ladder concludes 14x antialiasing. */
    return !a && t == D3DDEVTYPE_HAL && (int)ms < 2 ? HR_OK : HR_NOTAVAILABLE;
}
static int32_t d3d_CheckDepthStencilMatch(struct IDirect3D8 *o, unsigned int a, enum _D3DDEVTYPE t,
                                          enum _D3DFORMAT adapter_fmt, enum _D3DFORMAT rt, enum _D3DFORMAT ds) {
    (void)o;(void)adapter_fmt;(void)rt;(void)ds;
    return !a && t == D3DDEVTYPE_HAL ? HR_OK : HR_NOTAVAILABLE;
}
static int32_t d3d_GetDeviceCaps(struct IDirect3D8 *o, unsigned int a, enum _D3DDEVTYPE t, struct _D3DCAPS8 *c) {
    (void)o;(void)t;
    if (!c || a) return HR_INVALIDCALL;
    fill_caps(c); return HR_OK;
}
static struct HMONITOR__ *d3d_GetAdapterMonitor(struct IDirect3D8 *o, unsigned int a) {
    (void)o; (void)a; return NULL;
}
static int32_t d3d_CreateDevice(struct IDirect3D8 *o, unsigned int adapter, enum _D3DDEVTYPE type,
                                struct HWND__ *hwnd, uint32_t behavior,
                                struct _D3DPRESENT_PARAMETERS_ *p, struct IDirect3DDevice8 **out) {
    LOGI("IGI2_RENDERER_V2 CreateDevice entry adapter=%u type=%d hwnd=%p behavior=%x params=%p out=%p", adapter, type, (void *)hwnd, behavior, (void *)p, (void *)out);
    if (!p || !out || adapter || type != D3DDEVTYPE_HAL) return HR_NOTAVAILABLE;
    RdrDev *d = calloc(1, sizeof *d);
    if (!d) return HR_OUTOFMEMORY;
    d->lpVtbl = &g_dev_vtbl; d->refs = 1; d->d3d = o;
    d->width = p->BackBufferWidth ? p->BackBufferWidth : 640;
    d->height = p->BackBufferHeight ? p->BackBufferHeight : 480;
    d->backbuffer_format = p->BackBufferFormat ? (uint32_t)p->BackBufferFormat : (uint32_t)D3DFMT_X8R8G8B8;
    d->depth_format = p->EnableAutoDepthStencil ? (uint32_t)p->AutoDepthStencilFormat : 0;
    d->hwnd = hwnd ? hwnd : p->hDeviceWindow;   /* NULL on Android, and accepted */
    d->behavior = behavior;
    dev_make_targets(d);
    dev_default_state(d);
    g_n_devices++;
    /* Succeeds on the first (mixed vertex processing) attempt, and even with
     * no wgpu surface: draws record, Present drops the frame and says so. */
    LOGI("IGI2_RENDERER_V1 device=%llu CreateDevice %ux%u fmt=%u depth=%u windowed=%d behavior=%x wgpu=%d",
         (unsigned long long)g_n_devices, d->width, d->height, d->backbuffer_format, d->depth_format,
         p->Windowed, behavior, wgpu_backend_is_wgpu());
    *out = (struct IDirect3DDevice8 *)d;
    return HR_OK;
}
static struct IDirect3D8Vtbl g_d3d_vtbl = {
    .QueryInterface = d3d_QueryInterface, .AddRef = d3d_AddRef, .Release = d3d_Release,
    .RegisterSoftwareDevice = d3d_RegisterSoftwareDevice, .GetAdapterCount = d3d_GetAdapterCount,
    .GetAdapterIdentifier = d3d_GetAdapterIdentifier, .GetAdapterModeCount = d3d_GetAdapterModeCount,
    .EnumAdapterModes = d3d_EnumAdapterModes, .GetAdapterDisplayMode = d3d_GetAdapterDisplayMode,
    .CheckDeviceType = d3d_CheckDeviceType, .CheckDeviceFormat = d3d_CheckDeviceFormat,
    .CheckDeviceMultiSampleType = d3d_CheckDeviceMultiSampleType,
    .CheckDepthStencilMatch = d3d_CheckDepthStencilMatch, .GetDeviceCaps = d3d_GetDeviceCaps,
    .GetAdapterMonitor = d3d_GetAdapterMonitor, .CreateDevice = d3d_CreateDevice,
};

struct IDirect3D8 *Igi2_Direct3DCreate8(unsigned int sdkVersion) {
    RdrD3D *d = calloc(1, sizeof *d);
    if (!d) return NULL;
    d->lpVtbl = &g_d3d_vtbl; d->refs = 1;
    LOGI("IGI2_RENDERER_V1 Direct3DCreate8(%u) modes=%u wgpu=%d", sdkVersion, mode_count(),
         wgpu_backend_is_wgpu());
    return (struct IDirect3D8 *)d;
}

/* ------------------------------------------------------------------ D3DX minimum
 * Signatures are include/android_globals.h's, taken from the call sites.
 * Image decode is ours: TGA (the game's own format, uncompressed and RLE,
 * colour-mapped/grey/true-colour), BMP and DDS (including DXT, via the
 * converter above). JPEG and PNG report their real dimensions but decode to
 * a loud magenta placeholder -- no JPEG/PNG decoder is in this tree, and
 * failing the create would abort the game instead. */

typedef struct { void *lpVtbl; int32_t refs; uint8_t *data; uint32_t size; } RdrD3dxBuffer;
static int32_t d3dxbuf_QueryInterface(struct ID3DXBuffer *o, const struct _GUID * const g, void **out) {
    (void)g; if (!out) return HR_INVALIDCALL; *out = o; obj_addref(o); return HR_OK;
}
static uint32_t d3dxbuf_AddRef(struct ID3DXBuffer *o) { return obj_addref(o); }
static uint32_t d3dxbuf_Release(struct ID3DXBuffer *o) {
    RdrD3dxBuffer *b = (RdrD3dxBuffer *)o;
    if (--b->refs > 0) return (uint32_t)b->refs;
    free(b->data); free(b); return 0;
}
static void *d3dxbuf_GetBufferPointer(struct ID3DXBuffer *o) { return ((RdrD3dxBuffer *)o)->data; }
static uint32_t d3dxbuf_GetBufferSize(struct ID3DXBuffer *o) { return ((RdrD3dxBuffer *)o)->size; }
static struct ID3DXBufferVtbl g_d3dxbuf_vtbl = {
    .QueryInterface = d3dxbuf_QueryInterface, .AddRef = d3dxbuf_AddRef, .Release = d3dxbuf_Release,
    .GetBufferPointer = d3dxbuf_GetBufferPointer, .GetBufferSize = d3dxbuf_GetBufferSize,
};
static struct ID3DXBuffer *d3dx_buffer_new(const void *data, uint32_t size) {
    RdrD3dxBuffer *b = calloc(1, sizeof *b);
    if (!b) return NULL;
    b->lpVtbl = &g_d3dxbuf_vtbl; b->refs = 1; b->size = size;
    b->data = malloc(size ? size : 1);
    if (b->data && data) memcpy(b->data, data, size);
    return (struct ID3DXBuffer *)b;
}

int D3DXAssembleShader(const void *pSrcData, unsigned int nSrcDataLen, unsigned int nFlags,
                       struct ID3DXBuffer **ppConstants, struct ID3DXBuffer **ppShader,
                       struct ID3DXBuffer **ppErrorMsgs) {
    (void)nFlags;
    if (ppConstants) *ppConstants = NULL;
    if (ppErrorMsgs) *ppErrorMsgs = NULL;
    if (!pSrcData || !ppShader) return (int)HR_INVALIDCALL;
    /* No assembler: the source text travels behind a magic header and
     * CreateVertexShader stores it. Terrain/water abort on a zero handle,
     * so this must succeed and say plainly what it did. */
    uint8_t *blob = malloc((size_t)nSrcDataLen + 12);
    if (!blob) return (int)HR_OUTOFMEMORY;
    memcpy(blob, RDR_SHADER_SOURCE_MAGIC, 8);
    memcpy(blob + 8, &nSrcDataLen, 4);
    memcpy(blob + 12, pSrcData, nSrcDataLen);
    *ppShader = d3dx_buffer_new(blob, nSrcDataLen + 12);
    free(blob);
    log_once("D3DXAssembleShader stores source text, no vs.1.1 assembler");
    return *ppShader ? 0 : (int)HR_OUTOFMEMORY;
}

int D3DXCheckTextureRequirements(struct IDirect3DDevice8 *ptDevice, unsigned int *pnWidth,
                                 unsigned int *pnHeight, unsigned int *pnNumMipLevels,
                                 unsigned int nUsage, enum _D3DFORMAT *peFormat, enum _D3DPOOL ePool) {
    (void)ptDevice; (void)nUsage; (void)ePool;
    if (pnWidth && *pnWidth > 4096) *pnWidth = 4096;
    if (pnHeight && *pnHeight > 4096) *pnHeight = 4096;
    if (pnNumMipLevels && *pnNumMipLevels > 14) *pnNumMipLevels = 14;
    /* Rewriting DXT1 sends the game down its uncompressed branch, which is
     * the one whose pixels we can be handed. NPOT sizes are kept: wgpu
     * samples them and caps claim no power-of-two restriction. */
    if (peFormat && format_is_dxt((uint32_t)*peFormat)) *peFormat = D3DFMT_A8R8G8B8;
    return 0;
}

static uint32_t rd16(const uint8_t *p) { return p[0] | (uint32_t)p[1] << 8; }
static uint32_t rd32(const uint8_t *p) { return rd16(p) | rd16(p + 2) << 16; }

typedef struct { uint32_t w, h; int file_format; uint8_t *rgba; } RdrImage;

static int decode_tga(const uint8_t *p, uint32_t n, RdrImage *im) {
    if (n < 18) return 0;
    uint32_t idlen = p[0], cmap = p[1], type = p[2];
    uint32_t cmap_len = rd16(p + 5), cmap_depth = p[7];
    uint32_t w = rd16(p + 12), h = rd16(p + 14), depth = p[16], desc = p[17];
    if (!w || !h || w > 8192 || h > 8192) return 0;
    if (type != 1 && type != 2 && type != 3 && type != 9 && type != 10 && type != 11) return 0;
    im->w = w; im->h = h; im->file_format = 2;
    const uint8_t *q = p + 18 + idlen;
    const uint8_t *pal = NULL;
    if (cmap) { pal = q; q += (size_t)cmap_len * ((cmap_depth + 7) / 8); }
    if (q > p + n) return 1;   /* dimensions only */
    uint32_t bpp = (depth + 7) / 8;
    if (!bpp || bpp > 4) return 1;
    uint8_t *rgba = calloc((size_t)w * h, 4);
    if (!rgba) return 1;
    uint32_t total = w * h, done = 0;
    int rle = type >= 9;
    while (done < total && q < p + n) {
        uint32_t count = 1;
        int repeat = 0;
        if (rle) { count = (*q & 0x7F) + 1; repeat = (*q & 0x80) != 0; q++; }
        else count = total - done;
        for (uint32_t i = 0; i < count && done < total; i++) {
            if (q + bpp > p + n) { done = total; break; }
            const uint8_t *s = q;
            if (!repeat || i == 0) { /* s is this pixel */ }
            uint8_t px[4] = { 0, 0, 0, 255 };
            if (type == 1 || type == 9) {
                uint32_t idx = bpp == 1 ? s[0] : rd16(s);
                if (pal && idx < cmap_len) {
                    const uint8_t *e = pal + (size_t)idx * ((cmap_depth + 7) / 8);
                    px[0] = e[2]; px[1] = e[1]; px[2] = e[0];
                    if (cmap_depth == 32) px[3] = e[3];
                }
            } else if (type == 3 || type == 11) {
                px[0] = px[1] = px[2] = s[0];
                if (depth == 16) px[3] = s[1];
            } else if (depth == 16 || depth == 15) {
                uint16_t v = (uint16_t)rd16(s);
                px[0] = (uint8_t)(((v >> 10) & 31) * 255 / 31);
                px[1] = (uint8_t)(((v >> 5) & 31) * 255 / 31);
                px[2] = (uint8_t)((v & 31) * 255 / 31);
                px[3] = depth == 16 && !(v & 0x8000) && (desc & 0xF) ? 0 : 255;
            } else {
                px[0] = s[2]; px[1] = s[1]; px[2] = s[0];
                if (depth == 32) px[3] = s[3];
            }
            /* Bit 5 of the descriptor: rows run top-down instead of bottom-up. */
            uint32_t x = done % w, y = done / w;
            if (!(desc & 0x20)) y = h - 1 - y;
            if (desc & 0x10) x = w - 1 - x;
            memcpy(rgba + ((size_t)y * w + x) * 4, px, 4);
            done++;
            if (!repeat) q += bpp;
        }
        if (rle && repeat) q += bpp;
    }
    im->rgba = rgba;
    return 1;
}
static int decode_bmp(const uint8_t *p, uint32_t n, RdrImage *im) {
    if (n < 54 || p[0] != 'B' || p[1] != 'M') return 0;
    uint32_t off = rd32(p + 10);
    int32_t w = (int32_t)rd32(p + 18), h = (int32_t)rd32(p + 22);
    uint32_t depth = rd16(p + 28), compression = rd32(p + 30);
    if (w <= 0 || !h || w > 8192 || h > 8192 || h < -8192) return 0;
    int top_down = h < 0;
    if (h < 0) h = -h;
    im->w = (uint32_t)w; im->h = (uint32_t)h; im->file_format = 0;
    if (compression || (depth != 24 && depth != 32)) return 1;
    uint32_t bpp = depth / 8, pitch = (((uint32_t)w * depth + 31) / 32) * 4;
    uint8_t *rgba = calloc((size_t)w * h, 4);
    if (!rgba) return 1;
    for (int32_t y = 0; y < h; y++) {
        const uint8_t *s = p + off + (size_t)(top_down ? y : h - 1 - y) * pitch;
        if (s + (size_t)w * bpp > p + n) break;
        for (int32_t x = 0; x < w; x++) {
            uint8_t *o = rgba + ((size_t)y * w + x) * 4;
            o[0] = s[x*bpp+2]; o[1] = s[x*bpp+1]; o[2] = s[x*bpp];
            o[3] = depth == 32 ? s[x*bpp+3] : 255;
        }
    }
    im->rgba = rgba;
    return 1;
}
static int decode_dds(const uint8_t *p, uint32_t n, RdrImage *im) {
    if (n < 128 || memcmp(p, "DDS ", 4)) return 0;
    uint32_t h = rd32(p + 12), w = rd32(p + 16);
    if (!w || !h || w > 8192 || h > 8192) return 0;
    im->w = w; im->h = h; im->file_format = 4;
    uint32_t pf_flags = rd32(p + 80), fourcc = rd32(p + 84), bits = rd32(p + 88);
    uint32_t fmt = 0;
    if (pf_flags & 4) fmt = fourcc;   /* DDPF_FOURCC: DXTn words match D3DFMT_DXTn */
    else fmt = bits == 32 ? (uint32_t)D3DFMT_A8R8G8B8 : bits == 24 ? (uint32_t)D3DFMT_R8G8B8
             : bits == 16 ? (uint32_t)D3DFMT_R5G6B5 : 0;
    if (!fmt) return 1;
    uint8_t *rgba = calloc((size_t)w * h, 4);
    if (!rgba) return 1;
    uint32_t pitch = format_is_dxt(fmt) ? level_pitch(fmt, w) : w * format_bpp(fmt) / 8;
    if (128 + (size_t)pitch * level_rows(fmt, h) <= n &&
        texture_to_rgba8(fmt, p + 128, pitch, w, h, rgba, NULL))
        im->rgba = rgba;
    else free(rgba);
    return 1;
}
static int probe_jpeg_png(const uint8_t *p, uint32_t n, RdrImage *im) {
    if (n >= 24 && !memcmp(p, "\x89PNG", 4)) {
        im->w = (uint32_t)p[16] << 24 | (uint32_t)p[17] << 16 | (uint32_t)p[18] << 8 | p[19];
        im->h = (uint32_t)p[20] << 24 | (uint32_t)p[21] << 16 | (uint32_t)p[22] << 8 | p[23];
        im->file_format = 3;
        return im->w && im->h;
    }
    if (n >= 4 && p[0] == 0xFF && p[1] == 0xD8) {
        uint32_t i = 2;
        while (i + 9 < n) {
            if (p[i] != 0xFF) { i++; continue; }
            uint32_t marker = p[i + 1];
            uint32_t len = (uint32_t)p[i + 2] << 8 | p[i + 3];
            if (marker >= 0xC0 && marker <= 0xCF && marker != 0xC4 && marker != 0xC8 && marker != 0xCC) {
                im->h = (uint32_t)p[i + 5] << 8 | p[i + 6];
                im->w = (uint32_t)p[i + 7] << 8 | p[i + 8];
                im->file_format = 1;
                return im->w && im->h;
            }
            if (len < 2) break;
            i += 2 + len;
        }
    }
    return 0;
}
static int decode_image(const void *data, uint32_t n, RdrImage *im) {
    memset(im, 0, sizeof *im);
    if (!data || !n) return 0;
    const uint8_t *p = data;
    if (decode_dds(p, n, im) || decode_bmp(p, n, im) || probe_jpeg_png(p, n, im) || decode_tga(p, n, im)) {
        if (!im->rgba && im->w && im->h) {
            LOGW("IGI2_RENDERER_V1 image %ux%u format=%d not decoded (no JPEG/PNG decoder); magenta",
                 im->w, im->h, im->file_format);
            im->rgba = malloc((size_t)im->w * im->h * 4);
            if (im->rgba)
                for (size_t i = 0; i < (size_t)im->w * im->h; i++)
                    memcpy(im->rgba + 4 * i, "\xFF\x00\xFF\xFF", 4);
        }
        return im->w && im->h;
    }
    return 0;
}
static void image_info_fill(const RdrImage *im, D3DXIMAGE_INFO *info) {
    if (!info) return;
    memset(info, 0, sizeof *info);
    info->Width = im->w; info->Height = im->h; info->Depth = 1; info->MipLevels = 1;
    info->Format = D3DFMT_A8R8G8B8;
    info->ResourceType = D3DRTYPE_TEXTURE;
    info->ImageFileFormat = (enum _D3DXIMAGE_FILEFORMAT)im->file_format;
}
/* Used by runtime/libraries.c's Android D3DXGetImageInfoFromFileInMemory. */
int igi2_renderer_image_info(const void *data, unsigned int n, D3DXIMAGE_INFO *info) {
    RdrImage im;
    if (!decode_image(data, n, &im)) return (int)HR_INVALIDCALL;
    image_info_fill(&im, info);
    free(im.rgba);
    return 0;
}

int D3DXLoadSurfaceFromMemory(struct IDirect3DSurface8 *ptDestSurface,
                              const PALETTEENTRY *ptDestPalette, const RECT *ptDestRect,
                              const void *pSrcMemory, enum _D3DFORMAT eSrcFormat,
                              unsigned int nSrcPitch, const PALETTEENTRY *ptSrcPalette,
                              const RECT *ptSrcRect, unsigned int nFilter, unsigned int nColorKey) {
    (void)ptDestPalette; (void)ptSrcPalette; (void)nFilter; (void)nColorKey;
    RdrSurf *dst = (RdrSurf *)ptDestSurface;
    if (!dst || !pSrcMemory) return (int)HR_INVALIDCALL;
    uint32_t sw = ptSrcRect ? (uint32_t)(ptSrcRect->right - ptSrcRect->left) : dst->w;
    uint32_t sh = ptSrcRect ? (uint32_t)(ptSrcRect->bottom - ptSrcRect->top) : dst->h;
    if (!sw || !sh || sw > 8192 || sh > 8192) return (int)HR_INVALIDCALL;
    const uint8_t *src = pSrcMemory;
    if (ptSrcRect && !format_is_dxt((uint32_t)eSrcFormat))
        src += (size_t)ptSrcRect->top * nSrcPitch + (size_t)ptSrcRect->left * format_bpp((uint32_t)eSrcFormat) / 8;
    uint8_t *rgba = malloc((size_t)sw * sh * 4);
    if (!rgba) return (int)HR_OUTOFMEMORY;
    if (!texture_to_rgba8((uint32_t)eSrcFormat, src, nSrcPitch, sw, sh, rgba, NULL))
        memset(rgba, 255, (size_t)sw * sh * 4);
    uint32_t dw = ptDestRect ? (uint32_t)(ptDestRect->right - ptDestRect->left) : dst->w;
    uint32_t dh = ptDestRect ? (uint32_t)(ptDestRect->bottom - ptDestRect->top) : dst->h;
    uint8_t *mem = dst->mem;
    if (ptDestRect && !format_is_dxt(dst->format))
        mem += (size_t)ptDestRect->top * dst->pitch + (size_t)ptDestRect->left * format_bpp(dst->format) / 8;
    rgba8_to_surface(rgba, sw, sh, mem, dst->format, dst->pitch,
                     dw <= dst->w ? dw : dst->w, dh <= dst->h ? dh : dst->h);
    free(rgba);
    surf_touch(dst);
    return 0;
}
int D3DXLoadSurfaceFromFileInMemory(struct IDirect3DSurface8 *ptDestSurface,
                                    const PALETTEENTRY *ptDestPalette, const RECT *ptDestRect,
                                    const void *pSrcData, unsigned int nSrcDataSize,
                                    const RECT *ptSrcRect, unsigned int nFilter,
                                    unsigned int nColorKey, D3DXIMAGE_INFO *ptSrcInfo) {
    (void)ptDestPalette; (void)ptSrcRect; (void)nFilter; (void)nColorKey;
    RdrSurf *dst = (RdrSurf *)ptDestSurface;
    RdrImage im;
    if (!dst || !decode_image(pSrcData, nSrcDataSize, &im)) return (int)HR_INVALIDCALL;
    image_info_fill(&im, ptSrcInfo);
    uint32_t dw = ptDestRect ? (uint32_t)(ptDestRect->right - ptDestRect->left) : dst->w;
    uint32_t dh = ptDestRect ? (uint32_t)(ptDestRect->bottom - ptDestRect->top) : dst->h;
    rgba8_to_surface(im.rgba, im.w, im.h, dst->mem, dst->format, dst->pitch,
                     dw <= dst->w ? dw : dst->w, dh <= dst->h ? dh : dst->h);
    free(im.rgba);
    surf_touch(dst);
    return 0;
}
int D3DXCreateTextureFromFileInMemoryEx(struct IDirect3DDevice8 *ptDevice, const void *pSrcData,
                                        unsigned int nSrcDataSize, unsigned int nWidth,
                                        unsigned int nHeight, unsigned int nMipLevels,
                                        unsigned int nUsage, enum _D3DFORMAT eFormat,
                                        enum _D3DPOOL ePool, unsigned int nFilter,
                                        unsigned int nMipFilter, unsigned int nColorKey,
                                        D3DXIMAGE_INFO *ptSrcInfo, PALETTEENTRY *ptPalette,
                                        struct IDirect3DTexture8 **ppTexture) {
    (void)nFilter; (void)nMipFilter; (void)nColorKey; (void)ptPalette;
    if (!ppTexture) return (int)HR_INVALIDCALL;
    *ppTexture = NULL;
    RdrImage im;
    if (!decode_image(pSrcData, nSrcDataSize, &im)) return (int)HR_INVALIDCALL;
    image_info_fill(&im, ptSrcInfo);
    uint32_t w = nWidth && nWidth != 0xFFFFFFFFu ? nWidth : im.w;
    uint32_t h = nHeight && nHeight != 0xFFFFFFFFu ? nHeight : im.h;
    uint32_t levels = nMipLevels == 0xFFFFFFFFu ? 0 : nMipLevels;   /* -1: full chain */
    uint32_t fmt = format_is_dxt((uint32_t)eFormat) ? (uint32_t)D3DFMT_A8R8G8B8 : (uint32_t)eFormat;
    RdrTex *t = tex_new((RdrDev *)ptDevice, 0, w, h, levels, nUsage, fmt, (uint32_t)ePool);
    if (!t) { free(im.rgba); return (int)HR_OUTOFMEMORY; }
    /* Box-filtered mip chain from the decoded image, nearest to each level. */
    uint8_t *cur = im.rgba;
    uint32_t cw = im.w, ch = im.h;
    for (uint32_t l = 0; l < t->levels; l++) {
        rgba8_to_surface(cur, cw, ch, t->mem[0][l], t->format, t->pitch[l], t->lw[l], t->lh[l]);
        if (l + 1 >= t->levels || (cw == 1 && ch == 1)) continue;
        uint32_t nw = cw > 1 ? cw / 2 : 1, nh = ch > 1 ? ch / 2 : 1;
        uint8_t *next = malloc((size_t)nw * nh * 4);
        if (!next) break;
        for (uint32_t y = 0; y < nh; y++)
            for (uint32_t x = 0; x < nw; x++)
                for (int k = 0; k < 4; k++) {
                    uint32_t x2 = 2 * x + 1 < cw ? 2 * x + 1 : cw - 1;
                    uint32_t y2 = 2 * y + 1 < ch ? 2 * y + 1 : ch - 1;
                    next[((size_t)y * nw + x) * 4 + k] = (uint8_t)(
                        (cur[((size_t)(2*y) * cw + 2*x) * 4 + k] + cur[((size_t)(2*y) * cw + x2) * 4 + k] +
                         cur[((size_t)y2 * cw + 2*x) * 4 + k] + cur[((size_t)y2 * cw + x2) * 4 + k] + 2) / 4);
                }
        if (cur != im.rgba) free(cur);
        cur = next; cw = nw; ch = nh;
    }
    if (cur != im.rgba) free(cur);
    free(im.rgba);
    t->version++;
    *ppTexture = (struct IDirect3DTexture8 *)t;
    return 0;
}

int D3DXMatrixMultiply(struct _D3DMATRIX *ptOut, const struct _D3DMATRIX *ptA, const struct _D3DMATRIX *ptB) {
    if (ptOut && ptA && ptB) mat_mul((const float *)ptA->m, (const float *)ptB->m, (float *)ptOut->m);
    return 0;
}
int D3DXMatrixTranspose(struct _D3DMATRIX *ptOut, const struct _D3DMATRIX *ptIn) {
    if (!ptOut || !ptIn) return 0;
    float t[16];
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) t[j * 4 + i] = ptIn->m[i][j];
    memcpy(ptOut->m, t, sizeof t);
    return 0;
}
int D3DXMatrixInverse(struct _D3DMATRIX *ptOut, float *pvDeterminant, const struct _D3DMATRIX *ptIn) {
    if (!ptOut || !ptIn) return 0;
    double a[4][8];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 8; j++) a[i][j] = j < 4 ? ptIn->m[i][j] : (j - 4 == i);
    double det = 1;
    for (int col = 0; col < 4; col++) {
        int pivot = col;
        for (int r = col + 1; r < 4; r++) if (fabs(a[r][col]) > fabs(a[pivot][col])) pivot = r;
        if (fabs(a[pivot][col]) < 1e-12) {
            memset(ptOut, 0, sizeof *ptOut);
            for (int i = 0; i < 4; i++) ptOut->m[i][i] = 1.f;
            if (pvDeterminant) *pvDeterminant = 0;
            return 0;
        }
        if (pivot != col) {
            for (int j = 0; j < 8; j++) { double t = a[col][j]; a[col][j] = a[pivot][j]; a[pivot][j] = t; }
            det = -det;
        }
        det *= a[col][col];
        double inv = 1.0 / a[col][col];
        for (int j = 0; j < 8; j++) a[col][j] *= inv;
        for (int r = 0; r < 4; r++) {
            if (r == col) continue;
            double f = a[r][col];
            for (int j = 0; j < 8; j++) a[r][j] -= f * a[col][j];
        }
    }
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) ptOut->m[i][j] = (float)a[i][j + 4];
    if (pvDeterminant) *pvDeterminant = (float)det;
    return 0;
}
int D3DXMatrixLookAtLH(struct _D3DMATRIX *ptOut, const D3DXVECTOR3 *ptEye,
                       const D3DXVECTOR3 *ptAt, const D3DXVECTOR3 *ptUp) {
    if (!ptOut || !ptEye || !ptAt || !ptUp) return 0;
    float z[3] = { ptAt->x - ptEye->x, ptAt->y - ptEye->y, ptAt->z - ptEye->z };
    float l = sqrtf(z[0]*z[0] + z[1]*z[1] + z[2]*z[2]);
    if (l > 0) { z[0] /= l; z[1] /= l; z[2] /= l; }
    float x[3] = { ptUp->y * z[2] - ptUp->z * z[1], ptUp->z * z[0] - ptUp->x * z[2],
                   ptUp->x * z[1] - ptUp->y * z[0] };
    l = sqrtf(x[0]*x[0] + x[1]*x[1] + x[2]*x[2]);
    if (l > 0) { x[0] /= l; x[1] /= l; x[2] /= l; }
    float y[3] = { z[1] * x[2] - z[2] * x[1], z[2] * x[0] - z[0] * x[2], z[0] * x[1] - z[1] * x[0] };
    memset(ptOut, 0, sizeof *ptOut);
    ptOut->m[0][0] = x[0]; ptOut->m[0][1] = y[0]; ptOut->m[0][2] = z[0];
    ptOut->m[1][0] = x[1]; ptOut->m[1][1] = y[1]; ptOut->m[1][2] = z[1];
    ptOut->m[2][0] = x[2]; ptOut->m[2][1] = y[2]; ptOut->m[2][2] = z[2];
    ptOut->m[3][0] = -(x[0]*ptEye->x + x[1]*ptEye->y + x[2]*ptEye->z);
    ptOut->m[3][1] = -(y[0]*ptEye->x + y[1]*ptEye->y + y[2]*ptEye->z);
    ptOut->m[3][2] = -(z[0]*ptEye->x + z[1]*ptEye->y + z[2]*ptEye->z);
    ptOut->m[3][3] = 1.f;
    return 0;
}
int D3DXVec4Transform(struct D3DXVECTOR4 *ptOut, const struct D3DXVECTOR4 *ptIn,
                      const struct _D3DMATRIX *ptMatrix) {
    if (!ptOut || !ptIn || !ptMatrix) return 0;
    float v[4] = { ptIn->x, ptIn->y, ptIn->z, ptIn->w }, r[4];
    for (int j = 0; j < 4; j++)
        r[j] = v[0] * ptMatrix->m[0][j] + v[1] * ptMatrix->m[1][j] +
               v[2] * ptMatrix->m[2][j] + v[3] * ptMatrix->m[3][j];
    ptOut->x = r[0]; ptOut->y = r[1]; ptOut->z = r[2]; ptOut->w = r[3];
    return 0;
}

#endif /* Android */
