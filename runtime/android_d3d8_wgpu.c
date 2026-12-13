/* WebGPU executor for the Android Direct3D 8 renderer: owns every GPU object
 * (textures by id, pipelines, samplers, depth buffer, vertex/uniform buffers)
 * and replays one recorded frame into the swapchain.
 *
 * Adapted from IGI-WEB host/render_wgpu.c (the fixed-function WGSL uber
 * shader, pipeline/blend/compare mapping and sampler keys are its logic),
 * cut down to what this port can soundly run today: no render-target
 * surfaces, no readback, no pixel shaders, no BC textures (the front end
 * always hands over RGBA8), and the surface/device come from
 * wgpu_backend.c instead of a Metal layer or a browser canvas.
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <android/log.h>

#include "webgpu/webgpu.h"
#include "webgpu/wgpu.h"
#include "wgpu_backend.h"
#include "android_d3d8_internal.h"

#define LOG_TAG "IGI2-D3D8"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)

/* Two fixed-function texture stages, as in IGI-WEB. Stages 2-3 are bound
 * (so the bind group shape never changes) but not sampled. No fog, no
 * texture transforms, no bump ops: unknown texture ops return arg1. */
static const char *WGSL_FF =
"struct U {\n"
"  mvp: mat4x4<f32>,\n"
"  vp: vec4<f32>,\n"
"  flags: vec4<u32>,\n"
"  st0: vec4<u32>, st0b: vec4<u32>, st1: vec4<u32>, st1b: vec4<u32>,\n"
"  tfactor: vec4<f32>, misc: vec4<f32>, mat_diffuse: vec4<f32>, ambient: vec4<f32>,\n"
"};\n"
"@group(0) @binding(0) var<uniform> u: U;\n"
"@group(1) @binding(0) var tex0: texture_2d<f32>;\n"
"@group(1) @binding(1) var smp0: sampler;\n"
"@group(1) @binding(2) var tex1: texture_2d<f32>;\n"
"@group(1) @binding(3) var smp1: sampler;\n"
"@group(1) @binding(4) var tex2: texture_2d<f32>;\n"
"@group(1) @binding(5) var smp2: sampler;\n"
"@group(1) @binding(6) var tex3: texture_2d<f32>;\n"
"@group(1) @binding(7) var smp3: sampler;\n"
"struct VI { @location(0) pos: vec4<f32>, @location(1) diffuse: u32, @location(2) specular: u32,\n"
"            @location(3) tc0: vec4<f32>, @location(4) tc1: vec4<f32>, @location(5) tc2: vec4<f32>, @location(6) tc3: vec4<f32> };\n"
"struct VO { @builtin(position) pos: vec4<f32>, @location(0) diffuse: vec4<f32>, @location(1) specular: vec4<f32>,\n"
"            @location(2) tc0: vec4<f32>, @location(3) tc1: vec4<f32>, @location(4) tc2: vec4<f32>, @location(5) tc3: vec4<f32> };\n"
"fn d3dcolor(c: u32) -> vec4<f32> { return unpack4x8unorm(c).zyxw; }\n"
"@vertex fn vs(v: VI) -> VO {\n"
"  var o: VO;\n"
"  if (u.flags.x == 1u) {\n"
"    let w = select(1.0 / v.pos.w, 1.0, v.pos.w == 0.0);\n"
"    let nx = (v.pos.x + 0.5 - u.vp.x) / u.vp.z * 2.0 - 1.0;\n"
"    let ny = 1.0 - (v.pos.y + 0.5 - u.vp.y) / u.vp.w * 2.0;\n"
"    o.pos = vec4<f32>(nx * w, ny * w, v.pos.z * w, w);\n"
"  } else {\n"
"    var p = u.mvp * vec4<f32>(v.pos.xyz, 1.0);\n"
"    p.x = p.x + p.w / u.vp.z;\n"
"    p.y = p.y - p.w / u.vp.w;\n"
"    o.pos = p;\n"
"  }\n"
"  o.diffuse = d3dcolor(v.diffuse);\n"
"  if (u.flags.w == 1u) { o.diffuse = clamp(o.diffuse * u.mat_diffuse + u.ambient, vec4<f32>(0.0), vec4<f32>(1.0)); }\n"
"  o.specular = d3dcolor(v.specular);\n"
"  o.tc0 = v.tc0; o.tc1 = v.tc1; o.tc2 = v.tc2; o.tc3 = v.tc3;\n"
"  return o;\n"
"}\n"
"fn alpha_ok(a: f32) -> bool {\n"
"  let r = u.misc.x;\n"
"  switch (u.flags.y) {\n"
"    case 1u: { return false; } case 2u: { return a < r; } case 3u: { return abs(a - r) < 0.002; }\n"
"    case 4u: { return a <= r; } case 5u: { return a > r; } case 6u: { return abs(a - r) >= 0.002; }\n"
"    case 7u: { return a >= r; } default: { return true; }\n"
"  }\n"
"}\n"
"fn arg(a: u32, cur: vec4<f32>, tex: vec4<f32>, dif: vec4<f32>, spc: vec4<f32>) -> vec4<f32> {\n"
"  var v = cur;\n"
"  switch (a & 7u) { case 0u: { v = dif; } case 2u: { v = tex; } case 3u: { v = u.tfactor; } case 4u: { v = spc; } default: {} }\n"
"  if ((a & 0x10u) != 0u) { v = vec4<f32>(1.0) - v; }\n"
"  if ((a & 0x20u) != 0u) { v = vec4<f32>(v.a); }\n"
"  return v;\n"
"}\n"
"fn top(o: u32, a0: vec4<f32>, a1: vec4<f32>, a2: vec4<f32>, cur: vec4<f32>, tex: vec4<f32>, dif: vec4<f32>) -> vec4<f32> {\n"
"  switch (o) {\n"
"    case 2u: { return a1; }  case 3u: { return a2; }\n"
"    case 4u: { return a1 * a2; }  case 5u: { return a1 * a2 * 2.0; }  case 6u: { return a1 * a2 * 4.0; }\n"
"    case 7u: { return a1 + a2; }  case 8u: { return a1 + a2 - 0.5; }  case 9u: { return (a1 + a2 - 0.5) * 2.0; }\n"
"    case 10u: { return a1 - a2; }  case 11u: { return a1 + a2 - a1 * a2; }\n"
"    case 12u: { return mix(a2, a1, dif.a); }  case 13u: { return mix(a2, a1, tex.a); }\n"
"    case 14u: { return mix(a2, a1, u.tfactor.a); }  case 15u: { return a1 + a2 * (1.0 - tex.a); }\n"
"    case 16u: { return mix(a2, a1, cur.a); }\n"
"    case 18u: { return vec4<f32>(a1.rgb + a1.a * a2.rgb, a1.a); }\n"
"    case 19u: { return vec4<f32>(a1.rgb * a2.rgb + vec3<f32>(a1.a), a1.a); }\n"
"    case 20u: { return vec4<f32>((1.0 - a1.a) * a2.rgb + a1.rgb, a1.a); }\n"
"    case 21u: { return vec4<f32>((vec3<f32>(1.0) - a1.rgb) * a2.rgb + vec3<f32>(a1.a), a1.a); }\n"
"    case 24u: { let d = saturate(dot(a1.rgb - 0.5, a2.rgb - 0.5) * 4.0); return vec4<f32>(d); }\n"
"    case 25u: { return a0 + a1 * a2; }\n"
"    case 26u: { return a0 * a1 + (vec4<f32>(1.0) - a0) * a2; }\n"
"    default: { return a1; }\n"
"  }\n"
"}\n"
"fn stage(s: vec4<u32>, sb: vec4<u32>, cur: vec4<f32>, tex: vec4<f32>, dif: vec4<f32>, spc: vec4<f32>) -> vec4<f32> {\n"
"  let c0 = arg(sb.w & 255u, cur, tex, dif, spc);\n"
"  let c = top(s.x, c0, arg(s.y, cur, tex, dif, spc), arg(s.z, cur, tex, dif, spc), cur, tex, dif);\n"
"  var a = cur.a;\n"
"  if (s.w > 1u) {\n"
"    let a0 = arg(sb.w >> 8u, cur, tex, dif, spc);\n"
"    a = top(s.w, a0, arg(sb.x, cur, tex, dif, spc), arg(sb.y, cur, tex, dif, spc), cur, tex, dif).a;\n"
"  }\n"
"  return saturate(vec4<f32>(c.rgb, a));\n"
"}\n"
"@fragment fn fs(i: VO) -> @location(0) vec4<f32> {\n"
"  var cur = i.diffuse;\n"
"  let uv0 = select(i.tc0.xy, i.tc1.xy, u.st0b.z == 1u);\n"
"  let uv1 = select(i.tc0.xy, i.tc1.xy, u.st1b.z == 1u);\n"
"  let tx0 = textureSample(tex0, smp0, uv0);\n"
"  let tx1 = textureSample(tex1, smp1, uv1);\n"
"  if (u.st0.x != 1u) {\n"
"    cur = stage(u.st0, u.st0b, cur, tx0, i.diffuse, i.specular);\n"
"    if (u.st1.x != 1u) { cur = stage(u.st1, u.st1b, cur, tx1, i.diffuse, i.specular); }\n"
"  }\n"
"  if (u.flags.z == 1u) { cur = vec4<f32>(saturate(cur.rgb + i.specular.rgb), cur.a); }\n"
"  if (!alpha_ok(cur.a)) { discard; }\n"
"  return cur;\n"
"}\n";

static WGPUDevice g_dev;
static WGPUQueue g_queue;
static WGPUTextureFormat g_surf_fmt;
static WGPUShaderModule g_shader;
static WGPUBindGroupLayout g_bgl_u, g_bgl_t;
static WGPUPipelineLayout g_pl;
static WGPUTextureView g_white_view;
static WGPUTexture g_white;
static WGPUBindGroup g_white_group;
static WGPUSampler sampler_for(uint32_t key);
static WGPUSampler g_samplers[1024];
static WGPUTexture g_depth;
static WGPUTextureView g_depth_view;
static int g_depth_w, g_depth_h;
/* Grow-only frame buffers; rewritten whole every present. */
static WGPUBuffer g_vbuf, g_ubuf;
static uint64_t g_vbuf_size, g_ubuf_size;
#define USTRIDE 512u   /* >= minUniformBufferOffsetAlignment on baseline WebGPU */

static WGPUStringView sv(const char *s) { return (WGPUStringView){ s, WGPU_STRLEN }; }

/* Textures by front-end id (ids are never reused). */
#define TEX_CAP 8192
typedef struct { uint32_t id, w, h, levels; WGPUTexture tex; WGPUTextureView view; } GTex;
static GTex g_tex[TEX_CAP];

/* Defer GPU resource release by several presents so in-flight Adreno Vulkan
 * command buffers never hit an unmapped VkImage / VkBuffer page fault. */
#define RETIRE_CAP 1024
typedef struct {
    uint64_t frame;
    WGPUTexture tex;
    WGPUTextureView view;
    WGPUBuffer buf;
} GRetired;
static GRetired g_retired[RETIRE_CAP];
static uint32_t g_nretired = 0;
static uint64_t g_present_seq = 0;

static void retire_texture(WGPUTexture tex, WGPUTextureView view) {
    if (!tex && !view) return;
    if (g_nretired < RETIRE_CAP) {
        g_retired[g_nretired++] = (GRetired){ g_present_seq, tex, view, NULL };
    } else {
        if (view) wgpuTextureViewRelease(view);
        if (tex) wgpuTextureRelease(tex);
    }
}

static void retire_buffer(WGPUBuffer buf) {
    if (!buf) return;
    if (g_nretired < RETIRE_CAP) {
        g_retired[g_nretired++] = (GRetired){ g_present_seq, NULL, NULL, buf };
    } else {
        wgpuBufferRelease(buf);
    }
}

static void collect_retired(int force_all) {
    uint32_t keep = 0;
    for (uint32_t i = 0; i < g_nretired; i++) {
        if (force_all || g_present_seq >= g_retired[i].frame + 4) {
            if (g_retired[i].view) wgpuTextureViewRelease(g_retired[i].view);
            if (g_retired[i].tex) wgpuTextureRelease(g_retired[i].tex);
            if (g_retired[i].buf) wgpuBufferRelease(g_retired[i].buf);
        } else {
            g_retired[keep++] = g_retired[i];
        }
    }
    g_nretired = keep;
}

static GTex *tex_slot(uint32_t id, int create) {
    for (uint32_t i = 0, h = id * 2654435761u; i < TEX_CAP; i++) {
        GTex *g = &g_tex[(h + i) & (TEX_CAP - 1)];
        if (g->id == id) return g;
        if (!g->id) { if (create) { g->id = id; return g; } return NULL; }
    }
    return NULL;
}

static int ensure_resources(void) {
    if (g_shader) return 1;
    if (!wgpu_backend_is_wgpu()) return 0;
    wgpuSetLogLevel(WGPULogLevel_Info);
    g_dev = (WGPUDevice)wgpu_backend_device();
    g_queue = (WGPUQueue)wgpu_backend_queue();
    g_surf_fmt = (WGPUTextureFormat)wgpu_backend_surface_format();

    WGPUShaderSourceWGSL src = WGPU_SHADER_SOURCE_WGSL_INIT;
    src.code = sv(WGSL_FF);
    WGPUShaderModuleDescriptor smd = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    smd.nextInChain = &src.chain;
    g_shader = wgpuDeviceCreateShaderModule(g_dev, &smd);
    if (!g_shader) return 0;

    WGPUBindGroupLayoutEntry ue = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    ue.binding = 0;
    ue.visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;
    ue.buffer.type = WGPUBufferBindingType_Uniform;
    ue.buffer.hasDynamicOffset = 1;
    ue.buffer.minBindingSize = sizeof(Igi2Uniforms);
    WGPUBindGroupLayoutDescriptor bd = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    bd.entryCount = 1; bd.entries = &ue;
    g_bgl_u = wgpuDeviceCreateBindGroupLayout(g_dev, &bd);

    WGPUBindGroupLayoutEntry te[8];
    for (int i = 0; i < 8; i++) {
        te[i] = (WGPUBindGroupLayoutEntry)WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        te[i].binding = (uint32_t)i;
        te[i].visibility = WGPUShaderStage_Fragment;
        if (i % 2 == 0) {
            te[i].texture.sampleType = WGPUTextureSampleType_Float;
            te[i].texture.viewDimension = WGPUTextureViewDimension_2D;
        } else {
            te[i].sampler.type = WGPUSamplerBindingType_Filtering;
        }
    }
    bd.entryCount = 8; bd.entries = te;
    g_bgl_t = wgpuDeviceCreateBindGroupLayout(g_dev, &bd);
    WGPUBindGroupLayout ls[2] = { g_bgl_u, g_bgl_t };
    WGPUPipelineLayoutDescriptor pld = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    pld.bindGroupLayoutCount = 2; pld.bindGroupLayouts = ls;
    g_pl = wgpuDeviceCreatePipelineLayout(g_dev, &pld);

    WGPUTextureDescriptor td = WGPU_TEXTURE_DESCRIPTOR_INIT;
    td.size = (WGPUExtent3D){ 1, 1, 1 };
    td.format = WGPUTextureFormat_RGBA8Unorm;
    td.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
    g_white = wgpuDeviceCreateTexture(g_dev, &td);
    g_white_view = wgpuTextureCreateView(g_white, NULL);
    const uint8_t px[4] = { 255, 255, 255, 255 };
    WGPUTexelCopyTextureInfo dst = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    dst.texture = g_white;
    WGPUTexelCopyBufferLayout lay = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    lay.bytesPerRow = 4; lay.rowsPerImage = 1;
    WGPUExtent3D ex = { 1, 1, 1 };
    wgpuQueueWriteTexture(g_queue, &dst, px, 4, &lay, &ex);
    {
        WGPUBindGroupEntry we[8];
        for (int s = 0; s < 4; s++) {
            we[2 * s] = (WGPUBindGroupEntry)WGPU_BIND_GROUP_ENTRY_INIT;
            we[2 * s].binding = (uint32_t)(2 * s);
            we[2 * s].textureView = g_white_view;
            we[2 * s + 1] = (WGPUBindGroupEntry)WGPU_BIND_GROUP_ENTRY_INIT;
            we[2 * s + 1].binding = (uint32_t)(2 * s + 1);
            we[2 * s + 1].sampler = sampler_for(436);
        }
        WGPUBindGroupDescriptor wgd = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
        wgd.layout = g_bgl_t; wgd.entryCount = 8; wgd.entries = we;
        g_white_group = wgpuDeviceCreateBindGroup(g_dev, &wgd);
    }
    LOGI("IGI2_RENDERER_V1 wgpu executor ready, surface format %d", (int)g_surf_fmt);
    return 1;
}

int igi2_gpu_upload_texture(uint32_t id, uint32_t levels, const uint32_t w[14], const uint32_t h[14],
                            const uint8_t *rgba) {
    if (!id || !levels || !w[0] || !h[0] || !ensure_resources()) return 0;
    if (levels > 14) levels = 14;
    GTex *g = tex_slot(id, 1);
    if (!g) { LOGW("texture table full, id %u dropped", id); return 0; }
    if (g->tex && (g->w != w[0] || g->h != h[0] || g->levels != levels)) {
        retire_texture(g->tex, g->view);
        g->tex = NULL; g->view = NULL;
    }
    if (!g->tex) {
        WGPUTextureDescriptor td = WGPU_TEXTURE_DESCRIPTOR_INIT;
        td.size = (WGPUExtent3D){ w[0], h[0], 1 };
        td.mipLevelCount = levels;
        td.format = WGPUTextureFormat_RGBA8Unorm;
        td.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
        g->tex = wgpuDeviceCreateTexture(g_dev, &td);
        if (!g->tex) return 0;
        g->view = wgpuTextureCreateView(g->tex, NULL);
        g->w = w[0]; g->h = h[0]; g->levels = levels;
    }
    LOGI("igi2_gpu_upload_texture id=%u levels=%u w0=%u h0=%u", id, levels, w[0], h[0]);
    const uint8_t *p = rgba;
    for (uint32_t l = 0; l < levels; l++) {
        if (!w[l] || !h[l]) break;
        WGPUTexelCopyTextureInfo dst = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
        dst.texture = g->tex;
        dst.mipLevel = l;
        WGPUTexelCopyBufferLayout lay = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
        lay.bytesPerRow = w[l] * 4;
        lay.rowsPerImage = h[l];
        WGPUExtent3D ex = { w[l], h[l], 1 };
        wgpuQueueWriteTexture(g_queue, &dst, p, (size_t)w[l] * h[l] * 4, &lay, &ex);
        p += (size_t)w[l] * h[l] * 4;
    }
    return 1;
}

void igi2_gpu_destroy_texture(uint32_t id) {
    GTex *g = id ? tex_slot(id, 0) : NULL;
    if (!g || !g->tex) return;
    LOGI("igi2_gpu_destroy_texture id=%u seq=%llu (TEST: keeping alive)", id, (unsigned long long)g_present_seq);
}

static WGPUAddressMode addr_mode(uint32_t m) {
    switch (m) { case 2: return WGPUAddressMode_MirrorRepeat;
                 case 3: case 4: case 5: return WGPUAddressMode_ClampToEdge;
                 default: return WGPUAddressMode_Repeat; }
}
static WGPUSampler sampler_for(uint32_t key) {
    key &= 1023;
    if (g_samplers[key]) return g_samplers[key];
    WGPUSamplerDescriptor sd = WGPU_SAMPLER_DESCRIPTOR_INIT;
    sd.magFilter = (key & 1) ? WGPUFilterMode_Linear : WGPUFilterMode_Nearest;
    sd.minFilter = ((key >> 1) & 1) ? WGPUFilterMode_Linear : WGPUFilterMode_Nearest;
    sd.mipmapFilter = ((key >> 2) & 3) == 2 ? WGPUMipmapFilterMode_Linear : WGPUMipmapFilterMode_Nearest;
    sd.lodMaxClamp = ((key >> 2) & 3) ? 32.f : 0.f;
    sd.addressModeU = addr_mode((key >> 4) & 7);
    sd.addressModeV = addr_mode((key >> 7) & 7);
    g_samplers[key] = wgpuDeviceCreateSampler(g_dev, &sd);
    return g_samplers[key];
}

static WGPUBlendFactor bf(uint32_t b) {
    switch (b) {
    case 1: return WGPUBlendFactor_Zero; case 2: return WGPUBlendFactor_One;
    case 3: return WGPUBlendFactor_Src; case 4: return WGPUBlendFactor_OneMinusSrc;
    case 5: return WGPUBlendFactor_SrcAlpha; case 6: return WGPUBlendFactor_OneMinusSrcAlpha;
    case 7: return WGPUBlendFactor_DstAlpha; case 8: return WGPUBlendFactor_OneMinusDstAlpha;
    case 9: return WGPUBlendFactor_Dst; case 10: return WGPUBlendFactor_OneMinusDst;
    case 11: return WGPUBlendFactor_SrcAlphaSaturated;
    case 12: return WGPUBlendFactor_OneMinusSrcAlpha;  /* BOTHSRCALPHA, approximation */
    case 13: return WGPUBlendFactor_SrcAlpha;          /* BOTHINVSRCALPHA, approximation */
    default: return WGPUBlendFactor_One;
    }
}
static WGPUCompareFunction cmpf(uint32_t f) {
    switch (f) {
    case 1: return WGPUCompareFunction_Never; case 2: return WGPUCompareFunction_Less;
    case 3: return WGPUCompareFunction_Equal; case 4: return WGPUCompareFunction_LessEqual;
    case 5: return WGPUCompareFunction_Greater; case 6: return WGPUCompareFunction_NotEqual;
    case 7: return WGPUCompareFunction_GreaterEqual; default: return WGPUCompareFunction_Always;
    }
}
static WGPUBlendOperation bop(uint32_t o) {
    switch (o) { case 2: return WGPUBlendOperation_Subtract; case 3: return WGPUBlendOperation_ReverseSubtract;
                 case 4: return WGPUBlendOperation_Min; case 5: return WGPUBlendOperation_Max;
                 default: return WGPUBlendOperation_Add; }
}

#define PIPE_CAP 256
static struct { Igi2PKey k; WGPURenderPipeline p; } g_pipes[PIPE_CAP];
static uint32_t g_npipes;

static WGPURenderPipeline pipeline_for(const Igi2PKey *k) {
    for (uint32_t i = 0; i < g_npipes; i++)
        if (!memcmp(&g_pipes[i].k, k, sizeof *k)) return g_pipes[i].p;
    if (g_npipes == PIPE_CAP) { LOGW("pipeline cache full"); return g_pipes[0].p; }
    WGPUVertexAttribute at[7];
    const WGPUVertexFormat fmts[7] = { WGPUVertexFormat_Float32x4, WGPUVertexFormat_Uint32,
        WGPUVertexFormat_Uint32, WGPUVertexFormat_Float32x4, WGPUVertexFormat_Float32x4,
        WGPUVertexFormat_Float32x4, WGPUVertexFormat_Float32x4 };
    const uint64_t offs[7] = { 0, 16, 20, 24, 40, 56, 72 };
    for (int i = 0; i < 7; i++) {
        at[i] = (WGPUVertexAttribute)WGPU_VERTEX_ATTRIBUTE_INIT;
        at[i].format = fmts[i]; at[i].offset = offs[i]; at[i].shaderLocation = (uint32_t)i;
    }
    WGPUVertexBufferLayout vbl = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    vbl.arrayStride = sizeof(Igi2CVert); vbl.attributeCount = 7; vbl.attributes = at;
    vbl.stepMode = WGPUVertexStepMode_Vertex;
    WGPUBlendState bs = WGPU_BLEND_STATE_INIT;
    bs.color.srcFactor = bf(k->src); bs.color.dstFactor = bf(k->dst); bs.color.operation = bop(k->op);
    bs.alpha = bs.color;
    WGPUColorTargetState ct = WGPU_COLOR_TARGET_STATE_INIT;
    ct.format = g_surf_fmt;
    ct.blend = k->blend ? &bs : NULL;
    ct.writeMask = (k->cmask & 1 ? WGPUColorWriteMask_Red : 0) | (k->cmask & 2 ? WGPUColorWriteMask_Green : 0) |
                   (k->cmask & 4 ? WGPUColorWriteMask_Blue : 0) | (k->cmask & 8 ? WGPUColorWriteMask_Alpha : 0);
    WGPUFragmentState fs = WGPU_FRAGMENT_STATE_INIT;
    fs.module = g_shader; fs.entryPoint = sv("fs"); fs.targetCount = 1; fs.targets = &ct;
    WGPUDepthStencilState ds = WGPU_DEPTH_STENCIL_STATE_INIT;
    ds.format = WGPUTextureFormat_Depth24PlusStencil8;
    ds.depthWriteEnabled = k->zen && k->zwrite ? WGPUOptionalBool_True : WGPUOptionalBool_False;
    ds.depthCompare = k->zen ? cmpf(k->zfunc) : WGPUCompareFunction_Always;
    /* No stencil test/ops: caps report StencilCaps 0 so the game does not
     * take shadow-volume paths this pipeline would render wrong. */
    WGPURenderPipelineDescriptor pd = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    pd.layout = g_pl;
    pd.vertex.module = g_shader; pd.vertex.entryPoint = sv("vs");
    pd.vertex.bufferCount = 1; pd.vertex.buffers = &vbl;
    pd.primitive.topology = (WGPUPrimitiveTopology)k->topo;
    pd.primitive.frontFace = WGPUFrontFace_CW;
    pd.primitive.cullMode = k->cull == 2 ? WGPUCullMode_Front : k->cull == 3 ? WGPUCullMode_Back : WGPUCullMode_None;
    pd.depthStencil = &ds;
    pd.fragment = &fs;
    pd.multisample.count = 1; pd.multisample.mask = 0xFFFFFFFFu;
    g_pipes[g_npipes].k = *k;
    g_pipes[g_npipes].p = wgpuDeviceCreateRenderPipeline(g_dev, &pd);
    LOGI("pipeline_for[%u]: topo=%u cull=%u blend=%u src=%u dst=%u op=%u zen=%u zwrite=%u zfunc=%u cmask=%u -> %p",
         g_npipes, (unsigned)k->topo, (unsigned)k->cull, (unsigned)k->blend,
         (unsigned)k->src, (unsigned)k->dst, (unsigned)k->op,
         (unsigned)k->zen, (unsigned)k->zwrite, (unsigned)k->zfunc, (unsigned)k->cmask,
         (void *)g_pipes[g_npipes].p);
    return g_pipes[g_npipes++].p;
}

static int ensure_buffer(WGPUBuffer *buf, uint64_t *have, uint64_t need, WGPUBufferUsage usage) {
    if (need < 256) need = 256;
    if (*buf && *have >= need) return 1;
    uint64_t size = *have ? *have : (1u << 20);
    while (size < need) size *= 2;
    WGPUBufferDescriptor bd = WGPU_BUFFER_DESCRIPTOR_INIT;
    bd.size = size; bd.usage = usage | WGPUBufferUsage_CopyDst;
    WGPUBuffer b = wgpuDeviceCreateBuffer(g_dev, &bd);
    if (!b) return 0;
    if (*buf) { retire_buffer(*buf); }
    *buf = b; *have = size;
    return 1;
}

int igi2_gpu_present_frame(const Igi2Frame *f) {
    if (!f || !ensure_resources()) return 0;
    int sw = 0, sh = 0;
    wgpu_backend_surface_size(&sw, &sh);
    if (sw <= 0 || sh <= 0) return 0;
    WGPUTexture target = (WGPUTexture)wgpu_backend_acquire_texture();
    if (!target) return 0;

    if (!g_depth || g_depth_w != sw || g_depth_h != sh) {
        if (g_depth) { retire_texture(g_depth, g_depth_view); g_depth = NULL; g_depth_view = NULL; }
        WGPUTextureDescriptor td = WGPU_TEXTURE_DESCRIPTOR_INIT;
        td.size = (WGPUExtent3D){ (uint32_t)sw, (uint32_t)sh, 1 };
        td.format = WGPUTextureFormat_Depth24PlusStencil8;
        td.usage = WGPUTextureUsage_RenderAttachment;
        g_depth = wgpuDeviceCreateTexture(g_dev, &td);
        g_depth_view = g_depth ? wgpuTextureCreateView(g_depth, NULL) : NULL;
        g_depth_w = sw; g_depth_h = sh;
    }

    /* Stage the whole frame's vertices and uniforms before opening the pass. */
    uint64_t vtotal = 0;
    for (uint32_t i = 0; i < f->ndraws; i++)
        vtotal += ((uint64_t)f->draws[i].nverts * sizeof(Igi2CVert) + 255) & ~255ull;
    WGPUBindGroup *groups = NULL;
    WGPUBindGroup bg_u = NULL;
    WGPURenderPipeline *pipes = NULL;
    int staged = ensure_buffer(&g_vbuf, &g_vbuf_size, vtotal, WGPUBufferUsage_Vertex) &&
                 ensure_buffer(&g_ubuf, &g_ubuf_size, (uint64_t)(f->ndraws ? f->ndraws : 1) * USTRIDE,
                               WGPUBufferUsage_Uniform);
    int skip_draw = (g_present_seq >= 1 && g_present_seq < 25);
    if (staged && f->ndraws) {
        groups = calloc(f->ndraws, sizeof *groups);
        pipes = calloc(f->ndraws, sizeof *pipes);
        uint64_t voff = 0;
        for (uint32_t i = 0; i < f->ndraws; i++) {
            const Igi2Draw *d = &f->draws[i];
            uint64_t bytes = (uint64_t)d->nverts * sizeof(Igi2CVert);
            if (bytes) wgpuQueueWriteBuffer(g_queue, g_vbuf, voff, d->verts, (size_t)bytes);
            voff += (bytes + 255) & ~255ull;
            wgpuQueueWriteBuffer(g_queue, g_ubuf, (uint64_t)i * USTRIDE, &d->u, sizeof d->u);
            if (!skip_draw && d->nverts) {
                pipes[i] = pipeline_for(&d->key);
                if (g_present_seq < 40) {
                    WGPUBindGroupEntry te[8];
                    for (int s = 0; s < 4; s++) {
                        GTex *g = d->slot_id[s] ? tex_slot(d->slot_id[s], 0) : NULL;
                        te[2 * s] = (WGPUBindGroupEntry)WGPU_BIND_GROUP_ENTRY_INIT;
                        te[2 * s].binding = (uint32_t)(2 * s);
                        te[2 * s].textureView = g && g->view ? g->view : g_white_view;
                        te[2 * s + 1] = (WGPUBindGroupEntry)WGPU_BIND_GROUP_ENTRY_INIT;
                        te[2 * s + 1].binding = (uint32_t)(2 * s + 1);
                        te[2 * s + 1].sampler = sampler_for(d->samp_key[s]);
                    }
                    WGPUBindGroupDescriptor tbd = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
                    tbd.layout = g_bgl_t; tbd.entryCount = 8; tbd.entries = te;
                    groups[i] = wgpuDeviceCreateBindGroup(g_dev, &tbd);
                }
            }
        }
        WGPUBindGroupEntry be = WGPU_BIND_GROUP_ENTRY_INIT;
        be.binding = 0; be.buffer = g_ubuf; be.size = sizeof(Igi2Uniforms);
        WGPUBindGroupDescriptor bgd = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
        bgd.layout = g_bgl_u; bgd.entryCount = 1; bgd.entries = &be;
        bg_u = wgpuDeviceCreateBindGroup(g_dev, &bgd);
    }

    WGPUTextureView view = wgpuTextureCreateView(target, NULL);
    WGPUCommandEncoder enc = wgpuDeviceCreateCommandEncoder(g_dev, NULL);
    WGPURenderPassColorAttachment ca = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    ca.view = view;
    ca.loadOp = WGPULoadOp_Clear;   /* swapchain contents are undefined; a frame with no
                                       D3D colour clear still clears, to black */
    ca.storeOp = WGPUStoreOp_Store;
    uint32_t c = (f->clear_flags & 1) ? f->clear_color : 0xFF000000u;
    ca.clearValue = (WGPUColor){ ((c >> 16) & 255) / 255.0, ((c >> 8) & 255) / 255.0,
                                 (c & 255) / 255.0, ((c >> 24) & 255) / 255.0 };
    WGPURenderPassDepthStencilAttachment da = WGPU_RENDER_PASS_DEPTH_STENCIL_ATTACHMENT_INIT;
    da.view = g_depth_view;
    da.depthLoadOp = WGPULoadOp_Clear;
    da.depthStoreOp = WGPUStoreOp_Store;
    da.depthClearValue = (f->clear_flags & 2) ? f->clear_z : 1.f;
    da.stencilLoadOp = WGPULoadOp_Clear;
    da.stencilStoreOp = WGPUStoreOp_Store;
    da.stencilClearValue = f->clear_stencil;
    WGPURenderPassDescriptor pd = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    pd.colorAttachmentCount = 1; pd.colorAttachments = &ca;
    pd.depthStencilAttachment = g_depth_view ? &da : NULL;
    WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(enc, &pd);

    /* Letterbox the logical back buffer into the surface, keeping its aspect. */
    float lw = f->logical_w ? (float)f->logical_w : 640.f;
    float lh = f->logical_h ? (float)f->logical_h : 480.f;
    float scale = (float)sw / lw < (float)sh / lh ? (float)sw / lw : (float)sh / lh;
    float ox = ((float)sw - lw * scale) * 0.5f, oy = ((float)sh - lh * scale) * 0.5f;

    uint64_t voff = 0;
    for (uint32_t i = 0; !skip_draw && staged && bg_u && pass && i < f->ndraws; i++) {
        const Igi2Draw *d = &f->draws[i];
        uint64_t bytes = (uint64_t)d->nverts * sizeof(Igi2CVert);
        uint64_t this_off = voff;
        voff += (bytes + 255) & ~255ull;
        if (!d->nverts || !pipes[i]) continue;
        float vx, vy, vw, vh;
        if (d->full_viewport) { vx = ox; vy = oy; vw = lw * scale; vh = lh * scale; }
        else {
            vx = ox + d->vp[0] * scale; vy = oy + d->vp[1] * scale;
            vw = d->vp[2] * scale; vh = d->vp[3] * scale;
            if (vx < 0) { vw += vx; vx = 0; }
            if (vy < 0) { vh += vy; vy = 0; }
            if (vx + vw > sw) vw = (float)sw - vx;
            if (vy + vh > sh) vh = (float)sh - vy;
        }
        if (vw <= 0 || vh <= 0) continue;
        WGPUBindGroup tex_bg = (g_present_seq < 40) ? groups[i] : g_white_group;
        if (!tex_bg) continue;
        float minz = d->minz < 0 ? 0 : d->minz > 1 ? 1 : d->minz;
        float maxz = d->maxz > minz ? (d->maxz > 1 ? 1 : d->maxz) : 1.f;
        wgpuRenderPassEncoderSetViewport(pass, vx, vy, vw, vh, minz, maxz);
        wgpuRenderPassEncoderSetPipeline(pass, pipes[i]);
        uint32_t uoff = i * USTRIDE;
        wgpuRenderPassEncoderSetBindGroup(pass, 0, bg_u, 1, &uoff);
        wgpuRenderPassEncoderSetBindGroup(pass, 1, tex_bg, 0, NULL);
        wgpuRenderPassEncoderSetVertexBuffer(pass, 0, g_vbuf, this_off, bytes);
        wgpuRenderPassEncoderDraw(pass, d->nverts, 1, 0, 0);
    }
    free(pipes);
    if (pass) { wgpuRenderPassEncoderEnd(pass); wgpuRenderPassEncoderRelease(pass); }
    {
        static Igi2Draw s_prev_d;
        static Igi2CVert s_prev_v[6];
        static int s_has_prev = 0;
        if (g_present_seq >= 40 && f->ndraws > 0) {
            const Igi2Draw *d = &f->draws[0];
            if (s_has_prev && d->nverts <= 6) {
                int key_diff = memcmp(&s_prev_d.key, &d->key, sizeof(d->key));
                int u_diff = memcmp(&s_prev_d.u, &d->u, sizeof(d->u));
                int vp_diff = memcmp(s_prev_d.vp, d->vp, sizeof(d->vp));
                int slot_diff = memcmp(s_prev_d.slot_id, d->slot_id, sizeof(d->slot_id));
                int samp_diff = memcmp(s_prev_d.samp_key, d->samp_key, sizeof(d->samp_key));
                if (key_diff || u_diff || vp_diff || slot_diff || samp_diff ||
                    s_prev_d.minz != d->minz || s_prev_d.maxz != d->maxz || s_prev_d.nverts != d->nverts) {
                    LOGI("DIFF seq=%llu key=%d u=%d vp=%d slot=%d samp=%d minz=%.3f maxz=%.3f slots=(%u,%u,%u,%u) samps=(%u,%u,%u,%u)",
                         (unsigned long long)g_present_seq, key_diff, u_diff, vp_diff, slot_diff, samp_diff,
                         d->minz, d->maxz, d->slot_id[0], d->slot_id[1], d->slot_id[2], d->slot_id[3],
                         d->samp_key[0], d->samp_key[1], d->samp_key[2], d->samp_key[3]);
                }
                for (uint32_t v = 0; v < d->nverts; v++) {
                    Igi2CVert a = s_prev_v[v], b = d->verts[v];
                    a.diffuse = b.diffuse = 0;
                    if (memcmp(&a, &b, sizeof(a)) != 0) {
                        LOGI("DIFF VERT seq=%llu v=%u spec=0x%x tc1=(%.2f,%.2f)",
                             (unsigned long long)g_present_seq, v, d->verts[v].specular,
                             d->verts[v].tc[1][0], d->verts[v].tc[1][1]);
                    }
                }
            }
            s_prev_d = *d;
            if (d->nverts <= 6) memcpy(s_prev_v, d->verts, d->nverts * sizeof(Igi2CVert));
            s_has_prev = 1;
        }
    }
    if (g_present_seq >= 40) {
        GTex *g1 = tex_slot(1, 0);
        LOGI("present_frame seq=%llu skip=%d ndraws=%u vtotal=%llu sw=%d sh=%d lw=%.0f lh=%.0f clear=0x%x/%x target=%p view=%p depth=%p g1_view=%p",
             (unsigned long long)g_present_seq, skip_draw, f->ndraws, (unsigned long long)vtotal,
             sw, sh, lw, lh, f->clear_flags, f->clear_color, (void *)target, (void *)view, (void *)g_depth_view,
             (void *)(g1 ? g1->view : NULL));
        for (uint32_t i = 0; i < f->ndraws; i++) {
            const Igi2Draw *d = &f->draws[i];
            LOGI("  draw[%u] nverts=%u topo=%u slot0=%u samp0=%u blend=%u src=%u dst=%u vp=(%.1f,%.1f,%.1f,%.1f) full=%d flags=(%u,%u,%u,%u) st0=(%u,%u,%u,%u)",
                 i, d->nverts, (unsigned)d->key.topo, d->slot_id[0], d->samp_key[0],
                 (unsigned)d->key.blend, (unsigned)d->key.src, (unsigned)d->key.dst,
                 d->vp[0], d->vp[1], d->vp[2], d->vp[3], d->full_viewport,
                 d->u.flags[0], d->u.flags[1], d->u.flags[2], d->u.flags[3],
                 d->u.st0[0], d->u.st0[1], d->u.st0[2], d->u.st0[3]);
            for (uint32_t v = 0; v < d->nverts && v < 6; v++) {
                LOGI("    v[%u]=(%.2f,%.2f,%.2f,%.2f) dif=0x%08x tc0=(%.3f,%.3f)",
                     v, d->verts[v].x, d->verts[v].y, d->verts[v].z, d->verts[v].w,
                     d->verts[v].diffuse, d->verts[v].tc[0][0], d->verts[v].tc[0][1]);
            }
        }
    }
    WGPUCommandBuffer cb = wgpuCommandEncoderFinish(enc, NULL);
    wgpuQueueSubmit(g_queue, 1, &cb);
    wgpuCommandBufferRelease(cb);
    wgpuCommandEncoderRelease(enc);
    if (g_present_seq >= 40) {
        LOGI("present_frame seq=%llu submit returned", (unsigned long long)g_present_seq);
    }
    wgpuDevicePoll(g_dev, WGPU_TRUE, NULL);
    if (g_present_seq >= 40) {
        LOGI("present_frame seq=%llu poll(TRUE) returned", (unsigned long long)g_present_seq);
    }
    if (groups) {
        for (uint32_t i = 0; i < f->ndraws; i++) if (groups[i]) wgpuBindGroupRelease(groups[i]);
        free(groups);
    }
    if (bg_u) wgpuBindGroupRelease(bg_u);
    wgpuTextureViewRelease(view);
    int ok = wgpu_backend_present_surface();
    wgpuTextureRelease(target);
    g_present_seq++;
    collect_retired(0);
    return ok;
}
