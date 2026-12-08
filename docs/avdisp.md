# avdisp: the GMA model renderer (main.dol)

This describes SMB2's model renderer as decompiled in `src/dol/gxutil.c`, `src/dol/avload.c`
and `src/dol/avdisp.c`, compares it with the PC
port's hand re-implementation (`pc_port/src/game/shim/avdisp_shim.c`), and plans the switch of
the port to the compiled original.

Addresses are GM2E8P main.dol. GX enum values are given as numbers where the code uses numbers.

## 1. Units and compiler

| unit | .text | contents | flags |
|---|---|---|---|
| `dol/avsystem.c` | 0x80064914-0x80065984 | file/heap function pointer tables (DVD + OS heap by default) | not decompiled |
| `dol/avload.c` | 0x80065984-0x80066280 | GMA/TPL loaders, `g_init_gma_texture` | GC/1.3.2 `-O4,p` |
| `dol/gxutil.c` | 0x80066280-0x80066A10 | projection/fog shadow state, display list begin/end, vertex descriptor cache, matrix upload | GC/1.3.2 `-O4,p` |
| `dol/avdisp.c` | 0x80066A10-0x8006AC38 | the renderer | GC/1.3.2 `-O4,p`, no automatic inlining |

* `gxutil.c` was split off `avdisp.c` in this branch: its `.sdata2` has its own copies of 0.0f
  and 1.0f (one TU never emits a float literal twice) and its `.bss` ends where avdisp's
  32-byte aligned block starts (0x80190020). Its `.sbss` (0x80199310-0x80199320) was taken from
  `avsystem.c`'s range; `graphics_info` (0x80199318, used by avsystem) is therefore defined in
  gxutil. SMB1 has the same helpers in `gxutil.c`.
* All three are `-O4,p` (`cflags_dol_o4`, same as `checksum.c`). `-O1,p` (gxcache) is clearly
  wrong for them (prologue/loop shapes).
* avdisp.c is built without automatic inlining: with `-inline auto` MWCC inlines
  `build_view_specular_layer`/`build_view_specular_layer_lit`/`load_world_specular_texmtx` into `build_tev_layers` and the post colour setters into
  `fn_800694F4`, which the target does not do. `#pragma auto_inline off` at the top of the file
  reproduces it (explicit `inline` helpers still inline, e.g. `next_shape`).
* Data layout rules that the decomp relies on (MWCC 1.3.2):
  * `.bss` objects are emitted in order of FIRST REFERENCE in the code, unreferenced ones last in
    reverse declaration order. The target has `s_texObj20` (0x80190020) first although the first
    function only touches `s_customTexMtx`, so the original had dead-stripped functions using it;
    `FORCE_BSS_ORDER` stand-ins reproduce that. objdiff compares pooled base+offset accesses, so
    the layout must be exact for the TEV code to match.
  * `.sbss` is emitted in reverse declaration order; the sbss block is declared from the highest address down.
  * Objects <= 8 bytes go to `.sbss` (so the 0x10-byte `s_ambient` and the `Vec`s stay in `.bss`).

## 2. Data structures

### GMA archive (after `g_init_gma`)

`struct GMA { numModels; modelsBase; modelEntries; namesBase; flags }`, entries
`{GMAModel *model; char *name}`; an entry whose model offset is 0xFFFFFFFF becomes
`{NULL, "Invalid Model"}` (`.sdata` pointer at 0x80198AA0).

### GMAModel (0x40 header + tev layers)

| off | field | notes |
|---|---|---|
| 0x00 | magic "GCMF" | |
| 0x04 | flags | 0x01 16BIT, 0x04 STITCHING, 0x08 SKIN, 0x10 EFFECTIVE, 0x20 record display lists (one shot), 0x40 replay recorded lists (one shot); 0x20/0x40 are cleared after every draw |
| 0x08 | boundSphereCenter, 0x14 radius | |
| 0x18 | tevLayerCount (u16), 0x1A opaqueShapeCount, 0x1C translucentShapeCount, 0x1E mtxCount (u8) | |
| 0x20 | headerSize | offset of the first shape (or of the deform header) |
| 0x24 | texObjs | runtime pointer, set by `g_init_gma_model_materials` |
| 0x28 | mtxIndexes[8] | stitching: model-level matrix slots 1..8 |
| 0x30 | dlRecordPtr, 0x34 dlRecordSize | display list record buffer (deformable models, flag 0x20) |
| 0x40 | GMATevLayer[tevLayerCount] | then (stitching) mtxCount Mtx of bind matrices |

### GMATevLayer (0x20)

| off | field |
|---|---|
| 0x00 | flags: bit0 view specular, bit1 "type 3", bits 2-3 wrap S, 4-5 wrap T, bit6 edge LOD, bits 7-10 max LOD (15 = auto), bit11 mag NEAR, bit13 alpha blend, bit15 world specular, 0x20000 use the custom texture matrix (TEXMTX2), 0x40000/0x80000/0xC0000 alpha blend source channel, 0x100000 specular intensity from byte 0x0C |
| 0x04 | texIndex (TPL), 0x06 lodBias (/10), 0x07 maxAniso |
| 0x08 | texObj (runtime) |
| 0x0C | u8 specular intensity; 0x0D u8 texture group (`fn_80066C40`/`fn_80066C98`) |
| 0x10 | u32 combine modes: bits 0-3 colour mode, 4-7 alpha mode (big-endian word on disc) |
| 0x14 | imagePtr (runtime, original image for `fn_80066C98(.., NULL)`) |

### GMAShape (0x60 + display lists)

flags (0x01 UNLIT, 0x02 DOUBLE_SIDED, 0x04 NO_FOG, 0x08 CUSTOM_MAT_AMB, 0x20/0x40 custom blend
src/dst, 0x80 SIMPLE_MATERIAL (set at init when tevLayerCount == 0), 0x100 VERT_COLORS (set at
init when vtxAttrs has GX_VA_CLR0), 0x200 screen refraction layer); material/ambient/specular
colours at 0x04/0x08/0x0C; alpha 0x11; tevLayerCount 0x12; dispListFlags 0x13 (bit0/1 list
0/1, bits 2-3 extra block); tevLayerIdxs[3] 0x16; vtxAttrs 0x1C (bit n = GXAttr n); mtxIndices[8]
0x20; dispListSizes[2] 0x28; origin 0x30; refraction strength 0x3C (float); blendFactors 0x40
(src 0-3, dst 4-7); recorded display lists 0x48/0x50 (deformable models).

### Deformable models (SKIN / EFFECTIVE)

At `model + headerSize`: `{vtxCount; skinSrcOff; vtxArrayOff; idxStreamOff; ...; 0x1C copy of
model->flags}`, then the 0x60-byte shape headers back to back (no display lists). Vertex
array: 0x40 bytes per vertex for f32 models (pos 0x00, nrm 0x0C, tex0/1/2 0x18/0x20/0x28, RGBA8
0x30, skin entry count u8 0x34), 16-bit models: s16 pos 0x00, nrm 0x06, tex 0x0C/0x10/0x14,
colour 0x18. Index stream per shape list: repeated `{count, count x byte offset}` as u32 (f32)
or u16 (16BIT); `dispListSizes[i]` is the total number of entries. Skin source entries (0x20):
bind pos, bind nrm, u16 matrix index 0x18, f32 weight 0x1C.

### Renderer state

`.bss` 0x80190020 (one pooled block): `s_texObj20` (refraction source, a frame-buffer copy the
game points at), `s_customTexMtx`, `s_ambient {r,g,b,alpha}` (alpha = material alpha),
`s_defaultModelDir (0,0,-1)`, `s_infLightDir`, `s_texObj78` (64x64 RGBA8 gradient: G = x*4,
B = y*4, used as the indirect texture of the refraction layer), `s_identityTexMtx`, `s_unkTexImg`
/ `s_unkTexObj` (16x4 I8 half white/half black: the world specular hemisphere mask, SMB1
`init_some_texture`), `s_texImg78`, `s_materialCache` (0x80194160, 0xA0 bytes).

`.sbss` (selection): `lbl_80199320` TEV material callback (`fn_80066A58` swaps it), `lbl_80199324`
lit view-specular variant switch, `lbl_80199328` use the bounding sphere for the model direction,
`lbl_8019932C`/`lbl_80199330`/`lbl_80199334` refraction strength / tint / enable,
`lbl_80199338` force the simple material path, `lbl_8019933C`/`lbl_80199340` global blend
src/dst overrides (-1 = none), `lbl_80199344` COLOR0 attenuation function, `s_infLightRed/Green/
Blue`, `s_lightMask` (`fn_80066BE0`), `s_useCustomTexMtx`, `avdisp_post_add/mult_color` +
`avdisp_use_post_*`, `lbl_80199370` custom material callback (`fn_80069AC0`), `lbl_80199374`
mirror mask (`fn_80069AD0`: 0 or 3), `lbl_80199378` current cull mode (hardware encoding),
`data_buffer` (bone matrix pointer table), `lbl_80199384` transform matrices (mtxA x bone).

Only `avdisp_init_state` writes `lbl_80199324`, `lbl_80199328`, `lbl_80199338`, `lbl_8019933C` and
`lbl_80199340` (0 / 0 / 0 / -1 / -1), and nothing in main.dol or the RELs references them
otherwise: those paths are dead in retail.

Matrix pool (`fn_80069578(count, fromArena)`, avdisp_wrap uses the arena path): `lbl_80199384`
= count Mtx, `data_buffer` = count Mtx pointers, both cut off the arena top (rounded down to 32)
or from the heap (`lbl_8019937C` = 1, then `data_buffer[i] = &pool[i]`; the arena path leaves
the table uninitialised). `draw_poly(model, NULL)` points the table at the model's own bind
matrices (after the tev layers), `draw_poly(model, mtxs)` copies them out, `pointer_range_advance
(model, mtxs)` points it at a caller array (ape bones). `fn_80069870`/`fn_8006991C`/`fn_80069964`
return the deformable vertex array / header / s16 bone parent table ("Warning: not effective
model." / "not skinning model." otherwise), `fn_800698C0` dequantises a 0x20-byte s16 vertex
(it never writes word 4 and writes word 6 twice: original bug, used by race2), `fn_800699B4(model,
flags, id)` ORs flags into the shapes whose byte 0x15 == id (test_mode).
`fn_800694F4` (avdisp init, called from avdisp_wrap): gxcache reset, material alpha 1, post
colours identity, no callbacks, no mirror, `avdisp_init_state` (textures, swap tables, defaults),
`avdisp_clear_matrix_pool`, default heap/DVD function pointers. `fn_8006ABF0` (main_loop init)
reserves locked-cache space.

## 3. Draw flow

The REL side (`main_loop/avdisp_wrap.c`) does culling, depth sorting (translucent shapes go to
the ordering table) and keeps a render-state block (post colours, alpha, z mode, fog) that it
applies before each draw; it loads the model matrix with `load_gx_pos_nrm_mtx(mtxA, 0)` and calls

* `g_avdisp_draw_model_now1(model)` all shapes, `now2` opaque only, `now3` translucent only:
  1. `lbl_80199378 = hw(current_gx_settings->cullMode)` (start from the gxcache cull mode).
  2. STITCHING: `g_iteratively_multiply_model_matrices` (transform[i] = mtxA x *data_buffer[i],
     then `model->mtxIndexes` into PNMTX slots 1..8). Else SKIN without flag 0x40: CPU skinning
     `skin_model_vertices`. (A SKIN+STITCHING model is not skinned.)
  3. No custom material callback: `init_material_cache(model, firstShape)` starts
     the per-model material cache (section 5).
  4. SKIN/EFFECTIVE: `avdisp_draw_deformable_model` (now1) / `g_avdisp_draw_deformable_model2`
     (opaque / translucent). Otherwise `avdisp_draw_static_shape_now` per shape (now3 skips the
     opaque shapes with `next_shape`).
  5. `model->flags &= ~0x60`; `avdisp_end_model`: `GXSetCurrentMtx(0)` for stitching models,
     material alpha back to 1.0, the hardware cull written back into
     `current_gx_settings->cullMode` (resyncs the gxcache).

* `avdisp_draw_static_shape_now(model, shape, layers)`:
  cull = DOUBLE_SIDED ? none : mirror ^ 2 (hw 2 = GX_CULL_FRONT); stitching: shape mtxIndices
  into slots 1..8 (`load_shape_mtx_slots`); `g_something_with_GX_vtx_desc(vtxAttrs)`
  (direct attributes, cached); material: the custom callback if set (its int result decides
  whether the shape is drawn at all), else `build_tev_material` (build the TEV material);
  then `__GXSetDirtyState` and for each present list 0/1: set the cull (directly in genMode,
  `set_cull_mode_hw`), call the list with a raw FIFO "call display list" command
  (`g_write_to_gfx_fifos`: 0x40, address, size); after list 0 a non-none cull becomes
  mirror ^ 1 (BACK). The extra block (dispListFlags & 0xC) always loads its own mtxIndices and
  calls both extra lists with FRONT then BACK, ignoring DOUBLE_SIDED.

* Deformable shapes (`avdisp_draw_deformable_shape`): same cull/material handling; the strips
  are written straight into the FIFO from the vertex array (`write_strips_f32` f32, opcode 0x98
  GX_TRIANGLESTRIP|VTXFMT0: pos+nrm always, CLR0/TEX0/TEX1/TEX2 by vtxAttrs; `write_strips_s16`
  16-bit, opcode 0x99|VTXFMT1, raw s16 words, colour gated by the CLR1 bit). With model flag 0x20
  the strips are recorded into a display list at `dlRecordPtr` (32-byte aligned, 0x80000 max)
  and called; with 0x40 the recorded list is replayed instead (and skinning is skipped). A
  rejected shape (callback returns 0) does not advance the index stream; the translucent-only
  pass also does not advance it over the opaque shapes (original quirk).

* CPU skinning (`skin_model_vertices`, asm): the skin source is DMA'd into the locked
  cache at 0xE0003800 in double-buffered 0x400-byte halves; per vertex `pos += w * (M p)`,
  `nrm += M3 n` (unweighted) with M = `*data_buffer[idx]` (bone matrix, not multiplied by mtxA);
  results written over the vertex array.

## 4. Material building (per shape, `build_tev_material` = SMB1 build_tev_material)

`build_tev_material(shape, modelTevLayers)`:

1. `TevStageInfo`: stage 0, texcoord 0, texMtxId 0x2D (GX_TEXMTX5, first free one for
   callbacks), texmap 1 (TEXMAP0 is reserved for the world-specular ramp), ind stage 0,
   postTexMtxId 0x4C (GX_PTTEXMTX4), unk18 4, unk1C 1, unk20 0.
2. `material_check_specular_color` (invalidates the specular K colours when the shape's specular
   colour differs from the cache); lit shapes: `material_set_colors` (material/ambient colours,
   XF registers via `set_material_ambient_regs` only on change).
3. `fog_enable_for_shape(!(flags & NO_FOG))`.
4. Inputs: colorIn RASC, alphaIn RASA. Unlit shapes: `material_set_unlit_channel` - with vertex
   colours COLOR0A0 off with vertex amb/mat (chanConfig 2), else NO channel call at all and
   TEVREG0 = material colour (white unless CUSTOM_MAT_AMB|SIMPLE), alpha = shape alpha x
   material alpha (truncated), inputs C0/A0. Lit shapes: `material_set_lit_channel` - cached by
   chanConfig (3 / 4 with vertex colours): ALPHA0 off; COLOR0 on, ambient register, material from
   vertex (flag 0x100) or register, `s_lightMask`, DF_CLAMP, attenuation `lbl_80199344` (SPOT).
5. If the inputs differ from the cache, remember them ("have new" flags).
6. SIMPLE (or `lbl_80199338`): `build_simple_material` - one stage NULL/NULL/COLOR0A0 passing the
   inputs (only rebuilt when the previous shape was not simple or the inputs changed). Else
   `build_tev_layers`.
7. Shape flag 0x200: `build_refraction_layer` (only if `lbl_80199334`, never set in retail).
8. TEV material callback `lbl_80199320` (`fn_80066A58`; e.g. the ball environment map,
   bg_wat2 caustics): called with `{cache.unk0 (first shape of the model), shape, layers,
   TevStageInfo}`; it appends stages/texgens and the info is copied back.
9. Post multiply (K2, `build_post_mult_stage`: CPREV x K2, APREV x K2_A) and post add (K3,
   `build_post_add_stage`: CPREV + K3) stages when enabled and their cached stage index differs.
10. `material_set_stage_counts`: GXSetNumChans(1) always; NumTevStages/TexGens/IndStages when
    different from the cache. `material_set_blend_mode`: GXSetBlendMode(BLEND, src, dst, CLEAR)
    when different from the cache (src/dst: global override if not -1, else the shape's custom
    factors, else SRCALPHA/INVSRCALPHA).
11. cache.unk0 = 0, cache.tevStageCount = shape tevLayerCount (0 for simple).

`build_tev_layers` (uncached loop over the shape's up to 3 layers; layer type = flags & 0x10A003
stored in cache.tevLayerFlags[i]; the texture is loaded into the next texmap only when
cache.tevLayerIdxs[i] differs or layer flag 0x10000 is set; modes from layer word 0x10):

| layer | stages / texgen |
|---|---|
| diffuse (type 0) | texgen MTX2x4 from TEX0+n with TEXMTX2 (flag 0x20000) or IDENTITY; `build_diffuse_layer`: indirect off, swap (0,0), order COLOR0A0; colour modes 0 prev*tex, 1 prev+tex, 2 prev-tex, 3 prev, 4 lerp(prev, tex*ras, tex.a) over two stages (tex*ras into REG2); alpha modes 0 prev*tex, 1 +, 2 -, 3 prev, 4 tex, 5 1.0 (KASEL_1) |
| alpha blend (0x2000) | indirect off; swap table 2 = (R,G,B,G/B/A) for flags 0xC0000 = 1/2/3 and tex swap 2, else tex swap 1 (RGBR from init); colour passes, alpha = TEXA x alphaIn |
| type 3 (0x2, bump) | the texture loaded again into texmap+1, indirect off, swap (0,1), texgen GX_TG_BUMP0 from TEX0+n; colour = TEXC + colorIn |
| view specular (0x1) | `build_view_specular_layer`: TEXMTX0 = mtxA rotation and PTTEXMTX0 = sphere map looking along cache.modelDir (each once per model), K0 = grey intensity (layer byte 0x0C with flag 0x100000, else 0x80), texgen MTX3x4 from NRM with TEXMTX0 normalized + PTTEXMTX0; colour = colorIn + TEXC x K0. (`build_view_specular_layer_lit`: two-stage variant multiplying by RASC, only with `lbl_80199324`, never set.) |
| world specular (0x8000 / 0x100000) | K1 = shape specular colour (white if black) x inf light colour, truncated, once per model; TEXMTX0 once; `load_world_specular_texmtx` once per model: PTTEXMTX1 = sphere map around the half vector of the inf light and -0.9*modelDir, PTTEXMTX2 = hemisphere ramp, ramp texture (`s_unkTexObj`) into TEXMAP0; stage s: C2 = ramp x K1, stage s+1: colorIn + TEXC x C2 (2 stages, 2 texcoords) |

After each layer the inputs become CPREV/APREV.

## 5. Material cache semantics

`init_material_cache(model, shape)` runs once per model draw (only when no custom
material callback is set) and resets `s_materialCache` from the model's FIRST shape (+0x20 for
deformable models):

* TEXMTX2 (36) = custom texture matrix if enabled (`g_something_with_texture_scroll_3`), else
  identity; this is the matrix of layers with flag 0x20000.
* materialColor = shape colour if CUSTOM_MAT_AMB|SIMPLE else white, alpha = shape alpha;
  ambientColor = shape ambient if CUSTOM_MAT_AMB else white; both written to the XF
  AMBIENT0/MATERIAL0 registers by the asm `set_material_ambient_regs` (ambient x `s_ambient`,
  material alpha x `s_ambient.alpha`).
* specular colour, chanConfig 0, colorIn ZERO, alphaIn ZERO, numTevStages/TexGens/IndStages -1,
  post multiply/add stage 16, K2/K3 = post colours (when enabled).
* blend = SRCALPHA/INVSRCALPHA or the first shape's custom factors, set with
  `GXSetBlendMode_cached` and remembered in the cache.
* tevStageCount, tevLayerFlags[3], unk38, tevLayerIdxs[3] = -1; texMtx0/ptTexMtx0/unk4C/
  specular colour valid flags = 0; unk0 = 1 (first shape).
* modelDir = `s_defaultModelDir` (0,0,-1). Only with `lbl_80199328` (never set) the view-space
  direction to the near side of the bounding sphere (SMB1 behaviour).

Each later step of `build_tev_material` compares with the cache and only issues what changed: blend
(`material_set_blend_mode`), stage/texgen/indirect counts
(`material_set_stage_counts`), colours and channels (`material_set_colors` compares material rgba and ambient rgb, `material_set_lit_channel` / `material_set_unlit_channel` compare chanConfig, `build_simple_material` compares the inputs, `material_check_specular_color` the specular rgb), the TEXMTX0/PTTEXMTX0 sphere map matrices
(loaded once per model). The cache is per model draw: a model drawn after another starts from
its first shape again, so a shape whose blend equals its model's first shape never calls
`GXSetBlendMode` itself (and a material callback's own blend survives it). The post-add stage
check compares `postAddTevStage` but stores into `postMultTevStage` (original bug, see section 7, B4).

## 6. FIFO writes and the locked cache

Direct GX FIFO (0xCC008000) writes, bypassing the SDK:

| function | writes |
|---|---|
| `load_gx_pos_nrm_mtx(mtx, id)` (gxutil, asm) | XF load (0x10) of 12 floats at id*12 (position matrix) and 9 floats at 0x400 + id*9 (normal matrix) = GXLoadPosMtxImm + GXLoadNrmMtxImm(mtx, id*3) |
| `g_smth_with_gpu_and_locked_cache_mtx` | the same for the matrix at 0xE0000000 (mtxA), slot 0 |
| `set_material_ambient_regs` (asm) | XF 0x100A AMBIENT0, XF 0x100C MATERIAL0 (colours quantised through GQR2 and the locked cache scratch at 0xE0000098..0x9F, constant at 0xE00001A8) |
| fog (`fn_80066520`, `g_something_with_raster_state`, `fog_enable_for_shape`) | BP 0xF2 fog colour, BP 0xF1 fog type field (bits 21-23), with `gx->bpSentNot = 0` |
| `set_cull_mode_hw` (`write_gen_mode_reg`) | BP genMode (cull mode bits 14-15) from `gx->genMode` |
| `g_write_to_gfx_fifos` | 0x40 CALL_DISPLAY_LIST, address, size |
| `write_strips_f32` / `write_strips_s16` | deformable vertices (draw opcodes 0x98/0x99, u16 count, attributes) |

Locked cache (0xE0000000, 16 KB scratch): mtxA (mathutil's matrix stack top) at 0xE0000000, the
material colour scratch, the skinning DMA buffers at 0xE0003800. `fn_8006ABF0` (init) asks
avsystem how many entries are registered and reserves locked-cache space for them
(`g_something_with_locked_cache`), and `g_memcpy_using_locked_cache` (memcpy_lc.c) copies through it.

## 7. Differences of the PC port (`avdisp_shim.c`, gx_core fog) from the original

Historical: `avdisp_shim.c` was removed in phase 2 (section 8.5), the port now runs the original
code; the table documents what changed with it.

Legend: **V** = likely visible in game, (v) = visible only in special cases, - = not visible /
dead path. "Port bug" = worth fixing separately; the port was not changed in this task.

Found by reading the decompiled code against `avdisp_shim.c` (pc_port x64 branch, commit
c13a358) and gx_core.c; counts of affected models come from a scan of all 540 GMA files on the
disc (`stage/` = story/challenge stages, `bg/` = backgrounds, `ape/` = monkeys, `init/` = common).

### Likely visible port bugs

| id | where (original) | original | port | visible |
|---|---|---|---|---|
| A1 | `init_material_cache` | model direction for the view/world specular sphere maps = `s_defaultModelDir` (0,0,-1): the bounding-sphere version only runs with `lbl_80199328`, which is never set | `material_begin_model` always uses the direction to the near side of the bounding sphere (SMB1 behaviour) | **V**: every VIEW_SPECULAR (1968 models: 1649 stage, 122 bg, 189 init) and WORLD_SPECULAR (2702) layer - shine/reflection textures slide across objects as they move off the screen centre and differ between objects; on GC the mapping is the same for all objects (depends only on their normals) |
| A2 | `fn_80066C98` (+ avload `fn_80065C94`) | replaces the image of texture group 5 of a monkey part model (alternate colour TPL `ape_rep_tpls`, ape.c fn_1_113F64/fn_1_113FF8) | both are stubs (stubs_gen.c) | **V**: background guest monkeys with `colorIdx` != 0 (bg_guest.c) all show the default colour; bg 0x1E guests do not get the stage texture swap |
| C1 | `build_tev_layers` type 3 (bump) | texture reloaded into texmap+1, swap (0,1), GX_TG_BUMP0 texgen, colour = TEXC + prev | MTX2x4 texgen, colour inputs ignore the texture, sets `unk20`/`texCoordId2`/`texMapId2` that the original never sets here | (v): only `stage/st186.gma:BUMP_TEST_NOCOLI_Z` has such a layer |
| D4 | `write_strips_f32` / `write_strips_s16` | TEX1 and TEX2 are sent for deformable shapes that have them | only TEX0 is emitted for deformable (SKIN/EFFECTIVE) shapes | **V**: 47 models with second/third UV sets whose second layer samples TEX1: the boat-style wave grids `WAVE_GRID*_vtx` in st138-st140, MeeMee's body `HIHI_BODY_SKL` (madh_h, madspa_h), `WA2_SHIP_HO_*_skin` (bg_wat2/bg_au_wat2), `LAV_DRAGON_LAVA_A_skin`, `WHA_WAVE_A_skin`, `SPIRAL_B*_vtx` (m_boa2) - their 2nd/3rd layers sample garbage/constant UVs |
| G1 | gxutil `g_something_with_fog` | unchanged parameters (incl. projection near/far) return early even while fog is switched off by `g_something_with_raster_state(0)`: fog stays off until raster_state(1) | `if (s_fog_on && same) return;` - an unchanged call re-enables fog | (v): any caller that turns fog off and then re-sends the same fog without raster_state(1); avdisp_wrap always calls raster_state(1) first, so only direct callers (65 call sites) - needs a runtime check |
| B4 | `build_tev_material` post add | compares `postAddTevStage` (never updated) but stores the stage into `postMultTevStage`: with post multiply AND post add active, a later shape whose post-multiply stage lands on the previous shape's post-add index skips rebuilding it and keeps prev + K3 | always builds correct stages | (v): GC shows a glitch the port does not (models drawn with both post colours, consecutive shapes with different layer counts) - the port is "more correct" |

### Other differences (low or no visibility)

| id | original | port | visible |
|---|---|---|---|
| A3 | `avdisp_init_state` sets the infinite light dir (0,1,0), colour 1 | defaults (0,0,-1) | -: light.c sets both whenever an infinite light is used |
| A4 | XF ambient/material colours quantised by `psq_st` (GQR2), post colours `fctiwz` (truncate, no clamp: > 1.0 wraps) | `unit_to_u8` (round, clamp) | -: +-1 LSB, or only for out-of-range colours |
| A5 | screen refraction layer for shape flag 0x200 (`build_refraction_layer`) | not implemented | -: needs `lbl_80199334`, which is never set (5 models carry the flag: bg_bns2 BNS_LIGHTMAP, mdl_monkey_dm backblock_dome, st186 UFOs) |
| B1 | postTexMtxId starts at 0x4C (PTTEXMTX4) | 0x49 (PTTEXMTX3) | (v): a material callback allocating post-transform matrices from `info.postTexMtxId` uses another slot; visible only if PTTEXMTX3 is in use by something else in the same shape |
| B2/C2 | every layer stage resets its indirect state and swap mode | no per-stage reset in the shim | -: compensated by gx_core `gxfx_leave()` (called per shape via `gx_ui_tev_disable`), which resets all indirect stages and swap modes |
| B3 | NumChans(1) every shape; NumTevStages/TexGens/IndStages cached | set every shape, NumChans never | - |
| B5 | `build_view_specular_layer_lit`, forced simple path, global blend overrides | missing | -: switches never set in retail |
| B6 | sphere map look-at via `g_math_unk12(&zero, &modelDir)` | own `lookat_origin` with up (0,1,0) | (v): check the up-vector convention of g_math_unk12 (mathutil) if view-specular reflections look rotated |
| B7 | TEXMTX0 = mtxA rotation when the first specular layer of the model is built | `s_gx_slot_mtx[0]` | -: the same as long as slot 0 was loaded from mtxA (avdisp_wrap does) |
| C3 | world specular K1 = byte x light colour truncated | rounded and clamped | -: only for light colours > 1 |
| C4 | unlit material alpha truncated | clamped | - |
| C6 | `fn_800694F4` resets material alpha, runs `avdisp_init_state`, clears gxcache | does not | - |
| C8 | textures reloaded only when the layer index changes / flag 0x10000; K colours once per model | every layer | -: same output |
| C9 | matrix pool: arena path leaves the table uninitialised, `draw_poly`/`pointer_range_advance` return values | static pool initialised to identity, void returns | - |
| D1 | custom material callback (`fn_80069AC0`): its result decides whether the shape is drawn | honoured only while `gx_tex_gxfx_active()`; a 0 result falls through to the GMA material | (v): every callback in the game (shadows, shadow_tex, polydisp, mirror, wormhole, whale, spa2, background) returns 1, so only the gxfx condition matters |
| D2 | `avdisp_end_model` resets material alpha to 1.0 after every draw | never reset | -: avdisp_wrap re-applies the state alpha before every draw |
| D3 | extra display lists (dispListFlags & 0xC): matrices always loaded, both lists always called, cull FRONT/BACK even for DOUBLE_SIDED | matrices only for stitching, each list gated by its bit, CULL_NONE for double-sided | -: 6 models (`*_c_hara` crowd characters), none double-sided |
| D5 | 16-bit deformable vertices sent raw (VAT frac bits) | decoded with constants | -: constants equal the game's VAT (gxsync.c) |
| D6 | display list record/replay (model flags 0x20/0x40) | not implemented, always re-emitted | - |
| D7 | SKIN+16BIT models are skinned; SKIN+STITCHING models are not skinned | skips SKIN+16BIT, skins SKIN+STITCHING | -: no such models on the disc |
| D8 | stitching base = mtxA at draw time | GX slot 0 | -: identical when the caller loads slot 0 from mtxA |
| D9 | cull set in genMode directly, cached in `lbl_80199378`, written back into gxcache | `GXSetCullMode_cached` per list | - |
| D10 | no magic check; invalid entry name "Invalid Model" | magic check, "invalid_model" | - (name lookups only) |
| D11 | `fn_8006ABF0` reserves locked cache | stub | - |
| D12 | translucent-only deformable draw does not advance the index stream over opaque shapes | mirrored | - (original quirk kept) |
| G2 | fog only re-programmed when near/far changed through the gxutil projection wrappers | port fog uses view depth directly | (v): a projection set with plain GXSetProjection keeps stale near/far on GC |
| G3 | ortho fog types | fog disabled for ortho projections | -: the game uses perspective fog |
| G4 | `gxutil_init` stores fog type 4 (PERSP_EXP) start = end = 0, disabled | type 0 | -: every fog user sets the parameters first |

Previously fixed in the port and now confirmed by the decompiled code: the per-model blend cache
(set from the first shape in `init_material_cache`, per shape only on change, so a material
callback's own blend survives), list 0 = FRONT / list 1 = BACK culling with the mirror mask,
layer flag 0x20000 selecting TEXMTX2, alpha-blend swap tables, colour/alpha combine modes,
world specular stages and matrices, post stages, `fog_enable_for_shape`.

## 8. Plan: drawing with the compiled original

Goal: compile `src/dol/{gxutil,avload,avdisp}.c` into the port and delete most of
`avdisp_shim.c` (and the avload half of `endian_gma.c`), so the port inherits the original's
material/cache/cull/callback semantics instead of re-deriving them. Today the port compiles no DOL
code (`GXCallDisplayList`, `GXSetVtxDesc`, `GXClearVtxDesc`, `GXSetVtxAttrFmt` are stubs in
`stubs_gen.c`; gx_core re-implements gxutil's fog in C).

### 8.1 What has to exist on the PC side

1. **A display-list interpreter in gx_core** (`GXCallDisplayList(void *dl, u32 size)`): a GX
   command parser over big-endian bytes, driven by the CURRENT vertex descriptor and vertex
   attribute format, not by the shape's `vtxAttrs` argument as `parse_disp_list` does now.
   Opcodes: 0x00 NOP, 0x08 CP (VCD/VAT/array base+stride loads), 0x10 XF register/matrix loads,
   0x20/0x28/0x30/0x38 indexed XF loads, 0x40 call DL (nested), 0x48 invalidate vertex cache,
   0x61 BP, 0x80-0xB8 draws (prim | vtxfmt). GMA display lists only contain draws with DIRECT
   attributes, but the parser should be generic so that other users (title logos, NL models if
   ever moved over) work.
2. **Real `GXClearVtxDesc` / `GXSetVtxDesc` / `GXSetVtxAttrFmt` (+ `GXSetArray`)** state in
   gx_core. The vertex formats the game sets up (VTXFMT0 = f32, VTXFMT1 = s16 with pos/tex frac
   13, nrm frac 14, see gxsync.c) must come from those calls, not from the constants
   `POS/NRM/TEX_S16_SCALE` in the shim. Indexed attributes (`GX_INDEX8/16` + `GXSetArray`) are
   needed for a complete parser (array base pointers are GC addresses -> host pointers through
   the GC RAM mapping; 64-bit: they are 32-bit values, so store them as `u32`/DPTR).
3. **A decoder for the direct FIFO writes.** On PC `GXWGFifo` must not be a store to 0xCC008000.
   Change the macro (gx.h already does this for immediate-mode vertex data) to typed sinks
   `pc_gx_fifo_u8/u16/u32/f32` that feed the same command parser as (1), with a small state
   machine for multi-word commands: XF loads (matrices from `load_gx_pos_nrm_mtx`, AMBIENT0/
   MATERIAL0 from `set_material_ambient_regs`), BP 0x61 (genMode cull from
   `set_cull_mode_hw`, fog 0xF1/0xF2 from gxutil), 0x40 call DL
   (`g_write_to_gfx_fifos`), and draw opcodes followed by vertex data (deformable models).
   `gx->bpSentNot`, `gx->genMode` (`__GXData` 0x204) need a stub `__GXData` object.
4. **C versions of the asm functions** (`#ifndef __MWERKS__`): `load_gx_pos_nrm_mtx`,
   `g_smth_with_gpu_and_locked_cache_mtx`, `set_material_ambient_regs` (SMB1's C version of
   set_tev_material_ambient_colors), `g_write_to_gfx_fifos` (-> `GXCallDisplayList`),
   `write_strips_f32`/`write_strips_s16` (strip writers), `skin_model_vertices` (skinning: drop
   the locked-cache DMA, read the skin source directly), `write_gen_mode_reg`, `fn_800698C0`. The C
   versions must be written to produce the same FIFO stream as the asm (that is what makes them
   testable, see 8.3).
5. **A host buffer for the locked cache** (done in dolswap2). 0xE0000000 cannot be mapped on
   32-bit Windows (kernel half), so `LOCKED_CACHE` is `pc_locked_cache` on PC (pc_port
   `locked_cache.c` / `pc_locked_cache.h`: one 16 KB 32-byte aligned buffer). Its layout follows
   the GC boot (`init_loched_cache(1)`, `g_init_locked_cache_mtx_stack(0x20, 1)`): mathutil's
   data block at 0 (mtxA 0x00, mtxB 0x30; avdisp writes mtxA through both `mtxa` and
   `LC_MTX`), blocks 0-4 reserved (GC: graphics_info 0x1C0, current_gx_settings 0x1E0), the
   matrix stack in blocks 5-6 (0x1400), blocks 14-15 reserved for the skinning DMA (0x3800).
   The 1 KB block allocator `g_something_with_locked_cache` / `fn_80064FE0` / `fn_800650C8`
   is a C copy of avsystem's: main_loop's ord-table block gets block 7 (0x1C00) and
   `fn_8006ABF0` the remaining 6 KB at 0x2000, as on GC. The quantisation constant at
   0xE00001A8 is only used by the asm material colour function and disappears with its C
   version.
6. **64-bit: pointer fields of disc structs as `DPTR`** (docs/x64.md; done in dolswap2):
   `include/gma.h` is the one definition of GMATevLayer, GMAModel, GMAShape,
   GMAExtraDispLists, GMADeformHeader, GMAModelEntry, GMA, TPL and TPLTextureHeader for
   avdisp.c, avload.c, the RELs (avdisp.h and bitmap.h include it) and the port, with DPTR on
   GMAModel.texObjs/dlRecordPtr, GMATevLayer.texObj/imagePtr, GMAShape.recordedDispLists[2],
   GMAModelEntry.model/name, GMA.modelsBase/modelEntries/namesBase, TPL.texHeaders/
   fileData/texObjs, and PC static asserts on the GC offsets/sizes. REL names won:
   TPLTextureHeader.unkC is avload's max LOD, TPL.texObjs is avload's flags word (0, bit 0 =
   don't free). GXColor/GXTexObj live in `gxtypes.h`, Vec/Mtx in `mathtypes.h`, so the DOL
   files include gma.h without the REL prototypes. GXTexObj arrays come from
   `alloc_from_set_heap` (game heap in GC RAM, OK for DPTR). `data_buffer` / `lbl_80199384`
   and the callback pointers are plain pointers in .sbss and stay native, but
   `lbl_80199320` (TEV material callback, swapped by `fn_80066A58(u32)`) holds a function
   pointer in a `u32`: works below 4 GiB, should become `uptr` on PC. The callback argument
   structs (`MaterialCallbackArg`, 0x38 bytes on GC, 0x48 on x64) have the same field types
   as the REL's `struct BallEnvArg`, so both grow alike. Function pointers cannot be
   `__ptr32` (clang 19): keep them native.
7. **Byte order** (endian_gma.c; done in dolswap2): the load-time swap
   (`pc_swap_gma_model`, right after the read in avload.c) makes everything the C code
   reads native, and only the GX command streams stay big-endian. The contract (top of
   `endian_gma.c`):
   * native: archive/entry table, GMAModel header, GMATevLayer flags/texIndex and the
     combine-mode word `unk10` (@0x10: the original reads `unk10 & 0xF`, `fn_80066C40`
     does `unk10 = (unk10 & 0xFF) | modes`), bind matrices, all GMAShape headers, the
     extra-list sizes, GMADeformHeader, the SKIN bone parent table, and the deformable
     payload: f32 models' u32 index streams, f32 vertex words and skin source entries;
     GCMF_16BIT models' u16 index streams and the 12 s16 of each 0x20-byte vertex
     (pos 0x00, nrm 0x06, tex0-2 0x0C/0x10/0x14). Only one 16-bit deformable model exists on
     the disc: `ICOSA_BALL` of init/m_race.gma (race2 walks its vertices through
     `fn_800698C0`).
   * bytes: colours (shape RGBA8, vertex RGBA8 @0x30 f32 / @0x18 16-bit), u8 fields, names.
   * big-endian: static display lists (shape + 0x60 and the extra lists); they go to the GX
     parser, which reads them like the hardware.
   So the C versions of `write_strips_f32`/`write_strips_s16` read native u32/u16 indices
   and native f32/s16 vertex components and feed them to the FIFO sink as values;
   `fn_800698C0`/`fn_80069870`/`fn_8006991C`/`fn_80069964` hand native data to REL code.
8. **Symbols**: the shim's functions must be removed one by one as the compiled ones are linked
   (same names); `stubs_gen.c` entries `fn_80066C98`, `fn_80065C94`, `fn_8006ABF0`,
   `GXCallDisplayList`, `GXSetVtxDesc`, ... go away with them. gx_core's fog functions
   (`g_something_with_fog`, `fn_80066520`, `g_something_with_raster_state`, `fog_enable_for_shape`) are
   replaced by gxutil.c plus BP-register decoding (fog type/colour/range into the shader
   constants) - this also fixes G1 (section 7).

### 8.2 Order of work (each step keeps the port playable)

1. Header unification (`include/gma.h`, DPTR) and the locked-cache macro, GC build byte-identical
   (21/21) - no PC behaviour change.
2. gx_core: vertex descriptor/VAT state, `GXCallDisplayList` parser (DIRECT + INDEX8/16), FIFO
   sinks with the command state machine. Switch the shim's `parse_disp_list` to call the new
   parser first (same output, now driven by GX state set by the shim) - validates the parser on
   all GMA content while the shim still builds the materials.
3. Compile gxutil.c (C paths), drop gx_core's fog re-implementation (fog through BP regs).
4. Compile avload.c (loaders + `g_init_gma_texture`), drop the shim's texture init and the GMA
   loader half of endian_gma.c (keep the swap).
5. Compile avdisp.c's material code (parts A/B/C: material cache, `func3`, layer builders,
   channel setup) and call it from the shim's `draw_shape` instead of `build_tev_material` /
   `bind_shape_material`. Biggest visible change: removes most of section 7.
6. Compile the draw functions (part D) and the asm C-versions; delete the rest of the shim
   (`draw_model`, `draw_shape`, deformable emitters, skinning, matrix pool).
7. Turn the CMake option on by default after the comparison runs below are clean.

### 8.3 Tests

* **FIFO stream equivalence**: build the C versions of the asm functions natively and in a GC
  harness (Dolphin or the decomp's ppmtool/memcard tools are not enough; use a small host test
  that runs the C function with a recording FIFO sink and compares with a recording of the asm
  made in Dolphin's FIFO player, or run the matching asm under a PPC interpreter such as the
  REA replay machine on main.dol). One recorded stream per function: matrix upload, material
  colours, a 16-bit and an f32 deformable shape, a skinned model.
* **Display list parser**: unit test that feeds every display list of every GMA on the disc (both
  windings, extra lists, 16-bit and f32 formats) through the parser and through the old
  `parse_disp_list`, comparing the emitted vertex streams bit for bit.
* **Material state**: per model, dump the GX state after each shape's material (TEV stages, orders,
  konst, swap tables, texgens, blend, channels, fog) from the shim path and from the compiled path
  (`--trace-frame`); the differences must be exactly the entries of section 7 (each one then
  checked visually).
* **Frame dumps**: the existing harness (`tools/x64test/modes.sh`) on 32-bit and x64, GL and
  D3D12, for story stages with refraction/water (World 2/3), the ape/monkey select screen,
  party games with stitched/skinned characters (Fight, Boat, Billiards), comparing old vs new and
  against Dolphin screenshots where section 7 predicts a visible change.
* GC build `dtk shasum -c` 21/21 at every step (all PC code under `#ifndef __MWERKS__`).


### 8.4 Phase 1 (branch dolswap1): compiled into the port

`checksum.c`, `gxcache.c`, `gxutil.c` and `avload.c` are compiled into the port (explicit
`GAME_SOURCES` entries); avdisp.c is not. PC-only hooks (all `#ifndef __MWERKS__`, GC 21/21):

* gxcache.c: the cache is a host static (`s_pcGxCache`, 0xCA0); `fn_800694F4` clears it and
  pc_port main.c runs `gxutil_init` + `fn_800694F4` before the REL (the DOL init order). Setters
  skipped because nothing changed still call `pc_gx_tev_touch` (TEV/channel setters: keeps the
  GXFX shader-path selection) and `pc_gx_texmap_refresh` (texture loads: re-binds the map's last
  object for EFB copies / re-inited records). `pc_gxcache_forget_tev` marks the TEV, swap,
  indirect, texgen and channel entries unknown; gx_core's `gxfx_leave` (run per avdisp-shim shape
  and at frame start) calls it because it resets that state behind the cache.
* gxutil.c: BP writes (fog select 0xF1, fog colour 0xF2) go to `pc_gx_fifo_u8/u32` (gx_core
  decodes them); `fn_80066520` takes the colour by value on PC (MWCC passes it by reference); the
  two asm matrix uploads stay in avdisp_shim.c (they shadow the slot matrices for the stitching
  path).
* avload.c: DPTR fields; `pc_swap_gma` / `pc_swap_tpl` / `pc_swap_gma_model` right after the read;
  `os_free_to_heap_wrapper` (and the REL's `free_from_current_heap`) free to the owning heap.
  The avsystem function-pointer table and its setters are `pc_port avsystem_pc.c` (avsystem.c is
  not decompiled). `g_init_gma` / `g_init_gma_model_materials` are still the stand-ins
  (endian_gma.c / avdisp_shim.c); `fn_80066C98` is a verbatim copy in avdisp_shim.c (A2 fixed:
  the guest monkeys of the futsal stadium get their `*_rep.tpl` colours, as in Dolphin).
* G1 is now the original behaviour (fog stays off for unchanged parameters until raster_state(1)).

For phase 2: delete `fn_80066C98`, `fn_80066C40` (Billiards blend nibbles), the texture/matrix
helpers and `g_init_gma*` from the shim; move `load_gx_pos_nrm_mtx` /
`g_smth_with_gpu_and_locked_cache_mtx` into gxutil.c C versions; once the original avdisp issues
its own cached setters, `gxfx_leave`'s resets and `pc_gxcache_forget_tev` must go (they defeat the
cache across shapes); `set_cull_mode_hw` writes `current_gx_settings->cullMode` and genMode
(BP 0x00) - extend the gx_core BP decoder; `GXInitTexObjData` exists in gx_core.

### 8.5 Phase 2 (branch dolswap2): the original renderer

`src/dol/avdisp.c` is compiled into the port and `pc_port avdisp_shim.c` is gone: materials,
material cache, culling, stitching, deformable/skinned drawing, the matrix pool, `g_init_gma*`,
`fn_80066C40` / `fn_80066C98` and the deformable accessors (`fn_80069870`, `fn_8006991C`,
`fn_800698C0`, formerly in mini_globals.c) are all the decompiled code. PC-only parts (all
`#ifndef __MWERKS__`, GC 21/21):

* C versions of the asm functions that write the same FIFO stream as the asm through gx_core's
  typed sinks (`pc_gx_fifo_u8/u16/s16/u32/f32`, native values; gx_core serializes them as GC
  big-endian bytes and decodes them with the same command processor as `GXCallDisplayList`):
  `set_material_ambient_regs` (XF 0x100A/0x100C, GQR2 u8 quantisation = `pc_psq_st_u8`),
  `g_write_to_gfx_fifos` (0x40 call display list), `write_strips_f32` / `write_strips_s16`
  (draw 0x98/0x99 + vertex data), `write_gen_mode_reg` (BP genMode, gx_core takes the cull bits),
  `skin_model_vertices` (same arithmetic order, skin source read directly instead of through
  the locked-cache DMA), `fn_800698C0`; in gxutil.c `load_gx_pos_nrm_mtx` /
  `g_smth_with_gpu_and_locked_cache_mtx` (XF matrix loads).
* `OSGetArenaHi`/`OSSetArenaHi` take/return u32 on PC; pointer <-> integer casts use `uptr`.
* `g_init_gma_model_materials`: a layer whose texture index is past the TPL's table (community
  stages) gets an empty texture instead of a header read past the table.
* avload.c `g_init_gma_texture`: an invalid TPL texture (format flag 0x100) keeps an empty texture
  object instead of `texObj = NULL`: the shape's material loads it through the pointer and address
  0 is not mapped on PC (stage 189 crashed since phase 1, when avload.c was compiled).
* mathutil.c: `mtx_mult` exported, `g_math_unk12` (0x80064084) added.
* gx_core no longer resets TEV / swap / indirect state at frame start (`gxfx_leave` and
  gxcache's `pc_gxcache_forget_tev` are gone): GX state persists across shapes and frames as on
  GC and the cache stays exact. Texgens read TEX1/TEX2 whenever a command-processor draw's
  vertex descriptor streams them (was the shim's `gx_set_multi_texcoord` toggle).

The section 7 differences of the shim are therefore gone (A1, B*, C*, D*); the expected visible
ones were A1 (model direction (0,0,-1)) and D4 (TEX1/TEX2 of deformable shapes, 204 lists /
23444 vertices on the disc now stream them). Tests: `SMB2_DL_SELFTEST=1` (decoder unit test,
every GMA display list and deformable list on the disc through the compiled avdisp.c FIFO
writers vs the old shim interpreter: 0 mismatches). Against Dolphin (scenes of the dolswap2
evidence set): A1 is fixed (st106 checkered gold sphere, st215 chrome tube, Dr. Bad-Boon's
monocle and eyes now shine like on GC), D4 is fixed for the WA2_SHIP sails (st136: the second
layer's fine pattern instead of long streaks). The whale sea of bg_wha2 (st18) still differs from
Dolphin (foam blotches / tinted far water missing): that water is drawn through bg_whale's own
TEV setup and EFB copies, not a D4 case, and looked the same before phase 2.
