/**
 * gxutil.c (main.dol)
 *
 * Small GX helpers that sit in front of avdisp.c: the projection / fog / fog colour shadow state
 * (writes the fog BP registers directly when only the fog "enable" or colour changes), display
 * list begin/end wrappers, the cached vertex descriptor used by every model draw, and the
 * position+normal matrix upload that writes straight into the GX FIFO.
 *
 * SMB1 has the same display list / vertex attribute / matrix upload helpers in gxutil.c. This
 * was split off avdisp.c because it has its own float constants (0.0f and 1.0f appear twice in
 * .sdata2) and its own .bss before avdisp's 32-byte aligned block.
 */

#include "types.h"

typedef struct
{
    u8 r, g, b, a;
} GXColor;

typedef float Mtx[3][4];
typedef float Mtx44[4][4];

/* GX FIFO and the bits of __GXData written directly */
#ifdef __MWERKS__
#define GXWGFifo (*(volatile union { u8 u8; u16 u16; u32 u32; float f32; } *)0xCC008000)
#define GX_WRITE_U8(v) (GXWGFifo.u8 = (v))
#define GX_WRITE_U32(v) (GXWGFifo.u32 = (v))
#else
/* PC port: no FIFO; gx_core.c decodes the BP register writes */
void pc_gx_fifo_u8(u8 v);
void pc_gx_fifo_u32(u32 v);
#define GX_WRITE_U8(v) pc_gx_fifo_u8(v)
#define GX_WRITE_U32(v) pc_gx_fifo_u32(v)
#endif

struct GXData
{
    /*0x00*/ u16 unk0;
    /*0x02*/ u16 bpSentNot;
};
extern struct GXData *gx;

/* Fog / projection shadow state */
struct FogState
{
    /*0x00*/ u8 unk0[4];
    /*0x04*/ float projNear;
    /*0x08*/ float projFar;
    /*0x0C*/ int type;
    /*0x10*/ float startZ;
    /*0x14*/ float endZ;
    /*0x18*/ float farZ;   /* projFar when GXSetFog was last called */
    /*0x1C*/ float nearZ;  /* projNear when GXSetFog was last called */
    /*0x20*/ GXColor color;
    /*0x24*/ u32 fogReg;  /* BP 0xF1 ("fog0"): fog type in bits 21-23 */
    /*0x28*/ u32 colorReg;  /* BP 0xF2: fog colour */
    /*0x2C*/ u32 flags;  /* bit 0: fog enabled */
};

/* 16 entries of 6 bytes, initialised to 0xFF (unused here; pointed to by lbl_80199314) */
struct UnkGxutilEntry
{
    u8 unk0[6];
    u8 filler6[2];
};

static struct FogState s_fog;
static struct UnkGxutilEntry s_unkEntries[16];
float g_some_projection_matrix[7];

/* .sbss is emitted in reverse declaration order */
struct UnkGxutilEntry *lbl_80199314;
u32 s_vtxDesc;  /* lbl_80199310 */

/* Dolphin SDK GX register field macro */
#define GX_SET_REG(reg, val, shift, size) \
    ((reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | (((u32)(val) << (shift)) & (((1 << (size)) - 1) << (shift))))

void GXSetFog(int type, float startz, float endz, float nearz, float farz, GXColor color);
void GXSetProjectionv(const float *ptr);
void C_MTXPerspective(Mtx44 m, float fovY, float aspect, float n, float f);
void GXBeginDisplayList(void *list, u32 size);
u32 GXEndDisplayList(void);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int attr, int type);

void g_set_some_projection_matrix(float fovY, float aspect, float n, float f);
void g_something_with_fog(int type, float start, float end);
void g_something_with_raster_state(int enable);

void gxutil_init(void)
{
    GXColor black = {0, 0, 0, 0};
    int i;
    struct UnkGxutilEntry *entry;

    s_fog.flags = 0;
    s_fog.unk0[0] = 0;
    s_fog.unk0[1] = 0;
    s_fog.unk0[2] = 0;
    s_fog.unk0[3] = 0;
    entry = s_unkEntries;
    lbl_80199314 = entry;
    for (i = 0; i < 16; i++, entry++)
    {
        entry->unk0[0] = 0xFF;
        entry->unk0[1] = 0xFF;
        entry->unk0[2] = 0xFF;
        entry->unk0[3] = 0xFF;
        entry->unk0[4] = 0xFF;
        entry->unk0[5] = 0xFF;
    }
    s_fog.color = black;
    g_set_some_projection_matrix(60.0f, 1.3333334f, 0.01f, 2000.0f);
    g_something_with_fog(4, 0.0f, 0.0f);
    g_something_with_raster_state(0);
}

void g_something_with_fog(int type, float start, float end)
{
    float n = s_fog.projNear;
    float f = s_fog.projFar;
    union
    {
        float f;
        u32 u;
    } a;

    if (end == s_fog.endZ && start == s_fog.startZ && f == s_fog.farZ && n == s_fog.nearZ
     && type == s_fog.type)
        return;
    if (type == 0)
    {
        g_something_with_raster_state(0);
        return;
    }
    s_fog.type = type;
    s_fog.startZ = start;
    s_fog.endZ = end;
    s_fog.farZ = f;
    s_fog.nearZ = n;
    s_fog.flags |= 1;
    GXSetFog(type, start, end, n, f, s_fog.color);
    if (start == end)
        a.f = 0.0f;
    else
        a.f = start / (end - start);
    GX_SET_REG(s_fog.fogReg, a.u >> 12, 0, 11);
    GX_SET_REG(s_fog.fogReg, a.u >> 23, 11, 8);
    GX_SET_REG(s_fog.fogReg, a.u >> 31, 19, 1);
    GX_SET_REG(s_fog.fogReg, 0, 20, 1);
    GX_SET_REG(s_fog.fogReg, 0xF1, 24, 8);
}

#ifdef __MWERKS__
void fn_80066520(GXColor *color)
{
    u32 reg;
#else
/* PC port: the callers pass the colour by value, which MWCC implements as a
 * pointer to a copy */
void fn_80066520(GXColor colorValue)
{
    GXColor *color = &colorValue;
    u32 reg;
#endif

    if (s_fog.color.r == color->r && s_fog.color.g == color->g && s_fog.color.b == color->b)
        return;
    s_fog.color.b = color->b;
    s_fog.color.r = color->r;
    s_fog.color.g = color->g;
    GX_SET_REG(reg, color->b, 0, 8);
    GX_SET_REG(reg, color->g, 8, 8);
    GX_SET_REG(reg, color->r, 16, 8);
    GX_SET_REG(reg, 0xF2, 24, 8);
    s_fog.colorReg = reg;
    gx->bpSentNot = 0;
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(reg);
}

/* Writes the fog BP register (type field changed) */
#define fog_write_reg(val) \
    do \
    { \
        u32 reg_ = (val); \
        s_fog.fogReg = reg_; \
        gx->bpSentNot = 0; \
        GX_WRITE_U8(0x61); \
        GX_WRITE_U32(reg_); \
    } while (0)

/* Turns fog on (restores the stored type) or off (type field 0) */
void g_something_with_raster_state(int enable)
{
    u32 reg;

    if (enable)
    {
        if (s_fog.flags & 1)
            return;
        reg = s_fog.fogReg;
        s_fog.flags |= 1;
        if (((reg >> 21) & 7) != s_fog.type)
            fog_write_reg((reg & ~(7 << 21)) | (s_fog.type << 21));
    }
    else
    {
        if (!(s_fog.flags & 1))
            return;
        reg = s_fog.fogReg;
        s_fog.flags &= ~1;
        if (((reg >> 21) & 7) != 0)
            fog_write_reg(reg & ~(7 << 21));
    }
}

/* Per-shape fog on/off while fog is enabled (GMA shape flag NO_FOG) */
void fog_enable_for_shape(int enable)
{
    u32 reg;

    if (!(s_fog.flags & 1))
        return;
    if (enable)
    {
        reg = s_fog.fogReg;
        if (((reg >> 21) & 7) != s_fog.type)
            fog_write_reg((reg & ~(7 << 21)) | (s_fog.type << 21));
    }
    else
    {
        reg = s_fog.fogReg;
        if (((reg >> 21) & 7) != 0)
            fog_write_reg(reg & ~(7 << 21));
    }
}

void g_set_some_projection_matrix(float fovY, float aspect, float n, float f)
{
    Mtx44 m;

    s_fog.projNear = n;
    s_fog.projFar = f;
    C_MTXPerspective(m, fovY, aspect, n, f);
    g_some_projection_matrix[0] = 0.0f;
    g_some_projection_matrix[1] = m[0][0];
    g_some_projection_matrix[2] = m[0][2];
    g_some_projection_matrix[3] = m[1][1];
    g_some_projection_matrix[4] = m[1][2];
    g_some_projection_matrix[5] = m[2][2];
    g_some_projection_matrix[6] = m[2][3];
    GXSetProjectionv(g_some_projection_matrix);
}

/* Sets a projection given in GXSetProjectionv form and derives near/far for the fog */
void g_smth_with_projection_mtx(float *p)
{
    if (0.0f == p[0])
        s_fog.projNear = p[6] / (p[5] - 1.0f);
    else
        s_fog.projNear = -(1.0f + p[6]) / p[5];
    s_fog.projFar = p[6] / p[5];
    g_some_projection_matrix[0] = p[0];
    g_some_projection_matrix[1] = p[1];
    g_some_projection_matrix[2] = p[2];
    g_some_projection_matrix[3] = p[3];
    g_some_projection_matrix[4] = p[4];
    g_some_projection_matrix[5] = p[5];
    g_some_projection_matrix[6] = p[6];
    GXSetProjectionv(g_some_projection_matrix);
}

void gx_begin_display_list_wrapper(void *list, u32 size)
{
    GXBeginDisplayList(list, size);
}

u32 gx_end_display_list_wrapper(void)
{
    return GXEndDisplayList();
}

void g_zero_something(void)
{
    s_vtxDesc = 0;
}

/* Sets the GX vertex descriptor from a GMA shape's attribute mask (bit n = GXAttr n, direct) */
void g_something_with_GX_vtx_desc(u32 attrs)
{
    u32 i;

    if (attrs != s_vtxDesc)
    {
        GXClearVtxDesc();
        s_vtxDesc = attrs;
        for (i = 0; i <= 16; i++, attrs >>= 1)
        {
            if (attrs & 1)
                GXSetVtxDesc(i, 1);
        }
    }
}

void fn_800668FC(void) {}

#ifdef __MWERKS__

/* GXLoadPosMtxImm(mtx, id * 3) + GXLoadNrmMtxImm(mtx, id * 3), written directly to the FIFO */
asm void load_gx_pos_nrm_mtx(register Mtx mtx, register int id)
{
    nofralloc
    mr r5, r4
    add r4, r4, r4
    add r4, r4, r5
    li r7, 0x10
    add r5, r4, r4
    lis r6, 0xCC00
    add r4, r5, r4
    ori r6, r6, 0x8000
    add r5, r5, r5
    addis r5, r5, 0xb
    stb r7, 0(r6)
    stw r5, 0(r6)
    psq_l f0, 0(mtx), 0, 0
    psq_l f1, 8(mtx), 0, 0
    psq_l f2, 16(mtx), 0, 0
    psq_l f3, 24(mtx), 0, 0
    psq_l f4, 32(mtx), 0, 0
    psq_l f5, 40(mtx), 0, 0
    psq_st f0, 0(r6), 0, 0
    psq_st f1, 0(r6), 0, 0
    psq_st f2, 0(r6), 0, 0
    psq_st f3, 0(r6), 0, 0
    psq_st f4, 0(r6), 0, 0
    psq_st f5, 0(r6), 0, 0
    addis r4, r4, 8
    addi r4, r4, 0x400
    stb r7, 0(r6)
    stw r4, 0(r6)
    psq_st f0, 0(r6), 0, 0
    psq_st f1, 0(r6), 1, 0
    psq_st f2, 0(r6), 0, 0
    psq_st f3, 0(r6), 1, 0
    psq_st f4, 0(r6), 0, 0
    psq_st f5, 0(r6), 1, 0
    blr
}

/* Same as load_gx_pos_nrm_mtx(<matrix at the start of the locked cache>, 0) */
asm void g_smth_with_gpu_and_locked_cache_mtx(void)
{
    nofralloc
    lis r4, 0xE000
    xor r3, r3, r3
    mr r5, r3
    li r7, 0x10
    lis r6, 0xCC00
    ori r6, r6, 0x8000
    add r5, r5, r5
    addis r5, r5, 0xb
    stb r7, 0(r6)
    stw r5, 0(r6)
    psq_l f0, 0(r4), 0, 0
    psq_l f1, 8(r4), 0, 0
    psq_l f2, 16(r4), 0, 0
    psq_l f3, 24(r4), 0, 0
    psq_l f4, 32(r4), 0, 0
    psq_l f5, 40(r4), 0, 0
    psq_st f0, 0(r6), 0, 0
    psq_st f1, 0(r6), 0, 0
    psq_st f2, 0(r6), 0, 0
    psq_st f3, 0(r6), 0, 0
    psq_st f4, 0(r6), 0, 0
    psq_st f5, 0(r6), 0, 0
    addis r3, r3, 8
    addi r3, r3, 0x400
    stb r7, 0(r6)
    stw r3, 0(r6)
    psq_st f0, 0(r6), 0, 0
    psq_st f1, 0(r6), 1, 0
    psq_st f2, 0(r6), 0, 0
    psq_st f3, 0(r6), 1, 0
    psq_st f4, 0(r6), 0, 0
    psq_st f5, 0(r6), 1, 0
    blr
}
#else
/* PC port: C versions writing the same FIFO stream (XF loads decoded by
 * gx_core.c): 12 floats of position matrix id*3 at XF address id*12, then the
 * 3x3 part as normal matrix id*3 at 0x400 + id*9 */
void pc_gx_fifo_f32(float v);
extern Mtx *mtxa;  /* struct MathutilData *: mtxA (the locked cache matrix) is its first member */

void load_gx_pos_nrm_mtx(Mtx mtx, int id)
{
    int i, j;

    GX_WRITE_U8(0x10);
    GX_WRITE_U32((11 << 16) | (id * 12));
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            pc_gx_fifo_f32(mtx[i][j]);
    GX_WRITE_U8(0x10);
    GX_WRITE_U32((8 << 16) | (0x400 + id * 9));
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            pc_gx_fifo_f32(mtx[i][j]);
}

void g_smth_with_gpu_and_locked_cache_mtx(void)
{
    load_gx_pos_nrm_mtx(*mtxa, 0);
}
#endif
