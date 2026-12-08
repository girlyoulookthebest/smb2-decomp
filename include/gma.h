#ifndef GMA_H
#define GMA_H

/*
 * GMA model archives (GCMF models) and TPL texture archives: the disc/heap-image
 * structs shared by the DOL renderer and loaders (src/dol/avdisp.c, avload.c), the REL
 * code (avdisp.h, bitmap.h) and the PC port. See docs/avdisp.md section 2.
 *
 * The files are used in place, so the layouts are fixed: pointer fields are DPTR (4 bytes
 * on the x64 PC build, docs/x64.md; empty on GC). The static asserts at the end check the
 * GC offsets on every PC build.
 */

#include "types.h"
#include "gxtypes.h"
#include "mathtypes.h"

/* ---- TPL ---- */

struct TPLTextureHeader
{
    /*0x00*/ u32 format;  /* bits 0-4 GXTexFmt, 0x100: (avload) */
    /*0x04*/ u32 imageOffset;  /* from the start of the file */
    /*0x08*/ u16 width;
    /*0x0A*/ u16 height;
    /*0x0C*/ u16 unkC;  /* max LOD (g_init_gma_texture, nl2ngc) */
    /*0x0E*/ u16 unkE;
};  /* size = 0x10 */

/* A loaded TPL (the 0x10 header in front of the file image) */
struct TPL
{
    /*0x00*/ u32 numTextures;
    /*0x04*/ struct TPLTextureHeader * DPTR texHeaders;
    /*0x08*/ u8 * DPTR fileData;
    /*0x0C*/ GXTexObj * DPTR texObjs;  /* bitmap.c load_bmp: one texture object per texture;
                                        * avload.c g_load_tpl: 0, bit 0 = don't free */
};  /* size = 0x10 */

/* ---- GMA ---- */

/* GMATevLayer.flags (see SMB1 gma.h) */
enum
{
    GMA_TEV_LAYER_FLAG_TYPE_VIEW_SPECULAR = 1 << 0,
    GMA_TEV_LAYER_FLAG_TYPE3 = 1 << 1,
    /* bits 2-3 wrap S, bits 4-5 wrap T */
    GMA_TEV_LAYER_FLAG_DO_EDGE_LOD = 1 << 6,
    /* bits 7-10 max LOD */
    GMA_TEV_LAYER_FLAG_MAGFILT_NEAR = 1 << 11,
    GMA_TEV_LAYER_FLAG_TYPE_ALPHA_BLEND = 1 << 13,
    GMA_TEV_LAYER_FLAG_TYPE_WORLD_SPECULAR = 1 << 15,
    GMA_TEV_LAYER_FLAG_UNK16 = 1 << 16,
};

/* One texture/TEV layer of a model (model->tevLayers[], 0x20 bytes) */
struct GMATevLayer
{
    /*0x00*/ u32 flags;
    /*0x04*/ u16 texIndex;
    /*0x06*/ s8 lodBias;
    /*0x07*/ u8 maxAniso;
    /*0x08*/ GXTexObj * DPTR texObj;  /* set by g_init_gma_model_materials */
    /*0x0C*/ u8 unkC;  /* specular intensity */
    /*0x0D*/ u8 texGroup;  /* matched by fn_80066C40 / fn_80066C98 */
    /*0x0E*/ u8 fillerE[2];
    /*0x10*/ u32 unk10;  /* combine modes: bits 0-3 colour, 4-7 alpha (fn_80066C40).
                          * PC: native byte order after the load-time swap (endian_gma.c) */
    /*0x14*/ void * DPTR imagePtr;  /* original image data (set by g_init_gma_texture) */
    /*0x18*/ u8 filler18[0x20 - 0x18];
};  /* size = 0x20 */

/* GMAModel.flags */
enum
{
    GCMF_16BIT = 0x01,
    GCMF_STITCHING = 0x04,
    GCMF_SKIN = 0x08,
    GCMF_EFFECTIVE = 0x10,
};

struct GMAModel
{
    /*0x00*/ u32 magic;  /* "GCMF" */
    /*0x04*/ u32 flags;  /* GCMF_*; 0x20 record / 0x40 replay display lists (one shot) */
    /*0x08*/ Vec boundSphereCenter;
    /*0x14*/ float boundSphereRadius;
    /*0x18*/ u16 tevLayerCount;
    /*0x1A*/ u16 opaqueShapeCount;
    /*0x1C*/ u16 translucentShapeCount;
    /*0x1E*/ u8 mtxCount;
    /*0x1F*/ u8 filler1F[1];
    /*0x20*/ u32 headerSize;  /* offset of the first shape (or of the GMADeformHeader) */
    /*0x24*/ GXTexObj * DPTR texObjs;
    /*0x28*/ u8 mtxIndexes[8];
    /*0x30*/ u8 * DPTR dlRecordPtr;  /* deformable models: next free byte of the display list record buffer */
    /*0x34*/ u32 dlRecordSize;  /* deformable models: total bytes recorded */
    /*0x38*/ u8 filler38[0x8];
    /*0x40*/ struct GMATevLayer tevLayers[0];
};  /* size = 0x40 */

/* GMAShape.flags */
enum
{
    GMA_SHAPE_FLAG_UNLIT = 1 << 0,
    GMA_SHAPE_FLAG_DOUBLE_SIDED = 1 << 1,
    GMA_SHAPE_FLAG_NO_FOG = 1 << 2,
    GMA_SHAPE_FLAG_CUSTOM_MAT_AMB_COLOR = 1 << 3,
    GMA_SHAPE_FLAG_CUSTOM_BLEND_SRC = 1 << 5,
    GMA_SHAPE_FLAG_CUSTOM_BLEND_DST = 1 << 6,
    GMA_SHAPE_FLAG_SIMPLE_MATERIAL = 1 << 7,
    GMA_SHAPE_FLAG_VERT_COLORS = 1 << 8,
};

/* GMAShape.dispListFlags */
enum
{
    GMA_SHAPE_HAS_DLIST0 = 1 << 0,  /* cull front by default */
    GMA_SHAPE_HAS_DLIST1 = 1 << 1,  /* cull back by default */
    GMA_SHAPE_HAS_DLIST2 = 1 << 2,
    GMA_SHAPE_HAS_DLIST3 = 1 << 3,
};

/* Two extra display lists that may follow a shape's first two */
struct GMAExtraDispLists
{
    /*0x00*/ u8 mtxIndices[8];
    /*0x08*/ u32 dispListSizes[2];
    /*0x10*/ u8 filler10[0x20 - 0x10];
    /*0x20*/ u8 dispLists[0];
};  /* size = 0x20 */

struct GMAShape
{
    /*0x00*/ u32 flags;
    /*0x04*/ GXColor materialColor;
    /*0x08*/ GXColor ambientColor;
    /*0x0C*/ GXColor specularColor;
    /*0x10*/ u8 filler10[1];
    /*0x11*/ u8 alpha;
    /*0x12*/ u8 tevLayerCount;
    /*0x13*/ u8 dispListFlags;
    /*0x14*/ u8 unk14;
    /*0x15*/ u8 unk15;
    /*0x16*/ u16 tevLayerIdxs[3];
    /*0x1C*/ u32 vtxAttrs;
    /*0x20*/ u8 mtxIndices[8];
    /*0x28*/ u32 dispListSizes[2];  /* bytes; deformable shapes: index stream entries */
    /*0x30*/ Vec origin;
    /*0x3C*/ float unk3C;  /* refraction strength */
    /*0x40*/ u32 blendFactors;
    /*0x44*/ u8 filler44[4];
    /*0x48*/ u8 * DPTR recordedDispLists[2];  /* deformable shapes: recorded display lists (GCMF flag 0x20/0x40) */
    /*0x50*/ u32 recordedDispListSizes[2];
    /*0x58*/ u8 filler58[0x60 - 0x58];
    /*0x60*/ u8 dispLists[0];
};  /* size = 0x60 */

/*
 * Header of a deformable (GCMF_SKIN / GCMF_EFFECTIVE) model, at model + headerSize. The shape
 * headers (0x60 bytes each, without inline display lists) follow it. Offsets are from the
 * header. Vertex array: f32 models 0x40 bytes per vertex (pos 0x00, nrm 0x0C, tex0-2
 * 0x18/0x20/0x28, RGBA8 0x30, skin entry count u8 0x34); GCMF_16BIT models 0x20 bytes
 * (s16 pos 0x00, nrm 0x06, tex0-2 0x0C/0x10/0x14, RGBA8 0x18). Index streams: repeated
 * {count, count x vertex byte offset}, u32 (f32 models) or u16 (GCMF_16BIT).
 */
struct GMADeformHeader
{
    /*0x00*/ u32 vtxCount;  /* number of vertices in the vertex array */
    /*0x04*/ u32 skinSrcOffset;  /* skin source entries (0x20 bytes: pos, nrm, u16 mtx, f32 weight) */
    /*0x08*/ u32 vtxArrayOffset;  /* vertex array */
    /*0x0C*/ u32 indexOffset;  /* strip index streams of all shapes */
    /*0x10*/ u8 filler10[0x1C - 0x10];  /* 0x10: GCMF_SKIN: offset of the s16 bone parent table (fn_80069964) */
    /*0x1C*/ u32 modelFlags;  /* copy of model->flags, set by g_init_gma_model_materials */
};  /* size = 0x20 */

struct GMAModelEntry
{
    /*0x00*/ struct GMAModel * DPTR model;
    /*0x04*/ char * DPTR name;
};  /* size = 0x8 */

struct GMA
{
    /*0x00*/ u32 numModels;
    /*0x04*/ u8 * DPTR modelsBase;
    /*0x08*/ struct GMAModelEntry * DPTR modelEntries;
    /*0x0C*/ char * DPTR namesBase;
    /*0x10*/ u32 flags;  /* bit 0: don't free */
};  /* size = 0x14 */

#ifndef __MWERKS__
#include <stddef.h>
#define GMA_ASSERT_OFFSET(s, f, o) _Static_assert(offsetof(struct s, f) == (o), #s "." #f)
#define GMA_ASSERT_SIZE(s, n) _Static_assert(sizeof(struct s) == (n), "sizeof " #s)
GMA_ASSERT_SIZE(TPLTextureHeader, 0x10);
GMA_ASSERT_OFFSET(TPL, texObjs, 0x0C);
GMA_ASSERT_SIZE(TPL, 0x10);
GMA_ASSERT_OFFSET(GMATevLayer, texObj, 0x08);
GMA_ASSERT_OFFSET(GMATevLayer, unk10, 0x10);
GMA_ASSERT_OFFSET(GMATevLayer, imagePtr, 0x14);
GMA_ASSERT_SIZE(GMATevLayer, 0x20);
GMA_ASSERT_OFFSET(GMAModel, texObjs, 0x24);
GMA_ASSERT_OFFSET(GMAModel, dlRecordPtr, 0x30);
GMA_ASSERT_OFFSET(GMAModel, tevLayers, 0x40);
GMA_ASSERT_SIZE(GMAModel, 0x40);
GMA_ASSERT_SIZE(GMAExtraDispLists, 0x20);
GMA_ASSERT_OFFSET(GMAShape, unk3C, 0x3C);
GMA_ASSERT_OFFSET(GMAShape, recordedDispLists, 0x48);
GMA_ASSERT_OFFSET(GMAShape, recordedDispListSizes, 0x50);
GMA_ASSERT_SIZE(GMAShape, 0x60);
GMA_ASSERT_SIZE(GMADeformHeader, 0x20);
GMA_ASSERT_SIZE(GMAModelEntry, 0x8);
GMA_ASSERT_OFFSET(GMA, flags, 0x10);
GMA_ASSERT_SIZE(GMA, 0x14);
#undef GMA_ASSERT_OFFSET
#undef GMA_ASSERT_SIZE
#endif

#endif
