import struct

with open('C:/Users/R/Documents/IGI 2 DECOMPILATION STATIC SCRATCH PROJECT/IGI 2 - Covert Strike/igi2.exe', 'rb') as f:
    exe = f.read()

foff_gfx = 0x29b9b0
for i in range(4):
    chunk = exe[foff_gfx + i*40 : foff_gfx + (i+1)*40]
    tex_det, = struct.unpack_from('<I', chunk, 0)
    model_det, = struct.unpack_from('<f', chunk, 4)
    stencil, tex_comp, hq_forest, wind, lens, bullet, water = struct.unpack_from('<7I', chunk, 8)
    terrain, = struct.unpack_from('<f', chunk, 36)
    print(f"Detail {i}: tex={tex_det}, model={model_det}, stencil={stencil}, tex_comp={tex_comp}, hq_forest={hq_forest}, wind={wind}, lens={lens}, bullet={bullet}, water={water}, terrain={terrain}")
