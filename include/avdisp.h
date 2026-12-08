#ifndef AVDISP_H
#define AVDISP_H

#include "types.h"
#include "mathutil.h"
#include "bitmap.h"
#include "gx.h"

/* GMA model archives, drawn by the "avdisp" renderer (struct GMA, GMAModel, GMAShape, ...). */
#include "gma.h"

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

struct BallEnvShape
{
    /*0x00*/ u8 filler0[0x12];
    /*0x12*/ u8 unk12;
    /*0x13*/ u8 filler13[2];
    /*0x15*/ u8 unk15;
};

/* Argument passed to background ball env-map callbacks */
struct BallEnvArg
{
    /*0x00*/ s32 unk0;
    /*0x04*/ struct BallEnvShape *shape;
    /*0x08*/ void *unk8;
    /*0x0C*/ struct TevStageInfo tev;
};

extern struct GMA *init_common_gma;

void avdisp_set_scale_factor(float scale);
void avdisp_set_alpha(float alpha);
void avdisp_draw_model_culled_sort_always(struct GMAModel *model);
void avdisp_draw_model_culled_sort_never(struct GMAModel *model);
void avdisp_draw_model_culled_sort_auto(struct GMAModel *model);
void avdisp_draw_model_unculled_sort_auto(struct GMAModel *model);
void avdisp_draw_model_unculled_sort_always(struct GMAModel *model);
void avdisp_draw_model_unculled_sort_never(struct GMAModel *model);
void avdisp_set_z_mode(int compareEnable, int compareFunc, int updateEnable);
void set_post_mult_color(float r, float g, float b, float a);
void load_gx_pos_nrm_mtx(Mtx mtx, int id);

#endif
