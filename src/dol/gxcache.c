/**
 * gxcache.c (main.dol)
 *
 * Shadow copy of frequently changed GX state. Every *_cached setter compares its arguments with
 * the copy in current_gx_settings and only calls the real GX function (and updates the copy)
 * when something changed. Ported from the SMB1 decomp's gxcache.c and extended for SMB2's
 * larger cache (indirect texturing, copy state, tex coord gens, channels, whole tex objects).
 *
 * The cache is cleared to 0xFF, so u8 flags start out as "unknown" (0xFF) and a few setters
 * check that explicitly; GXSetTevKColor_cached keeps a per-colour "dirty" word instead.
 */

#include "types.h"

typedef struct
{
    u8 r, g, b, a;
} GXColor;

typedef struct
{
    u32 dummy[8];
} GXTexObj;

typedef float Mtx44[4][4];

typedef struct
{
    int type;
    int src_factor;
    int dst_factor;
    int op;
} GXBlendModeCache;

typedef struct
{
    int r;
    int g;
    int b;
    int a;
} GXTevSwapModeTableCache;

typedef struct
{
    int ras_sel;
    int tex_sel;
} GXTevSwapModeSelCache;

typedef struct
{
    int a;
    int b;
    int c;
    int d;
} GXTevInputCache;

typedef struct
{
    int op;
    int bias;
    int scale;
    u8 clamp;
    int reg;
} GXTevOpCache;

typedef struct
{
    u16 width;
    u16 height;
} GXTexSize;

typedef struct
{
    int coord;
    int map;
    int color;
    GXTexSize texSize;
} GXTevOrderCache;

typedef struct
{
    GXTexObj obj;
    GXTexSize size;
} GXTexObjCache;

typedef struct
{
    int coord;
    int map;
    GXTexSize texSize;
} GXIndTexOrderCache;

typedef struct
{
    float mtx[2][3];
    s8 scale_exp;
} GXIndTexMtxCache;

typedef struct
{
    int ind_stage;
    int format;
    int bias_sel;
    int matrix_sel;
    int wrap_s;
    int wrap_t;
    u8 add_prev;
    u8 utc_lod;
    int alpha_sel;
} GXTevIndirectCache;

typedef struct
{
    int func;
    int src_param;
    u32 mtx;
    u8 normalize;
    u32 pt_texmtx;
    u8 filler14[0x20 - 0x14];
} GXTexCoordGenCache;

typedef struct
{
    u8 enable;
    int amb_src;
    int mat_src;
    u32 light_mask;
    int diff_fn;
    int attn_fn;
} GXChanCtrlCache;

struct GXCache
{
    /*0x000*/ u8 compareEnable;
    /*0x004*/ int compareFunc;
    /*0x008*/ u8 updateEnable;
    /*0x009*/ u8 lineWidth;
    /*0x00C*/ int texOffsets;
    /*0x010*/ u8 filler10[0x18 - 0x10];
    /*0x018*/ int cullMode;
    /*0x01C*/ GXBlendModeCache blendMode;
    /*0x02C*/ GXTevSwapModeTableCache swapModeTable[4];
    /*0x06C*/ GXTevSwapModeSelCache swapModeSel[16];
    /*0x0EC*/ u8 colorUpdate;
    /*0x0ED*/ u8 alphaUpdate;
    /*0x0EE*/ u8 zCompLoc;
    /*0x0F0*/ GXTevInputCache colorInputs[16];
    /*0x1F0*/ GXTevInputCache alphaInputs[16];
    /*0x2F0*/ GXTevOpCache colorOps[16];
    /*0x430*/ GXTevOpCache alphaOps[16];
    /*0x570*/ GXTevOrderCache tevOrders[16];
    /*0x670*/ int kColorSels[16];
    /*0x6B0*/ int kAlphaSels[16];
    /*0x6F0*/ u8 numTevStages;
    /*0x6F4*/ int kColorDirty[4];
    /*0x704*/ GXColor kColors[4];
    /*0x714*/ u8 filler714[0x720 - 0x714];
    /*0x720*/ GXTexObjCache texObjs[8];
    /*0x840*/ u8 numIndStages;
    /*0x844*/ GXIndTexOrderCache indTexOrders[4];
    /*0x874*/ u8 filler874[0x894 - 0x874];
    /*0x894*/ GXIndTexMtxCache indTexMtxs[3];
    /*0x8E8*/ GXTevIndirectCache tevIndirects[16];
    /*0xAE8*/ u32 scissor[4];
    /*0xAF8*/ u8 fillerAF8[0xAFC - 0xAF8];
    /*0xAFC*/ u16 dispCopySrc[4];
    /*0xB04*/ u16 dispCopyDst[2];
    /*0xB08*/ u16 texCopySrc[4];
    /*0xB10*/ u16 texCopyDstWidth;
    /*0xB12*/ u16 texCopyDstHeight;
    /*0xB14*/ int texCopyDstFmt;
    /*0xB18*/ u8 texCopyDstMipmap;
    /*0xB19*/ u8 fillerB19[0xB20 - 0xB19];
    /*0xB20*/ GXColor copyClearColor;
    /*0xB24*/ u32 copyClearZ;
    /*0xB28*/ GXTexCoordGenCache texCoordGens[8];
    /*0xC28*/ u8 numTexGens;
    /*0xC29*/ u8 fillerC29[0xC2E - 0xC29];
    /*0xC2E*/ u8 numChans;
    /*0xC30*/ GXChanCtrlCache chanCtrls[4];
    /*0xC90*/ u8 fillerC90[0xCA0 - 0xC90];
};

#ifdef __MWERKS__
struct GXCache *current_gx_settings;  /* points into the locked cache (set by the DOL init) */
#define PC_SKIPPED(call)
#else
/* PC port: host memory instead of the locked cache.  The hooks below keep the
 * cache semantics of the original and only add PC work:
 *  - PC_SKIPPED(): when a setter is skipped because the cached value is
 *    unchanged, the port's GX emulation is still told that the game
 *    configured TEV (pc_gx_tev_touch: which shader path it draws with),
 *    and a skipped texture load re-binds what the texmap holds
 *    (pc_gx_texmap_refresh: EFB copies and re-inited textures) - no GX state
 *    is changed by either;
 *  - pc_gxcache_forget_tev(): gx_core resets parts of its TEV state behind
 *    the cache for the hand-written avdisp (gxfx_leave); those entries are
 *    marked unknown so the next cached setter is issued. */
static struct GXCache s_pcGxCache;
struct GXCache *current_gx_settings = &s_pcGxCache;
typedef char pc_gxcache_size_check[sizeof(struct GXCache) == 0xCA0 ? 1 : -1];
typedef char pc_gxtexobj_size_check[sizeof(GXTexObj) == 0x20 ? 1 : -1];
#define PC_SKIPPED(call) else { call; }
void pc_gx_tev_touch(void);
void pc_gx_texmap_refresh(int id);

#endif

void *memset(void *dst, int c, u32 n);
int memcmp(const void *a, const void *b, u32 n);
void memcpy2(void *dst, const void *src, u32 n);

void GXSetZMode(u8 compareEnable, int func, u8 updateEnable);
void GXSetLineWidth(u8 width, int texOffsets);
void GXSetCullMode(int mode);
void GXSetBlendMode(int type, int src_factor, int dst_factor, int op);
void GXSetTevSwapModeTable(int id, int red, int green, int blue, int alpha);
void GXSetTevSwapMode(int stage, int ras_sel, int tex_sel);
void GXSetColorUpdate(u8 update_enable);
void GXSetZCompLoc(u8 before_tex);
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, u8 clamp, int out_reg);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, u8 clamp, int out_reg);
void GXSetTevOrder(int stage, int coord, int map, int color);
void GXSetTevKColorSel(int stage, int sel);
void GXSetTevKAlphaSel(int stage, int sel);
void GXSetNumTevStages(u8 nStages);
void GXSetTevKColor(int id, GXColor color);
u16 GXGetTexObjWidth(GXTexObj *obj);
u16 GXGetTexObjHeight(GXTexObj *obj);
void GXLoadTexObj(GXTexObj *obj, int id);
void g_smth_with_projection_mtx(float *p);
void GXSetNumIndStages(u8 nIndStages);
void GXSetIndTexOrder(int ind_stage, int tex_coord, int tex_map);
void GXSetIndTexMtx(int mtx_id, float offset[2][3], s8 scale_exp);
void GXSetTevIndirect(int tev_stage, int ind_stage, int format, int bias_sel, int matrix_sel,
                      int wrap_s, int wrap_t, u8 add_prev, u8 utc_lod, int alpha_sel);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetDispCopyDst(u16 wd, u16 ht);
void GXSetTexCopyDst(u16 wd, u16 ht, int fmt, u8 mipmap);
void GXSetCopyClear(GXColor clear_clr, u32 clear_z);
void GXSetTexCoordGen2(int dst_coord, int func, int src_param, u32 mtx, u8 normalize, u32 pt_texmtx);
void GXSetNumTexGens(u8 nTexGens);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(int chan, u8 enable, int amb_src, int mat_src, u32 light_mask, int diff_fn,
                   int attn_fn);

void g_GXSetTevSwapModeTable_wrapper(int id, int red, int green, int blue, int alpha);

int g_clear_prev_GX_settings_something1(void)
{
    memset(current_gx_settings, 0xFF, sizeof(struct GXCache));
    g_GXSetTevSwapModeTable_wrapper(0, 0, 1, 2, 3);
    g_GXSetTevSwapModeTable_wrapper(1, 0, 1, 2, 0);
    g_GXSetTevSwapModeTable_wrapper(2, 0, 1, 2, 1);
    g_GXSetTevSwapModeTable_wrapper(3, 0, 1, 2, 2);
    return 1;
}

void g_clear_prev_GX_settings_something2(void)
{
    memset(current_gx_settings, 0xFF, sizeof(struct GXCache));
    g_GXSetTevSwapModeTable_wrapper(0, 0, 1, 2, 3);
    g_GXSetTevSwapModeTable_wrapper(1, 0, 1, 2, 0);
}

void GXSetCullMode_cached(int mode)
{
    if (mode != current_gx_settings->cullMode)
    {
        GXSetCullMode(mode);
        current_gx_settings->cullMode = mode;
    }
}

void GXSetBlendMode_cached(int type, int src_factor, int dst_factor, int op)
{
    if (type == 2)
    {
        if (current_gx_settings->blendMode.type != 2 || current_gx_settings->blendMode.op != op)
        {
            GXSetBlendMode(2, src_factor, dst_factor, op);
            current_gx_settings->blendMode.type = 2;
            current_gx_settings->blendMode.src_factor = src_factor;
            current_gx_settings->blendMode.dst_factor = dst_factor;
            current_gx_settings->blendMode.op = op;
        }
    }
    else
    {
        if (current_gx_settings->blendMode.type != type
         || current_gx_settings->blendMode.src_factor != src_factor
         || current_gx_settings->blendMode.dst_factor != dst_factor)
        {
            GXSetBlendMode(type, src_factor, dst_factor, op);
            current_gx_settings->blendMode.type = type;
            current_gx_settings->blendMode.src_factor = src_factor;
            current_gx_settings->blendMode.dst_factor = dst_factor;
            current_gx_settings->blendMode.op = op;
        }
    }
}

void GXSetTevSwapModeTable_cached(int id, int red, int green, int blue, int alpha)
{
    GXTevSwapModeTableCache *t = &current_gx_settings->swapModeTable[id];

    if (t->r != red || t->g != green || t->b != blue || t->a != alpha)
    {
        GXSetTevSwapModeTable(id, red, green, blue, alpha);
        t->r = red;
        t->g = green;
        t->b = blue;
        t->a = alpha;
    }
}

void g_GXSetTevSwapModeTable_wrapper(int id, int red, int green, int blue, int alpha)
{
    GXTevSwapModeTableCache *t = &current_gx_settings->swapModeTable[id];

    GXSetTevSwapModeTable(id, red, green, blue, alpha);
    t->r = red;
    t->g = green;
    t->b = blue;
    t->a = alpha;
}

void GXSetTevSwapMode_cached(int stage, int ras_sel, int tex_sel)
{
    GXTevSwapModeSelCache *s = &current_gx_settings->swapModeSel[stage];

    if (s->ras_sel != ras_sel || s->tex_sel != tex_sel)
    {
        GXSetTevSwapMode(stage, ras_sel, tex_sel);
        s->ras_sel = ras_sel;
        s->tex_sel = tex_sel;
    }
}

void GXSetColorUpdate_cached(u8 update_enable)
{
    if (current_gx_settings->colorUpdate == 0xFF || current_gx_settings->colorUpdate != update_enable)
    {
        GXSetColorUpdate(update_enable);
        current_gx_settings->colorUpdate = update_enable;
    }
}

void GXSetZCompLoc_cached(u8 before_tex)
{
    if (current_gx_settings->zCompLoc == 0xFF || current_gx_settings->zCompLoc != before_tex)
    {
        GXSetZCompLoc(before_tex);
        current_gx_settings->zCompLoc = before_tex;
    }
}

void GXSetTevColorIn_cached(int stage, int a, int b, int c, int d)
{
    GXTevInputCache *in = &current_gx_settings->colorInputs[stage];

    if (in->a != a || in->b != b || in->c != c || in->d != d)
    {
        GXSetTevColorIn(stage, a, b, c, d);
        in->a = a;
        in->b = b;
        in->c = c;
        in->d = d;
    }
    PC_SKIPPED(pc_gx_tev_touch())
}

void GXSetTevAlphaIn_cached(int stage, int a, int b, int c, int d)
{
    GXTevInputCache *in = &current_gx_settings->alphaInputs[stage];

    if (in->a != a || in->b != b || in->c != c || in->d != d)
    {
        GXSetTevAlphaIn(stage, a, b, c, d);
        in->a = a;
        in->b = b;
        in->c = c;
        in->d = d;
    }
    PC_SKIPPED(pc_gx_tev_touch())
}

void GXSetTevColorOp_cached(int stage, int op, int bias, int scale, u8 clamp, int out_reg)
{
    GXTevOpCache *o = &current_gx_settings->colorOps[stage];

    if (o->reg != out_reg || o->scale != scale || o->clamp != clamp || o->op != op || o->bias != bias)
    {
        GXSetTevColorOp(stage, op, bias, scale, clamp, out_reg);
        o->op = op;
        o->bias = bias;
        o->scale = scale;
        o->clamp = clamp;
        o->reg = out_reg;
    }
    PC_SKIPPED(pc_gx_tev_touch())
}

void GXSetTevAlphaOp_cached(int stage, int op, int bias, int scale, u8 clamp, int out_reg)
{
    GXTevOpCache *o = &current_gx_settings->alphaOps[stage];

    if (o->reg != out_reg || o->scale != scale || o->clamp != clamp || o->op != op || o->bias != bias)
    {
        GXSetTevAlphaOp(stage, op, bias, scale, clamp, out_reg);
        o->op = op;
        o->bias = bias;
        o->scale = scale;
        o->clamp = clamp;
        o->reg = out_reg;
    }
    PC_SKIPPED(pc_gx_tev_touch())
}

/* GXSetTevOp() equivalent built from the cached setters. */
void g_GXSetTevColorIn_GXSetTevAlphaIn_wrapper(int stage, int mode)
{
    int inputColor;
    int inputAlpha;

    if (stage == 0)
    {
        inputColor = 10;  /* GX_CC_RASC */
        inputAlpha = 5;   /* GX_CA_RASA */
    }
    else
    {
        inputColor = 0;  /* GX_CC_CPREV */
        inputAlpha = 0;  /* GX_CA_APREV */
    }

    switch (mode)
    {
    case 1:  /* GX_DECAL */
        GXSetTevColorIn_cached(stage, inputColor, 8, 9, 15);
        GXSetTevAlphaIn_cached(stage, 7, 7, 7, inputAlpha);
        break;
    case 0:  /* GX_MODULATE */
        GXSetTevColorIn_cached(stage, 15, 8, inputColor, 15);
        GXSetTevAlphaIn_cached(stage, 7, 4, inputAlpha, 7);
        break;
    case 3:  /* GX_REPLACE */
        GXSetTevColorIn_cached(stage, 15, 15, 15, 8);
        GXSetTevAlphaIn_cached(stage, 7, 7, 7, 4);
        break;
    case 4:  /* GX_PASSCLR */
        GXSetTevColorIn_cached(stage, 15, 15, 15, inputColor);
        GXSetTevAlphaIn_cached(stage, 7, 7, 7, inputAlpha);
        break;
    case 2:  /* GX_BLEND */
        GXSetTevColorIn_cached(stage, inputColor, 15, 8, 8);
        GXSetTevAlphaIn_cached(stage, 7, 4, inputAlpha, 7);
        break;
    }

    GXSetTevColorOp_cached(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp_cached(stage, 0, 0, 0, 1, 0);
}

void g_GXSetTevOrder_wrapper(int stage, int coord, int map, int color)
{
    GXTevOrderCache *o = &current_gx_settings->tevOrders[stage];

    if (map >= 8)
    {
        if (o->coord != coord || o->map != 0xFF || o->color != color)
        {
            GXSetTevOrder(stage, coord, map, color);
            o->coord = coord;
            o->map = 0xFF;
            o->color = color;
            o->texSize.width = 0;
            o->texSize.height = 0;
        }
        PC_SKIPPED(pc_gx_tev_touch())
    }
    else
    {
        GXTexObjCache *t = &current_gx_settings->texObjs[map];

        if (o->coord != coord || o->map != map || o->color != color
         || o->texSize.width != t->size.width || o->texSize.height != t->size.height)
        {
            GXSetTevOrder(stage, coord, map, color);
            o->coord = coord;
            o->map = map;
            o->color = color;
            o->texSize.width = t->size.width;
            o->texSize.height = t->size.height;
        }
        PC_SKIPPED(pc_gx_tev_touch())
    }
}

void GXSetTevKColorSel_cached(int stage, int sel)
{
    if (current_gx_settings->kColorSels[stage] != sel)
    {
        GXSetTevKColorSel(stage, sel);
        current_gx_settings->kColorSels[stage] = sel;
    }
}

void GXSetTevKAlphaSel_cached(int stage, int sel)
{
    if (current_gx_settings->kAlphaSels[stage] != sel)
    {
        GXSetTevKAlphaSel(stage, sel);
        current_gx_settings->kAlphaSels[stage] = sel;
    }
}

void GXSetNumTevStages_cached(u8 nStages)
{
    if (current_gx_settings->numTevStages != nStages)
    {
        GXSetNumTevStages(nStages);
        current_gx_settings->numTevStages = nStages;
    }
}

void GXSetTevKColor_cached(int id, GXColor color)
{
    if (current_gx_settings->kColors[id].r != color.r
     || current_gx_settings->kColors[id].g != color.g
     || current_gx_settings->kColors[id].b != color.b
     || current_gx_settings->kColors[id].a != color.a
     || current_gx_settings->kColorDirty[id] != 0)
    {
        GXSetTevKColor(id, color);
        current_gx_settings->kColorDirty[id] = 0;
        current_gx_settings->kColors[id] = color;
    }
}

void GXLoadTexObj_cached(GXTexObj *obj, int id)
{
    GXTexObjCache *t = &current_gx_settings->texObjs[id];

    if (memcmp(t, obj, sizeof(GXTexObj)) != 0)
    {
        t->size.width = GXGetTexObjWidth(obj);
        t->size.height = GXGetTexObjHeight(obj);
        GXLoadTexObj(obj, id);
        memcpy2(t, obj, sizeof(GXTexObj));
    }
    PC_SKIPPED(pc_gx_texmap_refresh(id))
}

/* GXSetProjection() through the game's own projection hook. */
void g_something_with_GXSetProjectionv(Mtx44 mtx, int type)
{
    float p[7];

    p[0] = type;
    switch (type)
    {
    case 0:  /* GX_PERSPECTIVE */
        p[1] = mtx[0][0];
        p[2] = mtx[0][2];
        p[3] = mtx[1][1];
        p[4] = mtx[1][2];
        p[5] = mtx[2][2];
        p[6] = mtx[2][3];
        break;
    default:  /* GX_ORTHOGRAPHIC */
        p[1] = mtx[0][0];
        p[2] = mtx[0][3];
        p[3] = mtx[1][1];
        p[4] = mtx[1][3];
        p[5] = mtx[2][2];
        p[6] = mtx[2][3];
        break;
    }
    g_smth_with_projection_mtx(p);
}

void GXSetNumIndStages_cached(u8 nIndStages)
{
    if (current_gx_settings->numIndStages != nIndStages)
    {
        GXSetNumIndStages(nIndStages);
        current_gx_settings->numIndStages = nIndStages;
    }
}

/* Note: the original compares the cached tex coord with the indirect stage number. */
void GXSetIndTexOrder_cached(int ind_stage, int tex_coord, int tex_map)
{
    GXIndTexOrderCache *o = &current_gx_settings->indTexOrders[ind_stage];

    if (tex_map >= 8)
    {
        if (o->coord != ind_stage || o->map != tex_map)
        {
            GXSetIndTexOrder(ind_stage, tex_coord, tex_map);
            o->coord = tex_coord;
            o->map = tex_map;
            o->texSize.width = 0;
            o->texSize.height = 0;
        }
    }
    else
    {
        GXTexObjCache *t = &current_gx_settings->texObjs[tex_map];

        if (o->coord != ind_stage || o->map != tex_map
         || o->texSize.width != t->size.width || o->texSize.height != t->size.height)
        {
            GXSetIndTexOrder(ind_stage, tex_coord, tex_map);
            o->coord = tex_coord;
            o->map = tex_map;
            o->texSize.width = t->size.width;
            o->texSize.height = t->size.height;
        }
    }
}

/* GX_ITM_0..2, GX_ITM_S0..2 and GX_ITM_T0..2 share the same three cache slots. */
void g_GXSetIndTexMtx_wrapper(int mtx_id, float offset[2][3], s8 scale_exp)
{
    GXIndTexMtxCache *m;

    if (mtx_id == 0)
        return;
    if (mtx_id <= 3)
        m = &current_gx_settings->indTexMtxs[mtx_id - 1];
    else if (mtx_id <= 7)
        m = &current_gx_settings->indTexMtxs[mtx_id - 5];
    else if (mtx_id <= 11)
        m = &current_gx_settings->indTexMtxs[mtx_id - 9];

    if (m->scale_exp != scale_exp || memcmp(m, offset, sizeof(m->mtx)) != 0)
    {
        GXSetIndTexMtx(mtx_id, offset, scale_exp);
        memcpy2(m, offset, sizeof(m->mtx));
        m->scale_exp = scale_exp;
    }
}

void GXSetTevIndirect_cached(int tev_stage, int ind_stage, int format, int bias_sel, int matrix_sel,
                             int wrap_s, int wrap_t, u8 add_prev, u8 utc_lod, int alpha_sel)
{
    GXTevIndirectCache *c = &current_gx_settings->tevIndirects[tev_stage];

    if (c->ind_stage != ind_stage || c->format != format || c->bias_sel != bias_sel
     || c->matrix_sel != matrix_sel || c->wrap_s != wrap_s || c->wrap_t != wrap_t
     || c->add_prev != add_prev || c->utc_lod != utc_lod || c->alpha_sel != alpha_sel)
    {
        GXSetTevIndirect(tev_stage, ind_stage, format, bias_sel, matrix_sel, wrap_s, wrap_t,
                         add_prev, utc_lod, alpha_sel);
        c->ind_stage = ind_stage;
        c->format = format;
        c->bias_sel = bias_sel;
        c->matrix_sel = matrix_sel;
        c->wrap_s = wrap_s;
        c->wrap_t = wrap_t;
        c->add_prev = add_prev;
        c->utc_lod = utc_lod;
        c->alpha_sel = alpha_sel;
    }
}

/* GXSetTevDirect() equivalent. */
void g_GXSetTevIndirect_zero_if_different(int tev_stage)
{
    GXTevIndirectCache *c = &current_gx_settings->tevIndirects[tev_stage];

    if (c->ind_stage != 0 || c->format != 0 || c->bias_sel != 0 || c->matrix_sel != 0
     || c->wrap_s != 0 || c->wrap_t != 0 || c->add_prev != 0 || c->utc_lod != 0
     || c->alpha_sel != 0)
    {
        GXSetTevIndirect(tev_stage, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        c->ind_stage = 0;
        c->format = 0;
        c->bias_sel = 0;
        c->matrix_sel = 0;
        c->wrap_s = 0;
        c->wrap_t = 0;
        c->add_prev = 0;
        c->utc_lod = 0;
        c->alpha_sel = 0;
    }
}

void GXSetScissor_cached(u32 left, u32 top, u32 wd, u32 ht)
{
    if (current_gx_settings->scissor[0] != left || current_gx_settings->scissor[1] != top
     || current_gx_settings->scissor[2] != wd || current_gx_settings->scissor[3] != ht)
    {
        GXSetScissor(left, top, wd, ht);
        current_gx_settings->scissor[0] = left;
        current_gx_settings->scissor[1] = top;
        current_gx_settings->scissor[2] = wd;
        current_gx_settings->scissor[3] = ht;
    }
}

void GXSetDispCopySrc_cached(u16 left, u16 top, u16 wd, u16 ht)
{
    if (current_gx_settings->dispCopySrc[0] != left || current_gx_settings->dispCopySrc[1] != top
     || current_gx_settings->dispCopySrc[2] != wd || current_gx_settings->dispCopySrc[3] != ht)
    {
        GXSetDispCopySrc(left, top, wd, ht);
        current_gx_settings->dispCopySrc[0] = left;
        current_gx_settings->dispCopySrc[1] = top;
        current_gx_settings->dispCopySrc[2] = wd;
        current_gx_settings->dispCopySrc[3] = ht;
    }
}

void GXSetTexCopySrc_cached(u16 left, u16 top, u16 wd, u16 ht)
{
    if (current_gx_settings->texCopySrc[0] != left || current_gx_settings->texCopySrc[1] != top
     || current_gx_settings->texCopySrc[2] != wd || current_gx_settings->texCopySrc[3] != ht)
    {
        GXSetTexCopySrc(left, top, wd, ht);
        current_gx_settings->texCopySrc[0] = left;
        current_gx_settings->texCopySrc[1] = top;
        current_gx_settings->texCopySrc[2] = wd;
        current_gx_settings->texCopySrc[3] = ht;
    }
}

void GXSetDispCopyDst_cached(u16 wd, u16 ht)
{
    if (current_gx_settings->dispCopyDst[0] != wd || current_gx_settings->dispCopyDst[1] != ht)
    {
        GXSetDispCopyDst(wd, ht);
        current_gx_settings->dispCopyDst[0] = wd;
        current_gx_settings->dispCopyDst[1] = ht;
    }
}

void GXSetTexCopyDst_cached(u16 wd, u16 ht, int fmt, u8 mipmap)
{
    if (current_gx_settings->texCopyDstWidth != wd || current_gx_settings->texCopyDstHeight != ht
     || current_gx_settings->texCopyDstFmt != fmt || current_gx_settings->texCopyDstMipmap != mipmap)
    {
        GXSetTexCopyDst(wd, ht, fmt, mipmap);
        current_gx_settings->texCopyDstWidth = wd;
        current_gx_settings->texCopyDstHeight = ht;
        current_gx_settings->texCopyDstFmt = fmt;
        current_gx_settings->texCopyDstMipmap = mipmap;
    }
}

void GXSetCopyClear_cached(GXColor clear_clr, u32 clear_z)
{
    if (current_gx_settings->copyClearColor.r != clear_clr.r
     || current_gx_settings->copyClearColor.g != clear_clr.g
     || current_gx_settings->copyClearColor.b != clear_clr.b
     || current_gx_settings->copyClearColor.a != clear_clr.a
     || current_gx_settings->copyClearZ != clear_z)
    {
        GXSetCopyClear(clear_clr, clear_z);
        current_gx_settings->copyClearColor = clear_clr;
        current_gx_settings->copyClearZ = clear_z;
    }
}

void GXSetTexCoordGen2_cached(int dst_coord, int func, int src_param, u32 mtx, u8 normalize, u32 pt_texmtx)
{
    GXTexCoordGenCache *g = &current_gx_settings->texCoordGens[dst_coord];

    if (g->func != func || g->src_param != src_param || g->mtx != mtx || g->normalize != normalize
     || g->pt_texmtx != pt_texmtx)
    {
        GXSetTexCoordGen2(dst_coord, func, src_param, mtx, normalize, pt_texmtx);
        g->func = func;
        g->src_param = src_param;
        g->mtx = mtx;
        g->normalize = normalize;
        g->pt_texmtx = pt_texmtx;
    }
}

void GXSetNumTexGens_cached(u8 nTexGens)
{
    if (current_gx_settings->numTexGens != nTexGens)
    {
        GXSetNumTexGens(nTexGens);
        current_gx_settings->numTexGens = nTexGens;
    }
}

void GXSetLineWidth_cached(u8 width, int texOffsets)
{
    if (current_gx_settings->lineWidth != width || current_gx_settings->texOffsets != texOffsets)
    {
        GXSetLineWidth(width, texOffsets);
        current_gx_settings->lineWidth = width;
        current_gx_settings->texOffsets = texOffsets;
    }
}

void GXSetNumChans_cached(u8 nChans)
{
    if (current_gx_settings->numChans != nChans)
    {
        GXSetNumChans(nChans);
        current_gx_settings->numChans = nChans;
    }
}

/* Note: GX_ALPHA1 on its own has no case (the original uses an uninitialised pointer). */
#pragma push
#pragma dont_inline on
void opti_GXSetChanCtrl(int chan, u8 enable, int amb_src, int mat_src, u32 light_mask, int diff_fn,
                        int attn_fn)
{
    GXChanCtrlCache *c;

    switch (chan)
    {
    case 0:  /* GX_COLOR0 */
        c = &current_gx_settings->chanCtrls[0];
        break;
    case 1:  /* GX_COLOR1 */
        c = &current_gx_settings->chanCtrls[1];
        break;
    case 2:  /* GX_ALPHA0 */
        c = &current_gx_settings->chanCtrls[2];
        break;
    case 4:  /* GX_COLOR0A0 */
        opti_GXSetChanCtrl(0, enable, amb_src, mat_src, light_mask, diff_fn, attn_fn);
        chan = 2;
        c = &current_gx_settings->chanCtrls[2];
        break;
    case 5:  /* GX_COLOR1A1 */
        opti_GXSetChanCtrl(1, enable, amb_src, mat_src, light_mask, diff_fn, attn_fn);
        chan = 3;
        c = &current_gx_settings->chanCtrls[3];
        break;
    }

    if (c->enable != enable || c->amb_src != amb_src || c->mat_src != mat_src
     || c->light_mask != light_mask || c->diff_fn != diff_fn || c->attn_fn != attn_fn)
    {
        GXSetChanCtrl(chan, enable, amb_src, mat_src, light_mask, diff_fn, attn_fn);
        c->enable = enable;
        c->amb_src = amb_src;
        c->mat_src = mat_src;
        c->light_mask = light_mask;
        c->diff_fn = diff_fn;
        c->attn_fn = attn_fn;
    }
    PC_SKIPPED(pc_gx_tev_touch())
}
#pragma pop

void GXSetZMode_cached(u8 compareEnable, int func, u8 updateEnable)
{
    if (current_gx_settings->compareEnable != compareEnable || current_gx_settings->compareFunc != func
     || current_gx_settings->updateEnable != updateEnable)
    {
        GXSetZMode(compareEnable, func, updateEnable);
        current_gx_settings->compareEnable = compareEnable;
        current_gx_settings->compareFunc = func;
        current_gx_settings->updateEnable = updateEnable;
    }
}

void g_read_something_from_prev_GX_settings(u8 *compareEnable, int *func, u8 *updateEnable)
{
    *compareEnable = current_gx_settings->compareEnable;
    *func = current_gx_settings->compareFunc;
    *updateEnable = current_gx_settings->updateEnable;
}

#ifndef __MWERKS__
void pc_gxcache_forget_tev(void)
{
    struct GXCache *c = current_gx_settings;

    memset(c->swapModeSel, 0xFF, sizeof(c->swapModeSel));
    memset(c->colorInputs, 0xFF, (u8 *)&c->kColorSels - (u8 *)c->colorInputs);
    c->numTevStages = 0xFF;
    c->numIndStages = 0xFF;
    memset(c->indTexOrders, 0xFF, sizeof(c->indTexOrders));
    memset(c->indTexMtxs, 0xFF, sizeof(c->indTexMtxs));
    memset(c->tevIndirects, 0xFF, sizeof(c->tevIndirects));
    memset(c->texCoordGens, 0xFF, sizeof(c->texCoordGens));
    c->numTexGens = 0xFF;
    c->numChans = 0xFF;
    memset(c->chanCtrls, 0xFF, sizeof(c->chanCtrls));
}
#endif
