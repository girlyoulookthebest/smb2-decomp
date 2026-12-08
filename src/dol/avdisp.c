/**
 * avdisp.c (main.dol)
 *
 * The GMA model renderer ("avdisp"): builds TEV materials from GMA shape / TEV layer
 * descriptions (with a per-model material cache in s_materialCache), calls the shapes' display
 * lists, draws skinned/deformable ("effective") models by writing vertices straight into the
 * GX FIFO, and keeps the global render state (ambient, light mask, post multiply/add colours,
 * custom texture matrix, fog, ...). The higher level API (culling, depth sorting, the render
 * state block) lives in main_loop.rel (avdisp_wrap.c).
 *
 * SMB1's avdisp.c is the ancestor of this file; SMB2 moved the loaders to avload.c and added
 * the extra texture/indirect layers.
 *
See docs/avdisp.md for how the renderer works.
 */

#include "types.h"
#include "gma.h"  /* GXColor, GXTexObj, Vec, Mtx and the GMA/TPL structs */

/* nothing in this file is auto-inlined (only explicit inline functions are) */
#pragma auto_inline off

/* ------------------------------------------------------------------------------------------
 * Common types
 * ------------------------------------------------------------------------------------------ */

#define GXWGFifo (*(volatile union { u8 u8; s8 s8; u16 u16; s16 s16; u32 u32; s32 s32; float f32; } *)0xCC008000)

/* the locked cache (scratch RAM) */
#ifdef __MWERKS__
#define LOCKED_CACHE ((u8 *)0xE0000000)
#else
/* PC: 0xE0000000 can't be mapped; one host buffer stands in (pc_port locked_cache.c,
 * pc_locked_cache.h: mathutil's mtxA at offset 0, as on GC) */
extern u8 pc_locked_cache[0x4000];
#define LOCKED_CACHE (pc_locked_cache)
#endif

struct GXData
{
    /*0x00*/ u16 unk0;
    /*0x02*/ u16 bpSentNot;
    /*0x04*/ u8 filler4[0x204 - 0x4];
    /*0x204*/ u32 genMode;  /* shadow of the BP genMode register (cull mode in bits 14-15) */
};
extern struct GXData *gx;

/* Running TEV stage / texcoord / texmap allocation while a material is built */
struct TevStageInfo
{
    /*0x00*/ s32 tevStage;
    /*0x04*/ s32 texCoordId;
    /*0x08*/ s32 texMtxId;
    /*0x0C*/ s32 texMapId;
    /*0x10*/ s32 tevIndStage;
    /*0x14*/ s32 postTexMtxId;
    /*0x18*/ u32 unk18;
    /*0x1C*/ s32 unk1C;
    /*0x20*/ u32 unk20;
    /*0x24*/ s32 texCoordId2;
    /*0x28*/ s32 texMapId2;
};  /* size = 0x2C */

/* Per-model material cache (0x80194160, 0xA0 bytes). Fields are filled in as they are understood. */
struct MaterialCache
{
    /*0x00*/ u8 unk0;  /* 1 = first shape of the model since init */
    /*0x01*/ s8 tevStageCount;  /* tevLayerCount of the last shape (0 for simple material) */
    /*0x02*/ u8 chanConfig;
    /*0x03*/ s8 numTevStages;
    /*0x04*/ s8 numTexGens;
    /*0x05*/ s8 numIndStages;
    /*0x06*/ u8 filler6[2];
    /*0x08*/ s32 postMultTevStage;
    /*0x0C*/ s32 postAddTevStage;
    /*0x10*/ GXColor materialColor;
    /*0x14*/ GXColor ambientColor;
    /*0x18*/ GXColor specularColor;
    /*0x1C*/ s32 colorIn;
    /*0x20*/ s32 alphaIn;
    /*0x24*/ s32 blendSrcFactor;
    /*0x28*/ s32 blendDstFactor;
    /*0x2C*/ u32 tevLayerFlags[3];
    /*0x38*/ u32 unk38;
    /*0x3C*/ u16 tevLayerIdxs[3];
    /*0x42*/ u8 filler42[2];
    /*0x44*/ s32 texMtx0Valid;  /* GX_TEXMTX0 = mtxA rotation loaded */
    /*0x48*/ s32 ptTexMtx0Valid;  /* GX_PTTEXMTX0 (view specular sphere map) loaded */
    /*0x4C*/ s32 unk4C;
    /*0x50*/ s32 viewSpecularColorValid;
    /*0x54*/ s32 worldSpecularColorValid;
    /*0x58*/ Vec modelDir;  /* view space direction to the near side of the bounding sphere */
    /*0x64*/ u8 filler64[0xA0 - 0x64];
};

/* TEV colour/alpha input of the next stage while a material is built (B/C) */
struct TevInputState
{
    /*0x00*/ s32 haveNewColorIn;
    /*0x04*/ s32 haveNewAlphaIn;
    /*0x08*/ s32 colorIn;  /* GX_CC_RASC, GX_CC_C0 (unlit) or GX_CC_CPREV */
    /*0x0C*/ s32 alphaIn;
    /*0x10*/ s16 colorMode;  /* diffuse layer colour combine, GMATevLayer.unk10 bits 0-3 */
    /*0x12*/ s16 alphaMode;  /* bits 4-7 */
};  /* size = 0x14 */

/* ------------------------------------------------------------------------------------------
 * External functions
 * ------------------------------------------------------------------------------------------ */

void OSPanic(const char *file, int line, const char *msg, ...);
void *memset(void *dst, int c, u32 n);
void DCFlushRange(void *addr, u32 size);

void GXInitTexObj(GXTexObj *obj, void *image, u16 width, u16 height, int format, int wrapS, int wrapT, u8 mipmap);
void GXInitTexObjLOD(GXTexObj *obj, int minFilt, int magFilt, float minLod, float maxLod, float lodBias,
                     u8 biasClamp, u8 doEdgeLod, int maxAniso);
void GXInitTexObjData(GXTexObj *obj, void *image);
void GXLoadTexMtxImm(Mtx mtx, u32 id, int type);
void GXSetVtxDesc(int attr, int type);
void GXClearVtxDesc(void);
void GXCallDisplayList(void *list, u32 nbytes);
void GXSetCurrentMtx(u32 id);

/* gxcache.c */
void GXSetCullMode_cached(int mode);
void GXSetBlendMode_cached(int type, int src_factor, int dst_factor, int op);
void GXSetTevSwapModeTable_cached(int id, int red, int green, int blue, int alpha);
void GXSetTevSwapMode_cached(int stage, int ras_sel, int tex_sel);
void GXSetTevColorIn_cached(int stage, int a, int b, int c, int d);
void GXSetTevAlphaIn_cached(int stage, int a, int b, int c, int d);
void GXSetTevColorOp_cached(int stage, int op, int bias, int scale, u8 clamp, int out_reg);
void GXSetTevAlphaOp_cached(int stage, int op, int bias, int scale, u8 clamp, int out_reg);
void g_GXSetTevColorIn_GXSetTevAlphaIn_wrapper(int stage, int mode);
void g_GXSetTevOrder_wrapper(int stage, int coord, int map, int color);
void GXSetTevKColorSel_cached(int stage, int sel);
void GXSetTevKAlphaSel_cached(int stage, int sel);
void GXSetNumTevStages_cached(u8 nStages);
void GXSetTevKColor_cached(int id, GXColor color);
void GXLoadTexObj_cached(GXTexObj *obj, int id);
void GXSetNumIndStages_cached(u8 nIndStages);
void GXSetIndTexOrder_cached(int ind_stage, int tex_coord, int tex_map);
void g_GXSetIndTexMtx_wrapper(int mtx_id, float offset[2][3], s8 scale_exp);
void GXSetTevIndirect_cached(int tev_stage, int ind_stage, int format, int bias_sel, int matrix_sel,
                             int wrap_s, int wrap_t, u8 add_prev, u8 utc_lod, int alpha_sel);
void g_GXSetTevIndirect_zero_if_different(int tev_stage);
void GXSetTexCoordGen2_cached(int dst_coord, int func, int src_param, u32 mtx, u8 normalize, u32 pt_texmtx);
void GXSetNumTexGens_cached(u8 nTexGens);
void GXSetNumChans_cached(u8 nChans);
void GXSetZMode_cached(u8 compareEnable, int func, u8 updateEnable);

/* mathutil */
struct MathutilData
{
    Mtx mtxA;
};
extern Mtx *mtxa;  /* really struct MathutilData *: mtxA is its first member */
void mtxa_push(void);
void mtxa_pop(void);
void mtxa_from_identity(void);
void mtxa_from_translate_xyz(float x, float y, float z);
void mtxa_to_mtx(Mtx mtx);
void mtx_copy(Mtx src, Mtx dst);
void mtxa_tf_point(Vec *src, Vec *dst);
void mtxa_scale_s(float s);
void g_math_unk12(Vec *eye, Vec *target);  /* mtxA = look-at */
float vec_normalize_len(Vec *v);

/* gxutil.c */
extern float g_some_projection_matrix[7];
extern u32 s_vtxDesc;
void g_something_with_GX_vtx_desc(u32 attrs);
void load_gx_pos_nrm_mtx(Mtx mtx, int id);
void g_smth_with_gpu_and_locked_cache_mtx(void);
void fog_enable_for_shape(int enableFog);

/* avload.c */
void *alloc_from_set_heap(u32 size);
void g_init_gma_texture(struct GMATevLayer *layer, struct TPLTextureHeader *texHdr, struct TPL *tpl);

/* ------------------------------------------------------------------------------------------
 * This file's functions (address order)
 * ------------------------------------------------------------------------------------------ */

void g_something_with_texture_scroll_3(int id, Mtx mtx);
u32 fn_80066A58(u32 a);
void avdisp_set_post_mult_color(float r, float g, float b, float a);
void avdisp_set_post_add_color(float r, float g, float b, float a);
void g_avdisp_set_ambient(float r, float g, float b);
u32 fn_80066BE0(u32 lightMask);
void fn_80066BF0(Vec *dir);
void fn_80066C30(float r, float g, float b);
void fn_80066C40(struct GMAModel *model, u8 texGroup, int a, int b);
void fn_80066C98(struct GMAModel *model, u8 texGroup, void *image);
void build_refraction_layer(struct GMAShape *shape, struct TevStageInfo *info, struct TevInputState *state);
void set_material_ambient_regs(struct GMAShape *shape);
void avdisp_init_state(void);
void init_material_cache(struct GMAModel *model, struct GMAShape *shape);
/* 0x800677B4 - 0x80068580 */
void build_tev_material(struct GMAShape *shape, struct GMATevLayer *modelTevLayers);
void material_set_blend_mode(struct GMAShape *shape);
void material_set_stage_counts(struct TevStageInfo *info);
void build_diffuse_layer(struct TevStageInfo *info, struct TevInputState *state);
void build_view_specular_layer(struct TevStageInfo *info, struct TevInputState *state, u8 intensity);
void build_view_specular_layer_lit(struct TevStageInfo *info, struct TevInputState *state, u8 intensity);
/* 0x80068580 - 0x80069AE8 */
void build_tev_layers(struct GMAShape *shape, struct TevStageInfo *info, struct GMATevLayer *modelTevLayers,
                 struct TevInputState *state);
void build_simple_material(struct GMAShape *shape, struct TevStageInfo *info, struct TevInputState *state);
void material_set_lit_channel(struct GMAShape *shape);
void material_set_unlit_channel(struct GMAShape *shape, struct TevInputState *state);
void material_set_colors(struct GMAShape *shape);
void material_check_specular_color(struct GMAShape *shape);
void build_post_mult_stage(int tevStage);
void build_post_add_stage(int tevStage);
/* 0x80069AE8 - 0x8006AC38 */
void g_init_gma(struct GMA *gma, void *data, struct TPL *tpl);
GXTexObj *g_init_gma_model_materials(struct GMAModel *model, struct TPL *tpl, GXTexObj *texObjs);

/* ------------------------------------------------------------------------------------------
 * State (.bss 0x80190020, address order; accessed through one base register)
 * ------------------------------------------------------------------------------------------ */

static GXTexObj s_texObj20;  /* 0x80190020 */
static Mtx s_customTexMtx;  /* 0x80190040 */
static struct
{
    float r, g, b;
    float alpha;  /* material alpha */
} s_ambient;  /* 0x80190070 */
static Vec s_defaultModelDir;  /* 0x80190080, (0, 0, -1) */
static Vec s_infLightDir;  /* 0x8019008C */
static GXTexObj s_texObj78;  /* 0x80190098, 64x64 RGBA8 generated in avdisp_init_state */
static Mtx s_identityTexMtx;  /* 0x801900B8 */
static u8 s_unkTexImg[64] __attribute__((aligned(32)));  /* 0x80190100, 16x4 I8 */
static GXTexObj s_unkTexObj;  /* 0x80190140 */
static u8 s_texImg78[0x4000] __attribute__((aligned(32)));  /* 0x80190160 */
static struct MaterialCache s_materialCache;  /* 0x80194160 */

/* .sbss 0x80199320 */
/* (MWCC emits .sbss in reverse declaration order, so these are declared from the highest address down) */
static u32 lbl_80199390;
static u8 lbl_8019938C;
static u32 lbl_80199388;
static Mtx *lbl_80199384;  /* matrix pool (fn_80069578); stitching: transform matrices mtxa * *data_buffer[i] */
Mtx **data_buffer;  /* 0x80199380, bone matrix pointers (skin / stitching input) */
static s32 lbl_8019937C;  /* matrix pool came from the heap (free it) */
static u32 lbl_80199378;
static u32 lbl_80199374;
static int (*lbl_80199370)(void *);  /* custom material callback, replaces the TEV material setup */
static u32 lbl_8019936C;
s32 avdisp_use_post_mult_color;  /* 0x80199368 */
s32 avdisp_use_post_add_color;  /* 0x80199364 */
GXColor avdisp_post_mult_color;  /* 0x80199360 */
GXColor avdisp_post_add_color;  /* 0x8019935C */
static s32 s_useCustomTexMtx;  /* 0x80199358 */
static u32 s_lightMask;  /* 0x80199354 */
static float s_infLightRed;  /* 0x80199350 */
static float s_infLightGreen;  /* 0x8019934C */
static float s_infLightBlue;  /* 0x80199348 */
static u32 lbl_80199344;
static s32 lbl_80199340;
static s32 lbl_8019933C;
static s32 lbl_80199338;
static u32 lbl_80199334;
static GXColor lbl_80199330;
static float lbl_8019932C;
static s32 lbl_80199328;
static u32 lbl_80199324;
static u32 lbl_80199320;

/* ------------------------------------------------------------------------------------------
 * 0x80066A10 - 0x800677B4: state setters, init, material cache
 * ------------------------------------------------------------------------------------------ */

/* MWCC lays out .bss in order of first reference. s_texObj20 comes first, so the original had a
 * (dead-stripped) function using it before g_something_with_texture_scroll_3. */
#define FORCE_BSS_ORDER(var) void *_force_bss_order_##var(void) { return (void *)&var; }
FORCE_BSS_ORDER(s_texObj20)
FORCE_BSS_ORDER(s_customTexMtx)
FORCE_BSS_ORDER(s_ambient)
FORCE_BSS_ORDER(s_defaultModelDir)

void g_something_with_texture_scroll_3(int id, Mtx mtx)
{
    if (mtx != NULL)
    {
        mtx_copy(mtx, s_customTexMtx);
        s_useCustomTexMtx = 1;
    }
    else
        s_useCustomTexMtx = 0;
}

u32 fn_80066A58(u32 a)
{
    u32 old = lbl_80199320;
    lbl_80199320 = a;
    return old;
}

void avdisp_set_post_mult_color(float r, float g, float b, float a)
{
    if (r != 1.0f || g != 1.0f || b != 1.0f || a != 1.0f)
    {
        avdisp_use_post_mult_color = 1;
        avdisp_post_mult_color.r = r * 255.0f;
        avdisp_post_mult_color.g = g * 255.0f;
        avdisp_post_mult_color.b = b * 255.0f;
        avdisp_post_mult_color.a = a * 255.0f;
    }
    else
    {
        avdisp_use_post_mult_color = 0;
        avdisp_post_mult_color.r = 255;
        avdisp_post_mult_color.g = 255;
        avdisp_post_mult_color.b = 255;
        avdisp_post_mult_color.a = 255;
    }
}

void avdisp_set_post_add_color(float r, float g, float b, float a)
{
    if (r != 0.0f || g != 0.0f || b != 0.0f || a != 0.0f)
    {
        avdisp_use_post_add_color = 1;
        avdisp_post_add_color.r = r * 255.0f;
        avdisp_post_add_color.g = g * 255.0f;
        avdisp_post_add_color.b = b * 255.0f;
        avdisp_post_add_color.a = a * 255.0f;
    }
    else
    {
        avdisp_use_post_add_color = 0;
        avdisp_post_add_color.r = 0;
        avdisp_post_add_color.g = 0;
        avdisp_post_add_color.b = 0;
        avdisp_post_add_color.a = 0;
    }
}

void g_avdisp_set_ambient(float r, float g, float b)
{
    s_ambient.r = r;
    s_ambient.g = g;
    s_ambient.b = b;
}

u32 fn_80066BE0(u32 lightMask)
{
    u32 old = s_lightMask;
    s_lightMask = lightMask;
    return old;
}

void fn_80066BF0(Vec *dir)
{
    Vec *lightDir = &s_infLightDir;

    *lightDir = *dir;
    vec_normalize_len(lightDir);
}

void fn_80066C30(float r, float g, float b)
{
    s_infLightRed = r;
    s_infLightGreen = g;
    s_infLightBlue = b;
}

/* Sets the two 4-bit values in the low byte of unk10 for every layer of the given texture group */
void fn_80066C40(struct GMAModel *model, u8 texGroup, int a, int b)
{
    struct GMATevLayer *layer;
    int i;
    u32 val = (a & 0xF) | ((b & 0xF) << 4);

    for (i = 0, layer = model->tevLayers; i < model->tevLayerCount; layer++, i++)
    {
        if (texGroup == layer->texGroup)
        {
            layer->unk10 &= 0xFF;
            layer->unk10 |= val;
        }
    }
}

/* Replaces the image of every layer of the given texture group (NULL: back to the original) */
void fn_80066C98(struct GMAModel *model, u8 texGroup, void *image)
{
    int i;

    for (i = 0; i < model->tevLayerCount; i++)
    {
        if (texGroup == model->tevLayers[i].texGroup)
        {
            if (image != NULL)
                GXInitTexObjData(model->tevLayers[i].texObj, image);
            else
                GXInitTexObjData(model->tevLayers[i].texObj, model->tevLayers[i].imagePtr);
        }
    }
}

#define LC_MTX (*(Mtx *)LOCKED_CACHE)

static inline void mtxa_set_col2_zero_translate_z1(void)
{
    (*mtxa)[2][0] = 0.0f;
    (*mtxa)[2][1] = 0.0f;
    (*mtxa)[2][2] = 0.0f;
    LC_MTX[0][3] = 0.0f;
    LC_MTX[1][3] = 0.0f;
    LC_MTX[2][3] = 1.0f;
}

/* Screen-space refraction layer: when enabled (lbl_80199334), distorts s_texObj20 (a copy of the
 * frame buffer) through the shape normals and s_texObj78 (gradient) as an indirect texture,
 * using the current projection (g_some_projection_matrix) to map to screen space. */
void build_refraction_layer(struct GMAShape *shape, struct TevStageInfo *info, struct TevInputState *unused)
{
    float indMtx[2][3];
    GXColor kcolor;
    float scale;

    if (lbl_80199334 == 0)
        return;

    mtxa_push();
    GXLoadTexMtxImm(*mtxa, 30, 0);
    mtxa_set_col2_zero_translate_z1();
    GXLoadTexMtxImm(*mtxa, 45, 0);
    mtxa_from_identity();
    (*mtxa)[0][0] = 0.5f * -g_some_projection_matrix[1];
    (*mtxa)[1][1] = 0.5f * g_some_projection_matrix[3];
    (*mtxa)[0][2] = 0.5f;
    (*mtxa)[1][2] = 0.5f;
    GXLoadTexMtxImm(*mtxa, 76, 0);
    mtxa_from_identity();
    (*mtxa)[0][0] = 0.5f;
    (*mtxa)[1][1] = 0.5f;
    (*mtxa)[0][2] = 0.5f;
    (*mtxa)[1][2] = 0.5f;
    GXLoadTexMtxImm(*mtxa, 73, 0);
    mtxa_pop();

    GXLoadTexObj_cached(&s_texObj78, info->texMapId);
    GXSetIndTexOrder_cached(info->tevIndStage, info->texCoordId, info->texMapId);
    GXSetTexCoordGen2_cached(info->texCoordId, 0, 1, 45, 0, 73);
    indMtx[0][0] = 0.0f;
    indMtx[0][1] = 0.0f;
    scale = shape->unk3C * lbl_8019932C;
    indMtx[0][2] = 0.5f * -scale;
    indMtx[1][0] = 0.0f;
    indMtx[1][1] = 0.5f * scale;
    indMtx[1][2] = 0.0f;
    g_GXSetIndTexMtx_wrapper(1, indMtx, 1);
    GXSetTevIndirect_cached(info->tevStage, info->tevIndStage, 0, 7, 1, 0, 0, 0, 0, 0);
    info->tevIndStage++;
    info->texCoordId++;
    info->texMapId++;

    GXLoadTexObj_cached(&s_texObj20, info->texMapId);
    GXSetTexCoordGen2_cached(info->texCoordId, 0, 0, 30, 0, 76);
    kcolor = lbl_80199330;
    GXSetTevKColor_cached(1, kcolor);
    GXSetTevKColorSel_cached(info->tevStage, 13);
    GXSetTevSwapMode_cached(info->tevStage, 0, 0);
    g_GXSetTevOrder_wrapper(info->tevStage, info->texCoordId, info->texMapId, 4);
    GXSetTevColorIn_cached(info->tevStage, 0, 8, 14, 15);
    GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn_cached(info->tevStage, 0, 6, 6, 7);
    GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
    info->tevStage++;
    info->texCoordId++;
    info->texMapId++;
}

#ifndef __MWERKS__
/* PC port: the GX FIFO (0xCC008000) is gx_core.c's typed sinks, which decode the same command
 * stream (XF/BP register loads, call display list, draw commands followed by vertex data).
 * Values are passed as native typed values (not as big-endian bytes). */
void pc_gx_fifo_u8(u8 v);
void pc_gx_fifo_u16(u16 v);
void pc_gx_fifo_s16(s16 v);
void pc_gx_fifo_u32(u32 v);
void pc_gx_fifo_f32(float v);
#endif

/* Material / ambient colour registers for a shape (SMB1: set_tev_material_ambient_colors), written
 * straight to the XF registers. The locked cache holds the u8 <-> float quantisation constants. */
#ifdef __MWERKS__
asm void set_material_ambient_regs(register struct GMAShape *shape)
{
    nofralloc
    lis r10, 0xE000
    psq_l f5, 0x1a8(r10), 0, 2
    li r6, 0x10
    lis r9, 0xCC00
    ori r9, r9, 0x8000
    lwz r5, 0(shape)
    andi. r7, r5, 8
    bne custom_mat_amb
    ps_mr f0, f5
    ps_mr f1, f5
    andi. r7, r5, 0x80
    bne simple_material
    li r4, -1
    ps_mr f4, f5
    b write_regs
custom_mat_amb:
    psq_l f0, 8(shape), 0, 2
    psq_l f1, 10(shape), 1, 2
    ps_merge00 f1, f1, f5
simple_material:
    lhz r4, 4(shape)
    psq_l f4, 6(shape), 1, 2
write_regs:
    lis r7, s_ambient@h
    ori r7, r7, s_ambient@l
    psq_l f2, 0(r7), 0, 0
    psq_l f3, 8(r7), 0, 0
    ps_mul f0, f0, f2
    ps_mul f1, f1, f3
    psq_l f2, 17(shape), 1, 2
    ps_merge10 f2, f2, f2
    psq_st f0, 0x9c(r10), 0, 2
    psq_st f1, 0x9e(r10), 0, 2
    lwz r7, 0x9c(r10)
    li r8, 0x100a
    stb r6, 0(r9)
    stw r8, 0(r9)
    stw r7, 0(r9)
    ps_merge01 f4, f4, f3
    ps_mul f4, f4, f2
    sth r4, 0x98(r10)
    psq_st f4, 0x9a(r10), 0, 2
    lwz r7, 0x98(r10)
    li r8, 0x100c
    stb r6, 0(r9)
    stw r8, 0(r9)
    stw r7, 0(r9)
    blr
}
#else
/* PC port: the same register values as the asm (GQR2 = u8, scale 0: loads give 0..255, stores
 * saturate and truncate; the locked cache constant at 0x1A8 is 0xFFFFFFFF, avsystem.c) */
void set_material_ambient_regs(struct GMAShape *shape)
{
    u32 flags = shape->flags;
    float ambR, ambG, ambB, ambA, matB, matA;
    u8 matR, matG;

    ambR = ambG = ambB = ambA = 255.0f;
    if (flags & GMA_SHAPE_FLAG_CUSTOM_MAT_AMB_COLOR)
    {
        ambR = shape->ambientColor.r;
        ambG = shape->ambientColor.g;
        ambB = shape->ambientColor.b;
    }
    if (flags & (GMA_SHAPE_FLAG_CUSTOM_MAT_AMB_COLOR | GMA_SHAPE_FLAG_SIMPLE_MATERIAL))
    {
        matR = shape->materialColor.r;
        matG = shape->materialColor.g;
        matB = shape->materialColor.b;
    }
    else
    {
        matR = matG = 0xFF;
        matB = 255.0f;
    }
    ambR *= s_ambient.r;
    ambG *= s_ambient.g;
    ambB *= s_ambient.b;
    ambA *= s_ambient.alpha;
    matB *= 1.0f;
    matA = s_ambient.alpha * (float)shape->alpha;
    pc_gx_fifo_u8(0x10);
    pc_gx_fifo_u32(0x100A);
    pc_gx_fifo_u32(((u32)pc_psq_st_u8(ambR) << 24) | ((u32)pc_psq_st_u8(ambG) << 16)
                   | ((u32)pc_psq_st_u8(ambB) << 8) | pc_psq_st_u8(ambA));
    pc_gx_fifo_u8(0x10);
    pc_gx_fifo_u32(0x100C);
    pc_gx_fifo_u32(((u32)matR << 24) | ((u32)matG << 16) | ((u32)pc_psq_st_u8(matB) << 8)
                   | pc_psq_st_u8(matA));
}
#endif

/* avdisp_init: default render state, the built-in textures and the TEV swap tables */
void avdisp_init_state(void)
{
    GXColor zero = {0, 0, 0, 0};
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    Vec up;
    int ty, tx, j, i;
    u8 *tile;

    s_ambient.b = 1.0f;
    s_ambient.g = 1.0f;
    s_ambient.r = 1.0f;
    s_lightMask = 1;
    s_useCustomTexMtx = 0;
    mtxa_from_translate_xyz(0.0f, 0.0f, 1.0f);
    mtxa_to_mtx(s_identityTexMtx);
    GXLoadTexMtxImm(s_identityTexMtx, 33, 0);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    lbl_80199340 = -1;
    lbl_8019933C = -1;
    s_infLightDir = up;
    vec_normalize_len(&s_infLightDir);
    s_infLightRed = 1.0f;
    s_infLightGreen = 1.0f;
    s_infLightBlue = 1.0f;
    lbl_80199344 = 1;
    lbl_80199328 = 0;
    s_defaultModelDir.x = 0.0f;
    s_defaultModelDir.y = 0.0f;
    s_defaultModelDir.z = -1.0f;

    memset(s_unkTexImg, 0xFF, 32);
    memset(s_unkTexImg + 32, 0, 32);
    DCFlushRange(s_unkTexImg, 64);
    GXInitTexObj(&s_unkTexObj, s_unkTexImg, 16, 4, 1, 0, 0, 0);
    GXInitTexObjLOD(&s_unkTexObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);

    /* 64x64 RGBA8 gradient: G = x * 4, B = y * 4 (4x4 texel tiles, AR then GB) */
    tile = s_texImg78;
    for (ty = 0; ty < 16; ty++)
    {
        for (tx = 0; tx < 16; tx++)
        {
            for (j = 0; j < 4; j++)
            {
                for (i = 0; i < 4; i++)
                {
                    tile[(ty * 16 + tx) * 64 + (j * 4 + i) * 2 + 0] = 0;
                    tile[(ty * 16 + tx) * 64 + (j * 4 + i) * 2 + 1] = 0;
                    tile[(ty * 16 + tx) * 64 + (j * 4 + i) * 2 + 32] = (u8)(tx * 4 + i) << 2;
                    tile[(ty * 16 + tx) * 64 + (j * 4 + i) * 2 + 33] = (ty * 4 + j) << 2;
                }
            }
        }
    }
    DCFlushRange(s_texImg78, 0x4000);
    GXInitTexObj(&s_texObj78, s_texImg78, 64, 64, 6, 2, 2, 0);
    GXInitTexObjLOD(&s_texObj78, 3, 3, 0.0f, 0.0f, 0.0f, 0, 0, 0);

    lbl_80199334 = 0;
    lbl_80199330 = white;
    lbl_8019932C = 1.0f;
    GXSetBlendMode_cached(0, 1, 0, 0);
    GXSetTevSwapModeTable_cached(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable_cached(1, 0, 1, 2, 0);
    GXSetTevSwapModeTable_cached(2, 0, 1, 2, 1);
    GXSetTevSwapModeTable_cached(3, 0, 1, 2, 2);
    GXSetTevKColor_cached(0, zero);
    GXSetTevKColor_cached(1, zero);
    GXSetTevKColor_cached(2, zero);
    GXSetTevKColor_cached(3, zero);
    lbl_80199320 = 0;
    lbl_80199338 = 0;
    lbl_80199324 = 0;
}

/* Starts drawing a model (SMB1: init_tev_material_cache). Resets the material cache and sets the
 * colours and the blend mode from the model's FIRST shape; build_tev_material only changes
 * what differs from this per shape. */
void init_material_cache(struct GMAModel *model, struct GMAShape *shape)
{
    s_materialCache.unk0 = 1;
    if (model->flags & (GCMF_SKIN | GCMF_EFFECTIVE))
        shape = (struct GMAShape *)((u8 *)shape + 0x20);
    if (s_useCustomTexMtx != 0)
        GXLoadTexMtxImm(s_customTexMtx, 36, 0);
    else
        GXLoadTexMtxImm(s_identityTexMtx, 36, 0);
    if (!(shape->flags & (GMA_SHAPE_FLAG_CUSTOM_MAT_AMB_COLOR | GMA_SHAPE_FLAG_SIMPLE_MATERIAL)))
    {
        s_materialCache.materialColor.r = 255;
        s_materialCache.materialColor.g = 255;
        s_materialCache.materialColor.b = 255;
    }
    else
        s_materialCache.materialColor = shape->materialColor;
    s_materialCache.materialColor.a = shape->alpha;
    if (!(shape->flags & GMA_SHAPE_FLAG_CUSTOM_MAT_AMB_COLOR))
    {
        s_materialCache.ambientColor.r = 255;
        s_materialCache.ambientColor.g = 255;
        s_materialCache.ambientColor.b = 255;
    }
    else
        s_materialCache.ambientColor = shape->ambientColor;
    s_materialCache.ambientColor.a = 255;
    set_material_ambient_regs(shape);
    s_materialCache.specularColor.r = shape->specularColor.r;
    s_materialCache.specularColor.g = shape->specularColor.g;
    s_materialCache.specularColor.b = shape->specularColor.b;
    s_materialCache.chanConfig = 0;
    s_materialCache.colorIn = 15;  /* GX_CC_ZERO */
    s_materialCache.alphaIn = 7;  /* GX_CA_ZERO */
    s_materialCache.numTevStages = -1;
    s_materialCache.numTexGens = -1;
    s_materialCache.numIndStages = -1;
    s_materialCache.postMultTevStage = 16;
    s_materialCache.postAddTevStage = 16;
    if (avdisp_use_post_mult_color)
        GXSetTevKColor_cached(2, avdisp_post_mult_color);
    if (avdisp_use_post_add_color)
        GXSetTevKColor_cached(3, avdisp_post_add_color);
    s_materialCache.blendSrcFactor = 4;  /* GX_BL_SRCALPHA */
    s_materialCache.blendDstFactor = 5;  /* GX_BL_INVSRCALPHA */
    if (shape->flags & GMA_SHAPE_FLAG_CUSTOM_BLEND_SRC)
        s_materialCache.blendSrcFactor = shape->blendFactors & 0xF;
    if (shape->flags & GMA_SHAPE_FLAG_CUSTOM_BLEND_DST)
        s_materialCache.blendDstFactor = (shape->blendFactors >> 4) & 0xF;
    GXSetBlendMode_cached(1, s_materialCache.blendSrcFactor, s_materialCache.blendDstFactor, 0);
    s_materialCache.tevStageCount = -1;
    s_materialCache.tevLayerFlags[0] = -1;
    s_materialCache.tevLayerFlags[1] = -1;
    s_materialCache.tevLayerFlags[2] = -1;
    s_materialCache.unk38 = -1;
    s_materialCache.tevLayerIdxs[0] = 0xFFFF;
    s_materialCache.tevLayerIdxs[1] = 0xFFFF;
    s_materialCache.tevLayerIdxs[2] = 0xFFFF;
    s_materialCache.texMtx0Valid = 0;
    s_materialCache.ptTexMtx0Valid = 0;
    s_materialCache.unk4C = 0;
    s_materialCache.viewSpecularColorValid = 0;
    s_materialCache.worldSpecularColorValid = 0;
    if (lbl_80199328 != 0)
    {
        mtxa_tf_point(&model->boundSphereCenter, &s_materialCache.modelDir);
        s_materialCache.modelDir.z -= model->boundSphereRadius;
    }
    else
        s_materialCache.modelDir = s_defaultModelDir;
    vec_normalize_len(&s_materialCache.modelDir);
}

/* ---- 0x800677B4 - 0x80068580: TEV material building ---- */

/* argument of the custom material callback (lbl_80199320), e.g. the ball environment map */
struct MaterialCallbackArg
{
    /*0x00*/ u32 firstShape;  /* s_materialCache.unk0 */
    /*0x04*/ struct GMAShape *shape;
    /*0x08*/ struct GMATevLayer *modelTevLayers;
    /*0x0C*/ struct TevStageInfo info;
};  /* size = 0x38 */

static inline void material_check_tev_input(s32 *cached, s32 *haveNew, s32 value)
{
    if (*cached != value)
    {
        *cached = value;
        *haveNew = 1;
    }
}

/* Builds the whole GX material of a shape (SMB1 build_tev_material) */
void build_tev_material(struct GMAShape *shape, struct GMATevLayer *modelTevLayers)
{
    struct TevStageInfo info;
    struct MaterialCallbackArg arg;
    struct TevInputState state;

    info.tevStage = 0;
    info.texCoordId = 0;
    info.texMtxId = 0x1E;  /* GX_TEXMTX0 */
    info.texMapId = 0;
    info.tevIndStage = 0;
    info.postTexMtxId = 0x40;  /* GX_PTTEXMTX0 */
    info.unk18 = 0;
    info.unk1C = 1;
    info.unk20 = 0;

    info.texMapId = 1;
    info.texMtxId = 0x2D;  /* GX_TEXMTX5 */
    info.postTexMtxId = 0x4C;  /* GX_PTTEXMTX4 */
    info.unk18 = 4;

    material_check_specular_color(shape);
    if (!(shape->flags & GMA_SHAPE_FLAG_UNLIT))
        material_set_colors(shape);
    fog_enable_for_shape(((shape->flags >> 2) & 1) ^ 1);

    state.colorIn = 10;  /* GX_CC_RASC */
    state.alphaIn = 5;  /* GX_CA_RASA */
    state.colorMode = 0;
    state.alphaMode = 0;
    state.haveNewColorIn = 0;
    state.haveNewAlphaIn = 0;

    if (shape->flags & GMA_SHAPE_FLAG_UNLIT)
        material_set_unlit_channel(shape, &state);
    else
        material_set_lit_channel(shape);

    material_check_tev_input(&s_materialCache.colorIn, &state.haveNewColorIn, state.colorIn);
    material_check_tev_input(&s_materialCache.alphaIn, &state.haveNewAlphaIn, state.alphaIn);

    if ((shape->flags & GMA_SHAPE_FLAG_SIMPLE_MATERIAL) || lbl_80199338 != 0)
        build_simple_material(shape, &info, &state);
    else
        build_tev_layers(shape, &info, modelTevLayers, &state);

    if (shape->flags & (1 << 9))
        build_refraction_layer(shape, &info, &state);

    if (lbl_80199320 != 0)
    {
        arg.firstShape = s_materialCache.unk0;
        arg.shape = shape;
        arg.modelTevLayers = modelTevLayers;
        arg.info = info;
        ((void (*)(struct MaterialCallbackArg *))lbl_80199320)(&arg);
        info = arg.info;
    }

    if (avdisp_use_post_mult_color)
    {
        if (s_materialCache.postMultTevStage != info.tevStage)
        {
            s_materialCache.postMultTevStage = info.tevStage;
            build_post_mult_stage(info.tevStage);
        }
        info.tevStage++;
    }
    if (avdisp_use_post_add_color)
    {
        /* original bug: compares postAddTevStage but stores postMultTevStage */
        if (s_materialCache.postAddTevStage != info.tevStage)
        {
            s_materialCache.postMultTevStage = info.tevStage;
            build_post_add_stage(info.tevStage);
        }
        info.tevStage++;
    }

    material_set_stage_counts(&info);
    material_set_blend_mode(shape);

    s_materialCache.unk0 = 0;
    if (shape->flags & GMA_SHAPE_FLAG_SIMPLE_MATERIAL)
        s_materialCache.tevStageCount = 0;
    else
        s_materialCache.tevStageCount = shape->tevLayerCount;
}

/* Blend mode of a shape: GX_BL_SRCALPHA / GX_BL_INVSRCALPHA unless overridden globally
 * (lbl_80199340 / lbl_8019933C != -1) or by the shape's blendFactors */
void material_set_blend_mode(struct GMAShape *shape)
{
    s32 srcFactor = 4;  /* GX_BL_SRCALPHA */
    s32 dstFactor = 5;  /* GX_BL_INVSRCALPHA */

    if (lbl_80199340 == -1)
    {
        if (shape->flags & GMA_SHAPE_FLAG_CUSTOM_BLEND_SRC)
            srcFactor = shape->blendFactors & 0xF;
    }
    else
        srcFactor = lbl_80199340;
    if (lbl_8019933C == -1)
    {
        if (shape->flags & GMA_SHAPE_FLAG_CUSTOM_BLEND_DST)
            dstFactor = (shape->blendFactors >> 4) & 0xF;
    }
    else
        dstFactor = lbl_8019933C;

    if (s_materialCache.blendSrcFactor != srcFactor || s_materialCache.blendDstFactor != dstFactor)
    {
        GXSetBlendMode_cached(1, srcFactor, dstFactor, 0);  /* GX_BM_BLEND, GX_LO_CLEAR */
        s_materialCache.blendSrcFactor = srcFactor;
        s_materialCache.blendDstFactor = dstFactor;
    }
}

static inline void material_set_num_tev_stages(s8 n)
{
    if (s_materialCache.numTevStages != n)
    {
        s_materialCache.numTevStages = n;
        GXSetNumTevStages_cached(n);
    }
}

static inline void material_set_num_tex_gens(s8 n)
{
    if (s_materialCache.numTexGens != n)
    {
        s_materialCache.numTexGens = n;
        GXSetNumTexGens_cached(n);
    }
}

static inline void material_set_num_ind_stages(s8 n)
{
    if (s_materialCache.numIndStages != n)
    {
        s_materialCache.numIndStages = n;
        GXSetNumIndStages_cached(n);
    }
}

/* Finishes a material: one colour channel and the stage / texgen / indirect stage counts */
void material_set_stage_counts(struct TevStageInfo *info)
{
    GXSetNumChans_cached(1);
    material_set_num_tev_stages(info->tevStage);
    material_set_num_tex_gens(info->texCoordId);
    material_set_num_ind_stages(info->tevIndStage);
}

/* Diffuse texture layer: combines the layer's texture with the previous colour/alpha
 * (state->colorIn/alphaIn) as selected by state->colorMode / alphaMode */
void build_diffuse_layer(struct TevStageInfo *info, struct TevInputState *state)
{
    g_GXSetTevIndirect_zero_if_different(info->tevStage);
    GXSetTevSwapMode_cached(info->tevStage, 0, 0);
    g_GXSetTevOrder_wrapper(info->tevStage, info->texCoordId, info->texMapId, 4);

    switch (state->colorMode)
    {
    case 1:  /* prev + tex */
        GXSetTevColorIn_cached(info->tevStage, 15, 8, 12, state->colorIn);
        GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        break;
    case 2:  /* prev - tex */
        GXSetTevColorIn_cached(info->tevStage, 15, 8, 12, state->colorIn);
        GXSetTevColorOp_cached(info->tevStage, 1, 0, 0, 1, 0);
        break;
    case 0:  /* prev * tex */
        GXSetTevColorIn_cached(info->tevStage, 15, 8, state->colorIn, 15);
        GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        break;
    case 4:  /* REG2 = tex * ras, then lerp(prev, REG2, tex.a) in a second stage */
        GXSetTevColorIn_cached(info->tevStage, 15, 8, 10, 15);
        GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 3);
        GXSetTevAlphaIn_cached(info->tevStage, 7, 7, 7, state->alphaIn);
        GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        info->tevStage++;
        g_GXSetTevIndirect_zero_if_different(info->tevStage);
        GXSetTevSwapMode_cached(info->tevStage, 0, 0);
        g_GXSetTevOrder_wrapper(info->tevStage, info->texCoordId, info->texMapId, 4);
        GXSetTevColorIn_cached(info->tevStage, 0, 6, 9, 15);
        GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        break;
    case 3:  /* prev (texture colour unused) */
        GXSetTevColorIn_cached(info->tevStage, 15, 15, 15, state->colorIn);
        GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        break;
    }

    switch (state->alphaMode)
    {
    case 1:  /* prev + tex */
        GXSetTevAlphaIn_cached(info->tevStage, 4, 7, 7, state->alphaIn);
        GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        break;
    case 2:  /* prev - tex */
        GXSetTevAlphaIn_cached(info->tevStage, 4, 7, 7, state->alphaIn);
        GXSetTevAlphaOp_cached(info->tevStage, 1, 0, 0, 1, 0);
        break;
    case 0:  /* prev * tex */
        GXSetTevAlphaIn_cached(info->tevStage, 7, 4, state->alphaIn, 7);
        GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        break;
    case 4:  /* tex */
        GXSetTevAlphaIn_cached(info->tevStage, 7, 7, 7, 4);
        GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        break;
    case 5:  /* 1.0 */
        GXSetTevKAlphaSel_cached(info->tevStage, 0);
        GXSetTevAlphaIn_cached(info->tevStage, 7, 7, 7, 6);
        GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        break;
    case 3:  /* prev */
        GXSetTevAlphaIn_cached(info->tevStage, 7, 7, 7, state->alphaIn);
        GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        break;
    }

    info->tevStage++;
    info->texCoordId++;
}

/* GX_TEXMTX0 = rotation part of mtxA (normals to view space), once per model */
static inline void load_texmtx0(void)
{
    if (s_materialCache.texMtx0Valid == 0)
    {
        mtxa_push();
        (*mtxa)[0][3] = 0.0f;
        (*mtxa)[1][3] = 0.0f;
        (*mtxa)[2][3] = 0.0f;
        GXLoadTexMtxImm(*mtxa, 0x1E, 0);  /* GX_TEXMTX0, GX_MTX3x4 */
        mtxa_pop();
        s_materialCache.texMtx0Valid = 1;
    }
}

/* GX_PTTEXMTX0 = sphere map looking along the model direction (SMB1 u_compute_texmtx0) */
static inline void load_pttexmtx0(Vec *eye)
{
    if (s_materialCache.ptTexMtx0Valid == 0)
    {
        mtxa_push();
        g_math_unk12(eye, &s_materialCache.modelDir);
        (*mtxa)[0][3] = 0.5f;
        (*mtxa)[1][0] *= -1.0f;
        (*mtxa)[1][1] *= -1.0f;
        (*mtxa)[1][2] *= -1.0f;
        (*mtxa)[1][3] = 0.5f;
        (*mtxa)[2][0] = 0.0f;
        (*mtxa)[2][1] = 0.0f;
        (*mtxa)[2][2] = 0.0f;
        (*mtxa)[2][3] = 1.0f;
        mtxa_scale_s(0.5f);
        GXLoadTexMtxImm(*mtxa, 0x40, 0);  /* GX_PTTEXMTX0, GX_MTX3x4 */
        mtxa_pop();
        s_materialCache.ptTexMtx0Valid = 1;
    }
}

/* View specular layer: prev + tex * K0 (K0 = grey intensity), sphere-mapped normals */
void build_view_specular_layer(struct TevStageInfo *info, struct TevInputState *state, u8 intensity)
{
    static Vec eye = {0.0f, 0.0f, 0.0f};
    GXColor kcolor;

    g_GXSetTevIndirect_zero_if_different(info->tevStage);
    GXSetTevSwapMode_cached(info->tevStage, 0, 0);
    load_texmtx0();
    load_pttexmtx0(&eye);
    kcolor.r = intensity;
    kcolor.g = intensity;
    kcolor.b = intensity;
    kcolor.a = intensity;
    g_GXSetTevOrder_wrapper(info->tevStage, info->texCoordId, info->texMapId, 4);
    GXSetTevKColor_cached(0, kcolor);
    GXSetTevKColorSel_cached(info->tevStage, 0x0C);  /* GX_TEV_KCSEL_K0 */
    GXSetTexCoordGen2_cached(info->texCoordId, 0, 1, 0x1E, 1, 0x40);  /* MTX3x4, NRM, TEXMTX0, PTTEXMTX0 */
    GXSetTevColorIn_cached(info->tevStage, 15, 8, 14, state->colorIn);
    GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn_cached(info->tevStage, 7, 7, 7, state->alphaIn);
    GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
    info->tevStage++;
    info->texCoordId++;
}

/* View specular layer, lit variant (lbl_80199324 != 0): REG1 = tex * K0, then
 * prev + REG1 * ras in a second stage with alpha = REG1.a */
void build_view_specular_layer_lit(struct TevStageInfo *info, struct TevInputState *state, u8 intensity)
{
    static Vec eye = {0.0f, 0.0f, 0.0f};
    GXColor kcolor;

    g_GXSetTevIndirect_zero_if_different(info->tevStage);
    GXSetTevSwapMode_cached(info->tevStage, 0, 0);
    load_texmtx0();
    load_pttexmtx0(&eye);
    kcolor.r = intensity;
    kcolor.g = intensity;
    kcolor.b = intensity;
    kcolor.a = intensity;
    g_GXSetTevOrder_wrapper(info->tevStage, info->texCoordId, info->texMapId, 4);
    GXSetTevKColor_cached(0, kcolor);
    GXSetTevKColorSel_cached(info->tevStage, 0x0C);  /* GX_TEV_KCSEL_K0 */
    GXSetTexCoordGen2_cached(info->texCoordId, 0, 1, 0x1E, 1, 0x40);
    GXSetTevColorIn_cached(info->tevStage, 15, 8, 14, 15);
    GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 2);  /* -> GX_TEVREG1 */
    GXSetTevAlphaIn_cached(info->tevStage, 7, 7, 7, state->alphaIn);
    GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 2);
    info->tevStage++;
    info->texCoordId++;

    g_GXSetTevIndirect_zero_if_different(info->tevStage);
    GXSetTevSwapMode_cached(info->tevStage, 0, 0);
    g_GXSetTevOrder_wrapper(info->tevStage, 0xFF, 0xFF, 4);
    GXSetTevColorIn_cached(info->tevStage, 15, 4, 10, state->colorIn);  /* prev + C1 * RASC */
    GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn_cached(info->tevStage, 7, 7, 7, 2);  /* A1 */
    GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
    info->tevStage++;
}
/* ---- 0x80068580 - 0x80069AE8: TEV layers, lighting channels, post stages, matrix pool ---- */

void OSReport(const char *fmt, ...);
#ifdef __MWERKS__
void *OSGetArenaHi(void);
void OSSetArenaHi(void *hi);
#else
/* PC port (os_shim.c): the arena bounds are u32 GC RAM addresses */
u32 OSGetArenaHi(void);
void OSSetArenaHi(u32 hi);
#define OSSetArenaHi(hi) OSSetArenaHi((u32)(uptr)(hi))
#endif
void GXSetTevColor(int id, GXColor color);
void opti_GXSetChanCtrl(int chan, u8 enable, int ambSrc, int matSrc, u32 lightMask, int diffFn, int attnFn);
void g_math_unk13(Vec *eye, Vec *up, Vec *target);
void mtxa_scale_s(float s);
void mtxa_mult_right(Mtx m);
void g_clear_prev_GX_settings_something1(void);
void reset_heap_alloc_func_ptrs(void);
void g_set_some_dvd_func_ptrs(void);
void g_free_mem_to_heap_via_func_ptr(void *ptr);

/* How the lighting channel is configured (MaterialCache.chanConfig) */
enum
{
    CHAN_CONFIG_NULL,
    CHAN_CONFIG_UNLIT,
    CHAN_CONFIG_UNLIT_VERTCOLORS,
    CHAN_CONFIG_LIGHTS,
    CHAN_CONFIG_LIGHTS_VERTCOLORS,
};

void avdisp_clear_matrix_pool(void);

/* Loads GX_PTTEXMTX1 / GX_PTTEXMTX2, the post-transform matrices of the world specular layer:
 * a look-at from the eye towards the half vector between the model direction and the infinite
 * light direction, mapped to [0,1] texture coordinates. */
void load_world_specular_texmtx(void)
{
    Vec cameraPos = {0.0f, 0.0f, 0.0f};
    Vec target;
    Vec dir;
    Vec up;
    Mtx mtx;

    mtxa_push();
    target = s_infLightDir;
    dir = s_materialCache.modelDir;
    dir.x *= -0.9f;
    dir.y *= -0.9f;
    dir.z *= -0.9f;
    target.x = (dir.x + target.x) * 0.5f;
    target.y = (dir.y + target.y) * 0.5f;
    target.z = (dir.z + target.z) * 0.5f;
    up.x = target.x - dir.x;
    up.y = target.y - dir.y;
    up.z = target.z - dir.z;
    g_math_unk13(&cameraPos, &up, &target);
    mtxa_to_mtx(mtx);
    (*mtxa)[0][3] = 0.5f;
    (*mtxa)[1][0] *= -1.0f;
    (*mtxa)[1][1] *= -1.0f;
    (*mtxa)[1][2] *= -1.0f;
    (*mtxa)[1][3] = 0.5f;
    (*mtxa)[2][0] = 0.0f;
    (*mtxa)[2][1] = 0.0f;
    (*mtxa)[2][2] = 0.0f;
    (*mtxa)[2][3] = 1.0f;
    mtxa_scale_s(0.5f);
    GXLoadTexMtxImm(*mtxa, 67, 0);  /* GX_PTTEXMTX1 */
    mtxa_from_identity();
    (*mtxa)[0][0] = 0.0f;
    (*mtxa)[0][2] = 0.5f;
    (*mtxa)[0][3] = 0.5f;
    (*mtxa)[1][1] = 0.0f;
    (*mtxa)[2][2] = 0.0f;
    (*mtxa)[2][3] = 1.0f;
    mtxa_mult_right(mtx);
    GXLoadTexMtxImm(*mtxa, 70, 0);  /* GX_PTTEXMTX2 */
    mtxa_pop();
    s_materialCache.unk4C = 1;
}

/* GX_KCOLOR1 = specular colour (white if black) * infinite light colour */
static inline void set_world_specular_kcolor(struct MaterialCache *mc)
{
    GXColor color = mc->specularColor;

    if (color.r == 0 && color.g == 0 && color.b == 0)
    {
        color.r = 255;
        color.g = 255;
        color.b = 255;
    }
    color.r = (float)color.r * s_infLightRed;
    color.g = (float)color.g * s_infLightGreen;
    color.b = (float)color.b * s_infLightBlue;
    GXSetTevKColor_cached(1, color);
}

static inline void load_texmtx0_c(struct MaterialCache *mc)
{
    if (mc->texMtx0Valid == 0)
    {
        mtxa_push();
        (*mtxa)[0][3] = 0.0f;
        (*mtxa)[1][3] = 0.0f;
        (*mtxa)[2][3] = 0.0f;
        GXLoadTexMtxImm(*mtxa, 30, 0);  /* GX_TEXMTX0 */
        mtxa_pop();
        mc->texMtx0Valid = 1;
    }
}

static inline void if_pttexmtx12_invalid(struct MaterialCache *mc)
{
    if (mc->unk4C == 0)
    {
        GXLoadTexObj_cached(&s_unkTexObj, 0);
        load_world_specular_texmtx();
    }
}

#define LAYER_TYPE_MASK (0x100000 | GMA_TEV_LAYER_FLAG_TYPE_WORLD_SPECULAR | GMA_TEV_LAYER_FLAG_TYPE_ALPHA_BLEND \
                         | GMA_TEV_LAYER_FLAG_TYPE3 | GMA_TEV_LAYER_FLAG_TYPE_VIEW_SPECULAR)

/* Builds the TEV stages of all texture layers of a shape */
void build_tev_layers(struct GMAShape *shape, struct TevStageInfo *info, struct GMATevLayer *tevLayers,
                 struct TevInputState *in)
{
    int layerCount = shape->tevLayerCount;
    u16 *layerIdx = shape->tevLayerIdxs;
    u32 *cachedFlags = s_materialCache.tevLayerFlags;
    u16 *cachedIdx = s_materialCache.tevLayerIdxs;
    int texGenSrc = 4;  /* GX_TG_TEX0 */

    while (layerCount > 0)
    {
        struct GMATevLayer *layer = &tevLayers[*layerIdx];
        u32 flags = layer->flags;
        u32 type = flags & LAYER_TYPE_MASK;

        *cachedFlags = type;
        if (*cachedIdx != *layerIdx || (layer->flags & GMA_TEV_LAYER_FLAG_UNK16))
        {
            GXLoadTexObj_cached(layer->texObj, info->texMapId);
            *cachedIdx = *layerIdx;
        }
        in->colorMode = layer->unk10 & 0xF;
        in->alphaMode = (layer->unk10 >> 4) & 0xF;
        if (type == 0)
        {
            if (layer->flags & 0x20000)
                GXSetTexCoordGen2_cached(info->texCoordId, 1, texGenSrc, 36, 0, 125);
            else
                GXSetTexCoordGen2_cached(info->texCoordId, 1, texGenSrc, 60, 0, 125);
            build_diffuse_layer(info, in);
        }
        else if (flags & GMA_TEV_LAYER_FLAG_TYPE_ALPHA_BLEND)
        {
            u32 flags2 = layer->flags;

            g_GXSetTevIndirect_zero_if_different(info->tevStage);
            switch (flags2 & 0xC0000)
            {
            case 0x40000:
                GXSetTevSwapModeTable_cached(2, 0, 1, 2, 1);
                GXSetTevSwapMode_cached(info->tevStage, 0, 2);
                break;
            case 0x80000:
                GXSetTevSwapModeTable_cached(2, 0, 1, 2, 2);
                GXSetTevSwapMode_cached(info->tevStage, 0, 2);
                break;
            case 0xC0000:
                GXSetTevSwapModeTable_cached(2, 0, 1, 2, 3);
                GXSetTevSwapMode_cached(info->tevStage, 0, 2);
                break;
            default:
                GXSetTevSwapMode_cached(info->tevStage, 0, 1);
                break;
            }
            if (flags2 & 0x20000)
                GXSetTexCoordGen2_cached(info->texCoordId, 1, texGenSrc, 36, 0, 125);
            else
                GXSetTexCoordGen2_cached(info->texCoordId, 1, texGenSrc, 60, 0, 125);
            g_GXSetTevOrder_wrapper(info->tevStage, info->texCoordId, info->texMapId, 4);
            GXSetTevColorIn_cached(info->tevStage, 15, 15, 15, in->colorIn);
            GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn_cached(info->tevStage, 7, 4, in->alphaIn, 7);
            GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
            info->tevStage++;
            info->texCoordId++;
        }
        else if (flags & GMA_TEV_LAYER_FLAG_TYPE3)
        {
            GXLoadTexObj_cached(layer->texObj, info->texMapId + 1);
            g_GXSetTevIndirect_zero_if_different(info->tevStage);
            GXSetTevSwapMode_cached(info->tevStage, 0, 1);
            GXSetTexCoordGen2_cached(info->texCoordId, 2, texGenSrc, 60, 0, 125);
            g_GXSetTevOrder_wrapper(info->tevStage, info->texCoordId, info->texMapId, 4);
            GXSetTevColorIn_cached(info->tevStage, 15, 8, 12, in->colorIn);
            GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn_cached(info->tevStage, 7, 7, 7, in->alphaIn);
            GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
            info->tevStage++;
            info->texCoordId++;
        }
        else if (flags & GMA_TEV_LAYER_FLAG_TYPE_VIEW_SPECULAR)
        {
            u8 shininess;

            if (flags & 0x100000)
                shininess = layer->unkC;
            else
                shininess = 0x80;
            if ((s32)lbl_80199324 != 0)
                build_view_specular_layer_lit(info, in, shininess);
            else
                build_view_specular_layer(info, in, shininess);
        }
        else
        {
            int stage;

            if (s_materialCache.worldSpecularColorValid == 0)
            {
                set_world_specular_kcolor(&s_materialCache);
                s_materialCache.worldSpecularColorValid = 1;
            }
            load_texmtx0_c(&s_materialCache);
            if_pttexmtx12_invalid(&s_materialCache);
            stage = info->tevStage;
            g_GXSetTevIndirect_zero_if_different(stage);
            GXSetTevSwapMode_cached(stage, 0, 0);
            GXSetTevKColorSel_cached(stage, 13);
            GXSetTexCoordGen2_cached(info->texCoordId, 0, 1, 30, 1, 70);
            g_GXSetTevOrder_wrapper(stage, info->texCoordId, 0, 4);
            GXSetTevColorIn_cached(stage, 15, 8, 14, 15);
            GXSetTevColorOp_cached(stage, 0, 0, 0, 1, 3);
            GXSetTevAlphaIn_cached(stage, 7, 7, 7, in->alphaIn);
            GXSetTevAlphaOp_cached(stage, 0, 0, 0, 1, 3);
            g_GXSetTevIndirect_zero_if_different(stage + 1);
            GXSetTevSwapMode_cached(stage + 1, 0, 0);
            GXSetTevKColorSel_cached(stage + 1, 13);
            GXSetTexCoordGen2_cached(info->texCoordId + 1, 0, 1, 30, 1, 67);
            g_GXSetTevOrder_wrapper(stage + 1, info->texCoordId + 1, info->texMapId, 4);
            GXSetTevColorIn_cached(stage + 1, 15, 8, 6, in->colorIn);
            GXSetTevColorOp_cached(stage + 1, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn_cached(stage + 1, 7, 7, 7, in->alphaIn);
            GXSetTevAlphaOp_cached(stage + 1, 0, 0, 0, 1, 0);
            info->tevStage += 2;
            info->texCoordId += 2;
        }
        layerCount--;
        in->colorIn = 0;  /* GX_CC_CPREV */
        layerIdx++;
        cachedFlags++;
        cachedIdx++;
        in->alphaIn = 0;  /* GX_CA_APREV */
        texGenSrc++;
        info->texMapId++;
    }
    *cachedFlags = -1;
}

/* Simple material (no texture layers): one stage passing the rasterized/register colour */
void build_simple_material(struct GMAShape *shape, struct TevStageInfo *info, struct TevInputState *in)
{
    if (s_materialCache.tevStageCount != 0 || in->haveNewColorIn != 0 || in->haveNewAlphaIn != 0)
    {
        g_GXSetTevOrder_wrapper(info->tevStage, 0xFF, 0xFF, 4);
        GXSetTevColorIn_cached(info->tevStage, 15, 15, 15, in->colorIn);
        GXSetTevColorOp_cached(info->tevStage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn_cached(info->tevStage, 7, 7, 7, in->alphaIn);
        GXSetTevAlphaOp_cached(info->tevStage, 0, 0, 0, 1, 0);
    }
    else if (in->haveNewColorIn != 0)
    {
        if (in->haveNewColorIn != 0)
            GXSetTevColorIn_cached(info->tevStage, 15, 15, 15, in->colorIn);
        if (in->haveNewAlphaIn != 0)
            GXSetTevAlphaIn_cached(info->tevStage, 7, 7, 7, in->alphaIn);
    }
    s_materialCache.tevLayerFlags[0] = -1;
    info->tevStage++;
}

/* Lit shape: COLOR0 lit by the light mask, ALPHA0 unlit (material from register or vertex) */
void material_set_lit_channel(struct GMAShape *shape)
{
    if (shape->flags & GMA_SHAPE_FLAG_VERT_COLORS)
    {
        if (s_materialCache.chanConfig != CHAN_CONFIG_LIGHTS_VERTCOLORS)
        {
            s_materialCache.chanConfig = CHAN_CONFIG_LIGHTS_VERTCOLORS;
            opti_GXSetChanCtrl(2, 0, 0, 1, 0, 0, 2);
            opti_GXSetChanCtrl(0, 1, 0, 1, s_lightMask, 2, lbl_80199344);
        }
    }
    else
    {
        if (s_materialCache.chanConfig != CHAN_CONFIG_LIGHTS)
        {
            s_materialCache.chanConfig = CHAN_CONFIG_LIGHTS;
            opti_GXSetChanCtrl(2, 0, 0, 0, 0, 0, 2);
            opti_GXSetChanCtrl(0, 1, 0, 0, s_lightMask, 2, lbl_80199344);
        }
    }
}

/* Unlit shape: vertex colours through COLOR0A0, or the material colour in TEVREG0 */
void material_set_unlit_channel(struct GMAShape *shape, struct TevInputState *in)
{
    if (shape->flags & GMA_SHAPE_FLAG_VERT_COLORS)
    {
        if (s_materialCache.chanConfig != CHAN_CONFIG_UNLIT_VERTCOLORS)
        {
            s_materialCache.chanConfig = CHAN_CONFIG_UNLIT_VERTCOLORS;
            opti_GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
        }
    }
    else
    {
        GXColor color;

        s_materialCache.chanConfig = CHAN_CONFIG_UNLIT;
        if (!(shape->flags & (GMA_SHAPE_FLAG_CUSTOM_MAT_AMB_COLOR | GMA_SHAPE_FLAG_SIMPLE_MATERIAL)))
        {
            color.r = 255;
            color.g = 255;
            color.b = 255;
        }
        else
            color = shape->materialColor;
        color.a = (float)shape->alpha * s_ambient.alpha;
        GXSetTevColor(1, color);
        in->colorIn = 2;  /* GX_CC_C0 */
        in->alphaIn = 1;  /* GX_CA_A0 */
    }
}

/* Lit shape: updates the cached material/ambient colour, reloads the XF colour registers if changed */
void material_set_colors(struct GMAShape *shape)
{
    int changed = 0;
    GXColor matColor;
    GXColor ambColor;

    if (!(shape->flags & (GMA_SHAPE_FLAG_CUSTOM_MAT_AMB_COLOR | GMA_SHAPE_FLAG_SIMPLE_MATERIAL)))
    {
        matColor.r = 255;
        matColor.g = 255;
        matColor.b = 255;
    }
    else
        matColor = shape->materialColor;
    matColor.a = shape->alpha;
    if (s_materialCache.materialColor.r != matColor.r || s_materialCache.materialColor.g != matColor.g
     || s_materialCache.materialColor.b != matColor.b || s_materialCache.materialColor.a != matColor.a)
    {
        s_materialCache.materialColor = matColor;
        changed = 1;
    }
    if (!(shape->flags & GMA_SHAPE_FLAG_CUSTOM_MAT_AMB_COLOR))
    {
        ambColor.r = 255;
        ambColor.g = 255;
        ambColor.b = 255;
    }
    else
        ambColor = shape->ambientColor;
    ambColor.a = 255;
    if (s_materialCache.ambientColor.r != ambColor.r || s_materialCache.ambientColor.g != ambColor.g
     || s_materialCache.ambientColor.b != ambColor.b)
    {
        s_materialCache.ambientColor = ambColor;
        changed = 1;
    }
    if (changed)
        set_material_ambient_regs(shape);
}

/* Invalidates the specular K colours when the shape's specular colour differs from the cached one */
void material_check_specular_color(struct GMAShape *shape)
{
    if (s_materialCache.specularColor.r != shape->specularColor.r
     || s_materialCache.specularColor.g != shape->specularColor.g
     || s_materialCache.specularColor.b != shape->specularColor.b)
    {
        s_materialCache.viewSpecularColorValid = 0;
        s_materialCache.worldSpecularColorValid = 0;
        s_materialCache.specularColor.r = shape->specularColor.r;
        s_materialCache.specularColor.g = shape->specularColor.g;
        s_materialCache.specularColor.b = shape->specularColor.b;
    }
}

/* Post multiply stage: PREV * KCOLOR2 */
void build_post_mult_stage(int stage)
{
    GXSetTevKColorSel_cached(stage, 14);
    GXSetTevKAlphaSel_cached(stage, 30);
    g_GXSetTevIndirect_zero_if_different(stage);
    g_GXSetTevOrder_wrapper(stage, 0xFF, 0xFF, 4);
    GXSetTevColorIn_cached(stage, 15, 0, 14, 15);
    GXSetTevColorOp_cached(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn_cached(stage, 7, 0, 6, 7);
    GXSetTevAlphaOp_cached(stage, 0, 0, 0, 1, 0);
}

/* Post add stage: PREV + KCOLOR3 */
void build_post_add_stage(int stage)
{
    GXSetTevKColorSel_cached(stage, 15);
    GXSetTevKAlphaSel_cached(stage, 31);
    g_GXSetTevIndirect_zero_if_different(stage);
    g_GXSetTevOrder_wrapper(stage, 0xFF, 0xFF, 4);
    GXSetTevColorIn_cached(stage, 0, 15, 15, 14);
    GXSetTevColorOp_cached(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn_cached(stage, 0, 7, 7, 6);
    GXSetTevAlphaOp_cached(stage, 0, 0, 0, 1, 0);
}

void fn_800694F4(void)
{
    g_clear_prev_GX_settings_something1();
    s_ambient.alpha = 1.0f;
    avdisp_set_post_mult_color(1.0f, 1.0f, 1.0f, 1.0f);
    avdisp_set_post_add_color(0.0f, 0.0f, 0.0f, 0.0f);
    lbl_80199370 = NULL;
    lbl_80199374 = 0;
    avdisp_init_state();
    avdisp_clear_matrix_pool();
    reset_heap_alloc_func_ptrs();
    g_set_some_dvd_func_ptrs();
}

void avdisp_clear_matrix_pool(void)
{
    lbl_80199384 = NULL;
    data_buffer = NULL;
    lbl_8019937C = 0;
}

/* Allocates the skinning matrix pool (count matrices) and its pointer table (data_buffer) */
void *fn_80069578(u32 count, int fromArena)
{
    if (fromArena)
    {
        u32 hi = (u32)OSGetArenaHi();

        lbl_8019937C = 0;
        hi -= (count * sizeof(Mtx)) & ~0x1F;
        lbl_80199384 = (Mtx *)(uptr)hi;
        hi -= (count * 4) & ~0x1F;
        data_buffer = (void *)(uptr)hi;
        OSSetArenaHi((void *)hi);
    }
    else
    {
        u32 i;

        lbl_80199384 = (Mtx *)alloc_from_set_heap(count * sizeof(Mtx));
        data_buffer = alloc_from_set_heap(count * 4);
        lbl_8019937C = 1;
        for (i = 0; i < count; i++)
            ((Mtx **)data_buffer)[i] = &lbl_80199384[i];
    }
    return data_buffer;
}

void g_free_some_memory(void)
{
    if (lbl_8019937C != 0)
    {
        g_free_mem_to_heap_via_func_ptr(lbl_80199384);
        g_free_mem_to_heap_via_func_ptr(data_buffer);
        lbl_80199384 = NULL;
        data_buffer = NULL;
    }
}

/* The model's own matrices (after the TEV layers). mtxs == NULL: point data_buffer at them,
 * else copy them into mtxs[] */
Mtx *draw_poly(struct GMAModel *model, Mtx **mtxs)
{
    u8 i;
    Mtx *mtx;
    Mtx *modelMtx;

    mtx = (Mtx *)((u8 *)model + model->tevLayerCount * 0x20);
    mtx = (Mtx *)((u8 *)mtx + 0x40);
    modelMtx = mtx;
    if (mtxs == NULL)
    {
        mtxs = data_buffer;
        for (i = 0; i < model->mtxCount; i++)
        {
            *mtxs = mtx;
            mtx++;
            mtxs++;
        }
    }
    else
    {
        for (i = 0; i < model->mtxCount; i++)
        {
            mtx_copy(*mtx, **mtxs);
            mtx++;
            mtxs++;
        }
    }
    return modelMtx;
}

/* Points data_buffer at a caller's matrix array */
int pointer_range_advance(struct GMAModel *model, Mtx *mtxs)
{
    int i;

    for (i = 0; i < model->mtxCount; i++)
    {
        ((Mtx **)data_buffer)[i] = mtxs;
        mtxs++;
    }
    return model->mtxCount;
}

void fn_80069860(float alpha)
{
    s_ambient.alpha = alpha;
}

void *fn_80069870(struct GMAModel *model)
{
    u8 *hdr = (u8 *)model + model->headerSize;

    if (model->flags & (GCMF_SKIN | GCMF_EFFECTIVE))
        return hdr + *(u32 *)(hdr + 8);
    OSReport("Warning: not effective model.\n");
    return NULL;
}

#ifdef __MWERKS__
asm void fn_800698C0(register void *src, register Mtx dst)
{
    nofralloc
    li r0, 0xd07
    oris r0, r0, 0xd07
    mtspr 0x396, r0
    psq_l f0, 0x0(src), 0, 6
    psq_st f0, 0x0(dst), 0, 0
    psq_l f0, 0x4(src), 1, 6
    psq_st f0, 0x8(dst), 1, 0
    psq_l f0, 0xc(src), 0, 6
    psq_st f0, 0x18(dst), 0, 0
    psq_l f0, 0x10(src), 0, 6
    psq_st f0, 0x20(dst), 0, 0
    psq_l f0, 0x14(src), 0, 6
    psq_st f0, 0x28(dst), 0, 0
    li r0, 0xe07
    oris r0, r0, 0xe07
    mtspr 0x396, r0
    psq_l f0, 0x6(src), 1, 6
    psq_st f0, 0xc(dst), 1, 0
    psq_l f0, 0xa(src), 0, 6
    psq_st f0, 0x14(dst), 0, 0
    li r0, 0
    mtspr 0x396, r0
    blr
}
#else
/* PC port: dequantises a 16-bit deformable vertex (native s16 after the load-time byte swap,
 * GQR6 s16: 2^-13 for position/texcoords, 2^-14 for the normal), with the asm's stores:
 * dst word 4 (normal y) is never written and word 6 is overwritten by the s16 at 0xC x 2^-14 */
void fn_800698C0(void *src, Mtx dst)
{
    s16 *s = src;
    float *d = &dst[0][0];
    const float k13 = 1.0f / 8192.0f, k14 = 1.0f / 16384.0f;

    d[0] = s[0] * k13;
    d[1] = s[1] * k13;
    d[2] = s[2] * k13;
    d[6] = s[6] * k13;
    d[7] = s[7] * k13;
    d[8] = s[8] * k13;
    d[9] = s[9] * k13;
    d[10] = s[10] * k13;
    d[11] = s[11] * k13;
    d[3] = s[3] * k14;
    d[5] = s[5] * k14;
    d[6] = s[6] * k14;
}
#endif

void *fn_8006991C(struct GMAModel *model)
{
    if (model->flags & (GCMF_SKIN | GCMF_EFFECTIVE))
        return (u8 *)model + model->headerSize;
    OSReport("Warning: not effective model.\n");
    return NULL;
}

s16 *fn_80069964(struct GMAModel *model)
{
    if (model->flags & GCMF_SKIN)
    {
        u8 *hdr = (u8 *)model + model->headerSize;
        return (s16 *)(hdr + *(u32 *)(hdr + 0x10));
    }
    OSReport("Warning: not skinning model.\n");
    return NULL;
}

/* the shape after a shape and its display lists */
static inline struct GMAShape *next_shape_c(struct GMAShape *shape)
{
    u8 *ptr = shape->dispLists;
    int i;

    for (i = 0; i < 2; i++)
    {
        if (shape->dispListFlags & (1 << i))
            ptr += shape->dispListSizes[i];
    }
    if (shape->dispListFlags & (GMA_SHAPE_HAS_DLIST2 | GMA_SHAPE_HAS_DLIST3))
    {
        u32 *extra = (u32 *)ptr;
        ptr += 32;
        ptr += extra[2];
        ptr += extra[3];
    }
    return (struct GMAShape *)ptr;
}

/* ORs flags into the shapes of a model (only those with unk15 == id unless id == -1) */
void fn_800699B4(struct GMAModel *model, u32 flags, int id)
{
    struct GMAShape *shapePtr = (struct GMAShape *)((u8 *)model + model->headerSize);

    if (model->flags & (GCMF_SKIN | GCMF_EFFECTIVE))
    {
        u32 i;
        struct GMAShape *shapes = (struct GMAShape *)((u8 *)shapePtr + 0x20);

        for (i = 0; i < model->opaqueShapeCount + model->translucentShapeCount; i++)
        {
            if (id == -1 || id == shapes[i].unk15)
                shapes[i].flags |= flags;
        }
    }
    else
    {
        struct GMAShape *shape = shapePtr;
        u32 i;

        for (i = 0; i < model->opaqueShapeCount + model->translucentShapeCount; i++)
        {
            if (id == -1 || shape->unk15 == id)
                shape->flags |= flags;
            shape = next_shape_c(shape);
        }
    }
}

void *fn_80069AC0(void *func)
{
    void *old = lbl_80199370;
    lbl_80199370 = func;
    return old;
}

void fn_80069AD0(int enable)
{
    int mode = 0;

    if (enable)
        mode = 3;
    lbl_80199374 = mode;
}
/* ---- 0x80069AE8 - 0x8006AC38: model/shape drawing, GMA init ---- */

/* gxcache.c (only the field used here) */
struct GXCache
{
    /*0x00*/ u8 filler0[0x18];
    /*0x18*/ int cullMode;
};
extern struct GXCache *current_gx_settings;

void GXInvalidateVtxCache(void);
void GXResetWriteGatherPipe(void);
void __GXSetDirtyState(void);
void mtx_mult(Mtx a, Mtx b, Mtx out);
void gx_begin_display_list_wrapper(void *list, u32 size);
u32 gx_end_display_list_wrapper(void);
int fn_800650C8(void);
u32 g_something_with_locked_cache(int);
void build_tev_material(struct GMAShape *shape, struct GMATevLayer *tevLayers);

/* Argument of the custom material callback (lbl_80199370) */
struct CustomMaterialArg
{
    /*0x00*/ u32 unk0;
    /*0x04*/ struct GMAShape *shape;
    /*0x08*/ struct GMATevLayer *tevLayers;
    /*0x0C*/ u8 fillerC[0x38 - 0xC];
};

/* This part's functions */
void g_avdisp_draw_model_now1(struct GMAModel *model);
void g_avdisp_draw_model_now2(struct GMAModel *model);
void g_avdisp_draw_model_now3(struct GMAModel *model);
void g_write_to_gfx_fifos(void *list, u32 size);
u8 *avdisp_draw_deformable_shape(struct GMAShape *shape, struct GMATevLayer *tevLayers,
                                 struct GMADeformHeader *hdr, u8 *indices, struct GMAModel *model);
void skin_model_vertices(struct GMADeformHeader *hdr);
void avdisp_draw_deformable_model(struct GMAModel *model, struct GMADeformHeader *hdr,
                                  struct GMATevLayer *tevLayers);
void g_avdisp_draw_deformable_model2(struct GMAModel *model, struct GMADeformHeader *hdr,
                                     struct GMATevLayer *tevLayers, int opaque);
void write_strips_f32(u32 vtxAttrs, u8 *vtxBase, u32 *indices, u32 count);
void write_strips_s16(u32 vtxAttrs, u8 *vtxBase, u16 *indices, u32 count);
struct GMAShape *avdisp_draw_static_shape_now(struct GMAModel *model, struct GMAShape *shape,
                                              struct GMATevLayer *tevLayers);
void load_shape_mtx_slots(u8 *mtxIndices);
void g_iteratively_multiply_model_matrices(struct GMAModel *model);
void avdisp_end_model(int stitching);
void write_gen_mode_reg(u32 reg);
void set_cull_mode_hw(int cullMode);

static char *s_invalidModelName = "Invalid Model";

/* Returns the shape that follows this one and all of its display lists */
static inline struct GMAShape *next_shape(struct GMAShape *shape)
{
    u8 *ptr = shape->dispLists;
    int i;

    for (i = 0; i < 2; i++)
    {
        if (shape->dispListFlags & (1 << i))
            ptr += shape->dispListSizes[i];
    }
    if (shape->dispListFlags & (GMA_SHAPE_HAS_DLIST2 | GMA_SHAPE_HAS_DLIST3))
    {
        u32 a = ((u32 *)ptr)[2];
        u32 b = ((u32 *)ptr)[3];
        ptr += 32;
        ptr += a;
        ptr += b;
    }
    return (struct GMAShape *)ptr;
}

void g_avdisp_draw_model_now1(struct GMAModel *model)
{
    struct GMAShape *shape;
    struct GMATevLayer *tevLayers;
    int i;
    int cullMode;

    tevLayers = model->tevLayers;
    shape = (struct GMAShape *)((u8 *)model + model->headerSize);
    cullMode = current_gx_settings->cullMode;

    if (cullMode != 0)
        cullMode ^= 3;
    lbl_80199378 = cullMode;
    if (model->flags & GCMF_STITCHING)
        g_iteratively_multiply_model_matrices(model);
    else if ((model->flags & GCMF_SKIN) && !(model->flags & 0x40))
        skin_model_vertices((struct GMADeformHeader *)shape);
    if (lbl_80199370 == NULL)
        init_material_cache(model, shape);
    if (model->flags & (GCMF_SKIN | GCMF_EFFECTIVE))
        avdisp_draw_deformable_model(model, (struct GMADeformHeader *)shape, tevLayers);
    else
    {
        for (i = 0; i < model->opaqueShapeCount + model->translucentShapeCount; i++)
            shape = avdisp_draw_static_shape_now(model, shape, tevLayers);
    }
    model->flags &= ~0x60;
    avdisp_end_model((model->flags >> 2) & 1);
}

void g_avdisp_draw_model_now2(struct GMAModel *model)
{
    struct GMAShape *shape;
    struct GMATevLayer *tevLayers;
    int i;
    int cullMode;

    tevLayers = model->tevLayers;
    shape = (struct GMAShape *)((u8 *)model + model->headerSize);
    cullMode = current_gx_settings->cullMode;

    if (cullMode != 0)
        cullMode ^= 3;
    lbl_80199378 = cullMode;
    if (model->flags & GCMF_STITCHING)
        g_iteratively_multiply_model_matrices(model);
    else if ((model->flags & GCMF_SKIN) && !(model->flags & 0x40))
        skin_model_vertices((struct GMADeformHeader *)shape);
    if (lbl_80199370 == NULL)
        init_material_cache(model, shape);
    if (model->flags & (GCMF_SKIN | GCMF_EFFECTIVE))
        g_avdisp_draw_deformable_model2(model, (struct GMADeformHeader *)shape, tevLayers, 1);
    else
    {
        for (i = 0; i < model->opaqueShapeCount; i++)
            shape = avdisp_draw_static_shape_now(model, shape, tevLayers);
    }
    model->flags &= ~0x60;
    avdisp_end_model((model->flags >> 2) & 1);
}

void g_avdisp_draw_model_now3(struct GMAModel *model)
{
    struct GMAShape *shape;
    struct GMATevLayer *tevLayers;
    int i;
    int cullMode;

    tevLayers = model->tevLayers;
    shape = (struct GMAShape *)((u8 *)model + model->headerSize);
    cullMode = current_gx_settings->cullMode;

    if (cullMode != 0)
        cullMode ^= 3;
    lbl_80199378 = cullMode;
    if (model->flags & GCMF_STITCHING)
        g_iteratively_multiply_model_matrices(model);
    else if ((model->flags & GCMF_SKIN) && !(model->flags & 0x40))
        skin_model_vertices((struct GMADeformHeader *)shape);
    if (lbl_80199370 == NULL)
        init_material_cache(model, shape);
    if (model->flags & (GCMF_SKIN | GCMF_EFFECTIVE))
        g_avdisp_draw_deformable_model2(model, (struct GMADeformHeader *)shape, tevLayers, 0);
    else
    {
        for (i = 0; i < model->opaqueShapeCount; i++)
            shape = next_shape(shape);
        for (i = 0; i < model->translucentShapeCount; i++)
            shape = avdisp_draw_static_shape_now(model, shape, tevLayers);
    }
    model->flags &= ~0x60;
    avdisp_end_model((model->flags >> 2) & 1);
}

/* GXCallDisplayList without the dirty state flush */
#ifdef __MWERKS__
asm void g_write_to_gfx_fifos(register void *list, register u32 size)
{
    nofralloc
    li r6, 0x40
    lis r7, 0xcc00
    ori r7, r7, 0x8000
    stb r6, 0(r7)
    stw r3, 0(r7)
    stw r4, 0(r7)
    blr
}
#else
void g_write_to_gfx_fifos(void *list, u32 size)
{
    pc_gx_fifo_u8(0x40);
    pc_gx_fifo_u32((u32)(uptr)list);  /* GC RAM / image address: below 4 GiB on x64 */
    pc_gx_fifo_u32(size);
}
#endif

u8 *avdisp_draw_deformable_shape(struct GMAShape *shape, struct GMATevLayer *tevLayers,
                                 struct GMADeformHeader *hdr, u8 *indices, struct GMAModel *model)
{
    int i;
    u8 doDraw;
    int cullMode;
    int c;
    u8 *vtxBase;
    struct CustomMaterialArg arg;

    vtxBase = (u8 *)hdr + hdr->vtxArrayOffset;
    c = lbl_80199374 ^ 2;
    if (shape->flags & GMA_SHAPE_FLAG_DOUBLE_SIDED)
        c = 0;
    cullMode = c;
    g_something_with_GX_vtx_desc(shape->vtxAttrs);
    if (lbl_80199370 != NULL)
    {
        arg.shape = shape;
        arg.tevLayers = tevLayers;
        doDraw = lbl_80199370(&arg);
    }
    else
    {
        build_tev_material(shape, tevLayers);
        doDraw = 1;
    }
    if (doDraw)
    {
        __GXSetDirtyState();
        for (i = 0; i < 2; i++)
        {
            if (shape->dispListFlags & (1 << i))
            {
                set_cull_mode_hw(cullMode);
                if (model->flags & 0x40)
                    g_write_to_gfx_fifos(shape->recordedDispLists[i], shape->recordedDispListSizes[i]);
                else
                {
                    if (model->flags & 0x20)
                    {
                        shape->recordedDispLists[i] = (u8 *)(((uptr)model->dlRecordPtr + 0x1F) & ~0x1F);
                        gx_begin_display_list_wrapper(shape->recordedDispLists[i], 0x80000);
                        GXResetWriteGatherPipe();
                    }
                    if (hdr->modelFlags & GCMF_16BIT)
                    {
                        write_strips_s16(shape->vtxAttrs, vtxBase, (u16 *)indices, shape->dispListSizes[i]);
                        indices += shape->dispListSizes[i] * 2;
                    }
                    else
                    {
                        write_strips_f32(shape->vtxAttrs, vtxBase, (u32 *)indices, shape->dispListSizes[i]);
                        indices += shape->dispListSizes[i] * 4;
                    }
                    if (model->flags & 0x20)
                    {
                        shape->recordedDispListSizes[i] = gx_end_display_list_wrapper();
                        g_write_to_gfx_fifos(shape->recordedDispLists[i], shape->recordedDispListSizes[i]);
                        model->dlRecordPtr = shape->recordedDispLists[i] + shape->recordedDispListSizes[i];
                        model->dlRecordSize += shape->recordedDispListSizes[i];
                    }
                }
            }
            if (cullMode != 0)
                cullMode = lbl_80199374 ^ 1;
        }
    }
    return indices;
}

/*
 * CPU skinning: for every vertex of the vertex array, sums its skin source entries (streamed
 * into the locked cache at 0xE0003800 by DMA, double buffered in 0x400 byte halves):
 * pos += weight * (mtx * srcPos), nrm += mtx3x3 * srcNrm (normals are not weighted).
 */
#ifdef __MWERKS__
asm void skin_model_vertices(register struct GMADeformHeader *hdr)
{
    nofralloc
    lwz r4, 0x4(r3)
    lwz r5, 0x8(r3)
    add r4, r3, r4
    add r5, r3, r5
    lis r10, 0xe000
    ori r10, r10, 0x3800
    rlwinm r11, r4, 0, 4, 26
    ori r11, r11, 0x10
    clrrwi r12, r10, 5
    ori r12, r12, 0x12
    mtspr 922, r11
    mtspr 923, r12
    addi r4, r4, 0x800
    lis r6, data_buffer@h
    ori r6, r6, data_buffer@l
    lwz r6, 0x0(r6)
    lwz r7, 0x0(r3)
    li r8, 0x20
    dcbt r0, r5
@wait:
    mfspr r0, 920
    extrwi. r0, r0, 4, 4
    bne @wait
    li r3, 0x0
@next_vtx:
    addi r5, r5, 0x40
    dcbt r0, r5
    lbz r9, -0xc(r5)
    subf. r8, r9, r8
    mcrf cr5, cr0
    ps_sub f5, f5, f5
    ps_sub f7, f7, f7
    ps_mr f6, f5
    ps_sub f8, f8, f8
@next_weight:
    add r12, r10, r3
    lfs f4, 0x1c(r12)
    psq_l f0, 0x0(r12), 0, 0
    psq_l f1, 0x8(r12), 1, 0
    psq_l f2, 0xc(r12), 0, 0
    psq_l f3, 0x14(r12), 1, 0
    lhz r11, 0x18(r12)
    slwi r11, r11, 2
    lwzx r11, r6, r11
    psq_l f9, 0x0(r11), 0, 0
    psq_l f10, 0x8(r11), 0, 0
    ps_mul f11, f9, f0
    ps_madd f11, f10, f1, f11
    ps_sum0 f11, f11, f11, f11
    ps_mul f13, f9, f2
    ps_mul f10, f10, f3
    ps_sum1 f13, f13, f10, f13
    psq_l f9, 0x10(r11), 0, 0
    psq_l f10, 0x18(r11), 0, 0
    ps_mul f12, f9, f0
    ps_madd f12, f10, f1, f12
    ps_sum1 f11, f12, f11, f12
    ps_mul f9, f9, f2
    ps_mul f10, f10, f3
    ps_sum1 f10, f9, f10, f9
    ps_sum1 f10, f10, f13, f10
    ps_sum0 f13, f13, f10, f13
    psq_l f9, 0x20(r11), 0, 0
    psq_l f10, 0x28(r11), 0, 0
    ps_mul f0, f9, f0
    ps_madd f1, f10, f1, f0
    ps_sum0 f1, f1, f1, f1
    ps_mul f9, f9, f2
    ps_mul f10, f10, f3
    ps_sum1 f3, f9, f10, f9
    ps_sum0 f3, f3, f3, f3
    ps_madds0 f5, f11, f4, f5
    ps_madds0 f6, f1, f4, f6
    ps_add f7, f13, f7
    ps_add f8, f3, f8
    addi r3, r3, 0x20
    andi. r3, r3, 0x7ff
    subic. r9, r9, 0x1
    bgt @next_weight
    psq_st f5, -0x40(r5), 0, 0
    psq_st f6, -0x38(r5), 1, 0
    psq_st f7, -0x34(r5), 0, 0
    psq_st f8, -0x2c(r5), 1, 0
    bgt cr5, @no_dma
    addi r8, r8, 0x20
    rlwinm r11, r4, 0, 4, 26
    ori r11, r11, 0x8
    xori r12, r3, 0x400
    add r12, r10, r12
    clrrwi r12, r12, 9
    ori r12, r12, 0x12
    mtspr 922, r11
    addi r4, r4, 0x400
    mtspr 923, r12
@no_dma:
    subic. r7, r7, 0x1
    bne @next_vtx
    blr
}
#else
/* PC port: the asm's arithmetic in the same order, reading the skin source directly (no locked
 * cache DMA). Per vertex at least one source entry is consumed (do/while, as the asm). */
void skin_model_vertices(struct GMADeformHeader *hdr)
{
    u8 *src = (u8 *)hdr + hdr->skinSrcOffset;
    u8 *vtx = (u8 *)hdr + hdr->vtxArrayOffset;
    u32 n = hdr->vtxCount;

    do
    {
        float px = 0.0f, py = 0.0f, pz = 0.0f, nx = 0.0f, ny = 0.0f, nz = 0.0f;
        int k = vtx[0x34];

        do
        {
            float *e = (float *)src;
            float w = e[7];
            float *m = &(*data_buffer[*(u16 *)(src + 0x18)])[0][0];
            float x, y, z;

            x = (m[2] * e[2] + m[0] * e[0]) + (m[3] * 1.0f + m[1] * e[1]);
            y = (m[6] * e[2] + m[4] * e[0]) + (m[7] * 1.0f + m[5] * e[1]);
            z = (m[10] * e[2] + m[8] * e[0]) + (m[11] * 1.0f + m[9] * e[1]);
            px = x * w + px;
            py = y * w + py;
            pz = z * w + pz;
            nx = m[2] * e[5] + (m[0] * e[3] + m[1] * e[4]) + nx;
            ny = m[6] * e[5] + (m[4] * e[3] + m[5] * e[4]) + ny;
            nz = m[10] * e[5] + (m[8] * e[3] + m[9] * e[4]) + nz;
            src += 0x20;
        } while (--k > 0);
        ((float *)vtx)[0] = px;
        ((float *)vtx)[1] = py;
        ((float *)vtx)[2] = pz;
        ((float *)vtx)[3] = nx;
        ((float *)vtx)[4] = ny;
        ((float *)vtx)[5] = nz;
        vtx += 0x40;
    } while (--n != 0);
}
#endif

void avdisp_draw_deformable_model(struct GMAModel *model, struct GMADeformHeader *hdr,
                                  struct GMATevLayer *tevLayers)
{
    struct GMAShape *shape = (struct GMAShape *)(hdr + 1);
    u8 *indices = (u8 *)hdr + hdr->indexOffset;
    int i;

    GXInvalidateVtxCache();
    for (i = 0; i < model->opaqueShapeCount; shape++, i++)
        indices = avdisp_draw_deformable_shape(shape, tevLayers, hdr, indices, model);
    for (i = 0; i < model->translucentShapeCount; shape++, i++)
        indices = avdisp_draw_deformable_shape(shape, tevLayers, hdr, indices, model);
}

void g_avdisp_draw_deformable_model2(struct GMAModel *model, struct GMADeformHeader *hdr,
                                     struct GMATevLayer *tevLayers, int opaque)
{
    struct GMAShape *shape = (struct GMAShape *)(hdr + 1);
    u8 *indices = (u8 *)hdr + hdr->indexOffset;
    int i;

    GXInvalidateVtxCache();
    if (opaque)
    {
        for (i = 0; i < model->opaqueShapeCount; shape++, i++)
            indices = avdisp_draw_deformable_shape(shape, tevLayers, hdr, indices, model);
    }
    else
    {
        for (i = 0; i < model->opaqueShapeCount; i++)
            shape++;
        for (i = 0; i < model->translucentShapeCount; shape++, i++)
            indices = avdisp_draw_deformable_shape(shape, tevLayers, hdr, indices, model);
    }
}

/*
 * Writes triangle strips (GX_TRIANGLESTRIP, vertex format 0) from the 32-bit index stream:
 * { count, count x byte offset into vtxBase }..., `count` words in total. Vertex (0x40 bytes):
 * pos f32x3 @0x00, nrm f32x3 @0x0C, then if enabled in vtxAttrs: CLR0 @0x30, TEX0 @0x18,
 * TEX1 @0x20, TEX2 @0x28.
 */
#ifdef __MWERKS__
asm void write_strips_f32(register u32 vtxAttrs, register u8 *vtxBase, register u32 *indices, register u32 count)
{
    nofralloc
    lis r9, 0xcc00
    ori r9, r9, 0x8000
@next_strip:
    lwz r7, 0x0(r5)
    addi r8, r7, 0x1
    li r10, 0x98
    stb r10, 0x0(r9)
    sth r7, 0x0(r9)
    lwzu r11, 0x4(r5)
    dcbt r4, r11
    add r0, r4, r11
@next_vtx:
    lwzu r11, 0x4(r5)
    mr r10, r0
    subic. r7, r7, 0x1
    ble @no_prefetch
    dcbt r4, r11
    add r0, r4, r11
@no_prefetch:
    mcrf cr1, cr0
    psq_l f0, 0x0(r10), 0, 0
    psq_l f1, 0x8(r10), 1, 0
    psq_l f2, 0xc(r10), 0, 0
    psq_l f3, 0x14(r10), 1, 0
    extrwi. r12, r3, 1, 20
    mcrf cr5, cr0
    extrwi. r12, r3, 1, 18
    mcrf cr6, cr0
    extrwi. r12, r3, 1, 17
    mcrf cr7, cr0
    extrwi. r12, r3, 1, 16
    psq_st f0, 0x0(r9), 0, 0
    psq_st f1, 0x0(r9), 1, 0
    psq_st f2, 0x0(r9), 0, 0
    psq_st f3, 0x0(r9), 1, 0
    beq+ cr5, @no_clr0
    psq_l f0, 0x30(r10), 1, 0
    psq_st f0, 0x0(r9), 1, 0
@no_clr0:
    beq cr6, @no_tex0
    psq_l f0, 0x18(r10), 0, 0
    psq_st f0, 0x0(r9), 0, 0
@no_tex0:
    beq+ cr7, @no_tex1
    psq_l f1, 0x20(r10), 0, 0
    psq_st f1, 0x0(r9), 0, 0
@no_tex1:
    beq+ @no_tex2
    psq_l f2, 0x28(r10), 0, 0
    psq_st f2, 0x0(r9), 0, 0
@no_tex2:
    bgt cr1, @next_vtx
    subf. r6, r8, r6
    bgt @next_strip
    blr
}
#else
/* PC port: the same FIFO stream through gx_core's typed sinks (the f32 vertex words are native
 * after the load-time swap; the RGBA8 colour bytes are sent as bytes) */
void write_strips_f32(u32 vtxAttrs, u8 *vtxBase, u32 *indices, u32 count)
{
    s32 left = count;

    do
    {
        u32 n = *indices++;
        s32 v = n;

        pc_gx_fifo_u8(0x98);
        pc_gx_fifo_u16(n);
        do
        {
            float *p = (float *)(vtxBase + *indices++);
            int i;

            for (i = 0; i < 6; i++)
                pc_gx_fifo_f32(p[i]);
            if (vtxAttrs & (1 << 11))
            {
                u8 *c = (u8 *)p + 0x30;

                pc_gx_fifo_u8(c[0]);
                pc_gx_fifo_u8(c[1]);
                pc_gx_fifo_u8(c[2]);
                pc_gx_fifo_u8(c[3]);
            }
            if (vtxAttrs & (1 << 13))
            {
                pc_gx_fifo_f32(p[6]);
                pc_gx_fifo_f32(p[7]);
            }
            if (vtxAttrs & (1 << 14))
            {
                pc_gx_fifo_f32(p[8]);
                pc_gx_fifo_f32(p[9]);
            }
            if (vtxAttrs & (1 << 15))
            {
                pc_gx_fifo_f32(p[10]);
                pc_gx_fifo_f32(p[11]);
            }
        } while (--v > 0);
        left -= n + 1;
    } while (left > 0);
}
#endif

/*
 * The GCMF_16BIT variant (GX_TRIANGLESTRIP, vertex format 1): u16 index stream, 3 words of
 * position/normal data @0x00-0x0B, then if enabled: CLR1 (sic, bit 12) word @0x18, TEX0 @0x0C,
 * TEX1 @0x10, TEX2 @0x14.
 */
#ifdef __MWERKS__
asm void write_strips_s16(register u32 vtxAttrs, register u8 *vtxBase, register u16 *indices, register u32 count)
{
    nofralloc
    lis r9, 0xcc00
    ori r9, r9, 0x8000
    subi r5, r5, 0x2
@next_strip:
    lhzu r7, 0x2(r5)
    addi r8, r7, 0x1
    li r10, 0x99
    stb r10, 0x0(r9)
    sth r7, 0x0(r9)
@next_vtx:
    lhzu r11, 0x2(r5)
    add r10, r4, r11
    lwz r12, 0x0(r10)
    stw r12, 0x0(r9)
    lwz r12, 0x4(r10)
    stw r12, 0x0(r9)
    lwz r12, 0x8(r10)
    stw r12, 0x0(r9)
    extrwi. r12, r3, 1, 19
    beq+ @no_clr
    psq_l f0, 0x18(r10), 1, 0
    psq_st f0, 0x0(r9), 1, 0
@no_clr:
    extrwi. r12, r3, 1, 18
    beq @no_tex0
    lwz r11, 0xc(r10)
    stw r11, 0x0(r9)
@no_tex0:
    extrwi. r12, r3, 1, 17
    beq @no_tex1
    lwz r11, 0x10(r10)
    stw r11, 0x0(r9)
@no_tex1:
    extrwi. r12, r3, 1, 16
    beq @no_tex2
    lwz r11, 0x14(r10)
    stw r11, 0x0(r9)
@no_tex2:
    subic. r7, r7, 0x1
    bgt @next_vtx
    subf. r6, r8, r6
    bgt @next_strip
    blr
}
#else
/* PC port: the same FIFO stream through gx_core's typed sinks (u16 indices and s16 vertex
 * components are native after the load-time swap; the colour at 0x18 is bytes) */
void write_strips_s16(u32 vtxAttrs, u8 *vtxBase, u16 *indices, u32 count)
{
    s32 left = count;

    do
    {
        u32 n = *indices++;
        s32 v = n;

        pc_gx_fifo_u8(0x99);
        pc_gx_fifo_u16(n);
        do
        {
            u8 *p = vtxBase + *indices++;
            s16 *h = (s16 *)p;
            int i;

            for (i = 0; i < 6; i++)
                pc_gx_fifo_s16(h[i]);
            if (vtxAttrs & (1 << 12))
            {
                pc_gx_fifo_u8(p[0x18]);
                pc_gx_fifo_u8(p[0x19]);
                pc_gx_fifo_u8(p[0x1A]);
                pc_gx_fifo_u8(p[0x1B]);
            }
            if (vtxAttrs & (1 << 13))
            {
                pc_gx_fifo_s16(h[6]);
                pc_gx_fifo_s16(h[7]);
            }
            if (vtxAttrs & (1 << 14))
            {
                pc_gx_fifo_s16(h[8]);
                pc_gx_fifo_s16(h[9]);
            }
            if (vtxAttrs & (1 << 15))
            {
                pc_gx_fifo_s16(h[10]);
                pc_gx_fifo_s16(h[11]);
            }
        } while (--v > 0);
        left -= n + 1;
    } while (left > 0);
}
#endif

struct GMAShape *avdisp_draw_static_shape_now(struct GMAModel *model, struct GMAShape *shape,
                                              struct GMATevLayer *tevLayers)
{
    int i;
    u8 *dlist;
    int cullMode;
    int c;
    u8 doDraw;
    struct CustomMaterialArg arg;

    c = lbl_80199374 ^ 2;
    if (shape->flags & GMA_SHAPE_FLAG_DOUBLE_SIDED)
        c = 0;
    cullMode = c;
    if (model->flags & GCMF_STITCHING)
        load_shape_mtx_slots(shape->mtxIndices);
    g_something_with_GX_vtx_desc(shape->vtxAttrs);
    dlist = shape->dispLists;
    if (lbl_80199370 != NULL)
    {
        arg.shape = shape;
        arg.tevLayers = tevLayers;
        doDraw = lbl_80199370(&arg);
    }
    else
    {
        build_tev_material(shape, tevLayers);
        doDraw = 1;
    }
    if (doDraw)
    {
        __GXSetDirtyState();
        for (i = 0; i < 2; i++)
        {
            if (shape->dispListFlags & (1 << i))
            {
                set_cull_mode_hw(cullMode);
                g_write_to_gfx_fifos(dlist, shape->dispListSizes[i]);
                dlist += shape->dispListSizes[i];
            }
            if (cullMode != 0)
                cullMode = lbl_80199374 ^ 1;
        }
        if (shape->dispListFlags & (GMA_SHAPE_HAS_DLIST2 | GMA_SHAPE_HAS_DLIST3))
        {
            struct GMAExtraDispLists *extra = (struct GMAExtraDispLists *)dlist;

            load_shape_mtx_slots(extra->mtxIndices);
            dlist = extra->dispLists;
            for (i = 0; i < 2; i++)
            {
                if (i == 0)
                    set_cull_mode_hw(lbl_80199374 ^ 2);
                else
                    set_cull_mode_hw(lbl_80199374 ^ 1);
                g_write_to_gfx_fifos(dlist, extra->dispListSizes[i]);
                dlist += extra->dispListSizes[i];
            }
        }
    }
    else
        return next_shape(shape);
    return (struct GMAShape *)dlist;
}

/* Loads the transform matrices used through GX_VA_PNMTXIDX (slots 1-8, 0xFF = keep) */
void load_shape_mtx_slots(u8 *mtxIndices)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if ((s32)mtxIndices[i] != 0xFF)
            load_gx_pos_nrm_mtx(lbl_80199384[mtxIndices[i]], i + 1);
    }
}

static inline void set_transform_matrices(u8 *mtxIndices)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if ((s32)mtxIndices[i] != 0xFF)
            load_gx_pos_nrm_mtx(lbl_80199384[mtxIndices[i]], i + 1);
    }
}

void g_iteratively_multiply_model_matrices(struct GMAModel *model)
{
    u32 i;

    for (i = 0; i < model->mtxCount; i++)
        mtx_mult(*mtxa, *data_buffer[i], lbl_80199384[i]);
    set_transform_matrices(model->mtxIndexes);
}

void avdisp_end_model(int stitching)
{
    int cullMode;

    if (stitching)
        GXSetCurrentMtx(0);
    s_ambient.alpha = 1.0f;
    cullMode = lbl_80199378;
    if (cullMode != 0)
        cullMode ^= 3;
    current_gx_settings->cullMode = cullMode;
}

/* Writes a BP register */
#ifdef __MWERKS__
asm void write_gen_mode_reg(register u32 reg)
{
    nofralloc
    lis r5, 0xcc00
    li r4, 0x61
    ori r5, r5, 0x8000
    stb r4, 0(r5)
    stw r3, 0(r5)
    blr
}
#else
void write_gen_mode_reg(u32 reg)
{
    pc_gx_fifo_u8(0x61);
    pc_gx_fifo_u32(reg);
}
#endif

/* Sets the cull mode (hardware encoding: 1 = back, 2 = front) directly in genMode */
void set_cull_mode_hw(int cullMode)
{
    if ((s32)lbl_80199378 != cullMode)
    {
        u32 reg;

        lbl_80199378 = cullMode;
        reg = (gx->genMode & ~0xC000) | (cullMode << 14);
        gx->genMode = reg;
        write_gen_mode_reg(reg);
    }
}

void g_init_gma(struct GMA *gma, void *data, struct TPL *tpl)
{
    u32 *hdr = data;
    u32 i;

    gma->numModels = hdr[0];
    gma->modelsBase = (u8 *)data + hdr[1];
    gma->modelEntries = (struct GMAModelEntry *)(hdr + 2);
    gma->namesBase = (char *)(gma->modelEntries + hdr[0]);
    gma->flags = 0;
    for (i = 0; i < gma->numModels; i++)
    {
        struct GMAModelEntry *entry = &gma->modelEntries[i];

        if ((u32)entry->model == 0xFFFFFFFF)
        {
            entry->model = NULL;
            entry->name = s_invalidModelName;
        }
        else
        {
            struct GMAModel *model = (struct GMAModel *)(gma->modelsBase + (u32)entry->model);

            entry->model = model;
            entry->name = gma->namesBase + (u32)entry->name;
            g_init_gma_model_materials(model, tpl, NULL);
        }
    }
}

static inline struct GMAShape *init_shape_render_flags(struct GMAShape *shape)
{
    if (shape->vtxAttrs & (1 << 11))
        shape->flags |= GMA_SHAPE_FLAG_VERT_COLORS;
    if (shape->tevLayerCount == 0)
        shape->flags |= GMA_SHAPE_FLAG_SIMPLE_MATERIAL;
    return next_shape(shape);
}

GXTexObj *g_init_gma_model_materials(struct GMAModel *model, struct TPL *tpl, GXTexObj *texObjs)
{
    struct GMATevLayer *tevLayers;
    struct GMAShape *shape;
    int i;

    if (tpl == NULL)
        model->tevLayerCount = 0;
    tevLayers = model->tevLayers;
    if (model->tevLayerCount != 0)
    {
        if (texObjs != NULL)
        {
            model->texObjs = texObjs;
            texObjs += model->tevLayerCount;
        }
        else
            model->texObjs = alloc_from_set_heap(model->tevLayerCount * sizeof(GXTexObj));
        if (model->texObjs == NULL)
            OSPanic("avdisp.c", 1982, "not enough texobj memory.");
    }
    else
        model->texObjs = NULL;

    for (i = 0; i < model->tevLayerCount; i++)
    {
        tevLayers[i].texObj = &model->texObjs[i];
#ifndef __MWERKS__
        /* PC port: a layer naming a texture the TPL doesn't have (0xFFFF in some community
         * stages' hidden [NODISP] models). The GC reads a header past the table and inits a
         * never-drawn texture from it; hashing texels at that wild address crashes the port,
         * so the layer gets an empty texture instead. */
        if (tevLayers[i].texIndex >= tpl->numTextures)
        {
            GXInitTexObj(tevLayers[i].texObj, NULL, 8, 8, 6, 0, 0, 0);
            tevLayers[i].imagePtr = NULL;
            continue;
        }
#endif
        g_init_gma_texture(&tevLayers[i], &tpl->texHeaders[tevLayers[i].texIndex], tpl);
    }

    shape = (struct GMAShape *)((u8 *)model + model->headerSize);
    if (model->flags & (GCMF_SKIN | GCMF_EFFECTIVE))
    {
        ((struct GMADeformHeader *)shape)->modelFlags = model->flags;
        shape = (struct GMAShape *)((u8 *)shape + 0x20);
    }
    for (i = 0; i < model->opaqueShapeCount + model->translucentShapeCount; i++)
    {
        if (tpl == NULL)
            shape->tevLayerCount = 0;
        if (model->flags & (GCMF_SKIN | GCMF_EFFECTIVE))
        {
            struct GMAShape *s = shape;
            shape++;
            init_shape_render_flags(s);
        }
        else
            shape = init_shape_render_flags(shape);
    }
    return texObjs;
}

void fn_8006ABF0(void)
{
    u8 r = fn_800650C8();

    lbl_8019938C = r;
    lbl_80199388 = g_something_with_locked_cache(r);
    if (lbl_8019938C)
        lbl_80199390 = 1;
}
