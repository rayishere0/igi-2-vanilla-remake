/* Recorder -> executor boundary for the Android D3D8 renderer.
 *
 * Adapted from IGI-WEB host/render_cmd.h and host/render_rec.c.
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
 *
 * Difference from IGI-WEB: there is no command queue and no guest memory.
 * The front end (android_d3d8.c) records one frame of self-contained draws
 * on the game thread -- retail presents at the START of the next frame and
 * clears after it, so a wgpu pass cannot be opened in BeginScene -- and the
 * executor (android_d3d8_wgpu.c) replays that frame into the swapchain in
 * Present. Textures are referred to by numeric id only.
 */
#pragma once

#include <stdint.h>

/* One converted vertex. Layout is a contract with the WGSL and the vertex
 * buffer layout in the executor. Colours are D3DCOLOR (ARGB) words. */
typedef struct { float x, y, z, w; uint32_t diffuse, specular; float tc[4][4]; } Igi2CVert;
_Static_assert(sizeof(Igi2CVert) == 88, "Igi2CVert layout");

/* Per-draw uniforms. mvp is the row-major D3D WORLD*VIEW*PROJECTION product;
 * read as a WGSL (column-major) mat4x4 it is exactly the transpose, so
 * u.mvp * pos in WGSL equals the D3D row-vector transform. */
typedef struct {
    float mvp[16];
    float vp[4];            /* D3D viewport x, y, w, h in logical pixels */
    uint32_t flags[4];      /* x: 1 = pre-transformed RHW; y: alpha func (0 = test off);
                               z: specular enable; w: lighting-without-normals fold */
    uint32_t st0[4], st0b[4], st1[4], st1b[4];
    float tfactor[4];
    float misc[4];          /* x: alpha ref 0..1 */
    float mat_diffuse[4];
    float ambient[4];
} Igi2Uniforms;
_Static_assert(sizeof(Igi2Uniforms) == 224, "Igi2Uniforms layout");

/* Everything that selects a wgpu pipeline. topo is a raw WGPUPrimitiveTopology
 * (1 points, 2 lines, 4 triangles) so the recorder need not include webgpu.h. */
typedef struct { uint32_t blend, src, dst, op, zen, zwrite, zfunc, cull, cmask, topo; } Igi2PKey;

typedef struct {
    Igi2PKey key;
    float vp[4];            /* D3D viewport, logical pixels */
    float minz, maxz;
    uint32_t full_viewport; /* clear quads: cover the whole logical target */
    uint32_t slot_id[4];    /* texture ids, 0 = empty (white) */
    uint32_t samp_key[4];
    Igi2Uniforms u;
    uint32_t nverts;
    Igi2CVert *verts;       /* owned by the frame */
} Igi2Draw;

typedef struct {
    uint32_t logical_w, logical_h;  /* back-buffer size the game asked for */
    uint32_t clear_flags;           /* D3DCLEAR_TARGET|ZBUFFER|STENCIL of the frame clear */
    uint32_t clear_color;           /* D3DCOLOR */
    float clear_z;
    uint32_t clear_stencil;
    Igi2Draw *draws;
    uint32_t ndraws;
} Igi2Frame;

/* Executor (android_d3d8_wgpu.c). All return 0 when wgpu is unavailable
 * (including the EGL diagnostic fallback, which cannot render this pipeline). */
int igi2_gpu_upload_texture(uint32_t id, uint32_t levels, const uint32_t w[14], const uint32_t h[14],
                            const uint8_t *rgba /* levels concatenated, w*h*4 each */);
void igi2_gpu_destroy_texture(uint32_t id);
int igi2_gpu_present_frame(const Igi2Frame *frame);
