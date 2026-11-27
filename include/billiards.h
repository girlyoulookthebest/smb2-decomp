/* Monkey Billiards (mkb2.rel_mini_billiards.rel, REL module 6): declarations shared by the
 * billiards TUs. Original file name (OSPanic): mini_billiards.c */
#ifndef BILLIARDS_H
#define BILLIARDS_H

#include "types.h"
#include "ape_internal.h"
#include "avdisp.h"
#include "background.h"
#include "ball.h"
#include "bitmap.h"
#include "camera.h"
#include "dip.h"
#include "effect.h"
#include "event.h"
#include "frustum.h"
#include "gx.h"
#include "input.h"
#include "item.h"
#include "libc.h"
#include "light.h"
#include "macros.h"
#include "mathutil.h"
#include "mode.h"
#include "nl2ngc.h"
#include "pc_hfr.h"
#include "pool.h"
#include "rand.h"
#include "shadow.h"
#include "sound.h"
#include "sprite.h"
#include "stage.h"
#include "stcoli.h"
#include "stobj.h"
#include "textdraw.h"
#include "world.h"

/* ---- shared structs (coordinator). Add/retype fields by splitting a filler IN PLACE with the
   offset comment; never reorder or resize. Commit such edits separately
   ("billiards.h struct: ..."). ---- */

/* One billiard ball (lbl_6_bss_EF10[16]: 0 = cue ball, 1-15 = numbered balls), stride 0x6C. */
struct BilliardsBall
{
    /*0x00*/ s8 flags;  /* 1 = on the table (read sign-extended everywhere) */
    /*0x01*/ s8 unk1;         /* lag for the break: this ball has been shot */
    /*0x02*/ s8 unk2;         /* cleared when the ball collides */
    /*0x03*/ s8 pocketed;     /* set to 1 when it drops into a pocket */
    /*0x04*/ s8 lastHitType;  /* kind of the last collision (BILLIARDS_HIT_*) */
    /*0x05*/ s8 lastHitId;    /* cushion / ball / pocket index of the last collision */
    /*0x06*/ s8 lastBallHit;  /* last ball it collided with */
    /*0x07*/ u8 unk7;
    /*0x08*/ u8 unk8;
    /*0x09*/ u8 filler9[0xC - 0x9];
    /*0x0C*/ f32 unkC;
    /*0x10*/ f32 unk10;
    /*0x14*/ Vec pos;
    /*0x20*/ Vec unk20;       /* position at the start of the current sub-step */
    /*0x2C*/ Vec unk2C;
    /*0x38*/ Vec unk38;       /* velocity (units per frame) */
    /*0x44*/ f32 stepT;       /* fraction of the frame already simulated (fn_6_1508C) */
    /*0x48*/ Quat orient;     /* orientation */
    /*0x58*/ Quat rot;        /* rotation per frame (spin) */
    /*0x68*/ struct Ape *unk68;  /* the ball's monkey (NULL when none) */
};  /* size 0x6C */

/* A plane n.p = d (table walls / cushions). */
struct BilliardsPlane
{
    /*0x00*/ Vec n;
    /*0x0C*/ f32 d;
};  /* size 0x10 */

/* One cushion segment of the table (lbl_6_rodata_0[52], stride 0x28). */
struct BilliardsWallDef
{
    /*0x00*/ struct BilliardsPlane face;   /* cushion face */
    /*0x10*/ struct BilliardsPlane side;   /* plane along the segment */
    /*0x20*/ f32 halfLen;
    /*0x24*/ f32 unk24;
};  /* size 0x28 */

/* Runtime copy of a cushion segment (lbl_6_bss_C0[52], stride 0x30): face, {0,1,0,0.5}, side. */
struct BilliardsWall
{
    /*0x00*/ struct BilliardsPlane planes[3];
};  /* size 0x30 */

/* One pocket (lbl_6_rodata_820[6], stride 0x18). */
struct BilliardsPocket
{
    /*0x00*/ Vec pos;
    /*0x0C*/ f32 radius;
    /*0x10*/ f32 dirX;
    /*0x14*/ f32 dirZ;
};  /* size 0x18 */

/* Collision kinds of the ball step (fn_6_1508C) */
enum
{
    BILLIARDS_HIT_CUSHION = 0,
    BILLIARDS_HIT_CORNER = 1,      /* cushion end at +halfLen */
    BILLIARDS_HIT_CORNER_NEG = 2,  /* cushion end at -halfLen (never detected) */
    BILLIARDS_HIT_BALL = 3,
    BILLIARDS_HIT_POCKET = 4,
};

/* Delayed sound request (lbl_6_bss_FF28, fn_6_F12C); delay -1 = free slot. */
struct BilliardsSoundReq
{
    /*0x00*/ s16 delay;
    /*0x02*/ u8 filler2[2];
    /*0x04*/ s32 smthWithSound;     /* g_smth_with_sound when queued */
    /*0x08*/ s32 playerIdForSound;  /* g_player_id_for_sound when queued */
    /*0x0C*/ s32 soundId;
};  /* size 0x10 */

/* Collision log entry (lbl_6_bss_103EC[48], written by fn_6_1508C) */
struct BilliardsHitLog
{
    /*0x00*/ s8 type;
    /*0x01*/ s8 ballId;
    /*0x02*/ s8 otherId;
    /*0x03*/ u8 filler3;
    /*0x04*/ f32 t;
    /*0x08*/ f32 impact;
    /*0x0C*/ Vec pos;
};  /* size 0x18 */

/* Packed per-ball, per-frame record (lbl_6_bss_AA0[0x12C0], 12 bytes; fn_6_854 resets it, the
 * billiards_4.c functions fill and read it). MWCC bitfields, MSB first, all in 32-bit units; MWCC
 * accesses each through the smallest aligned unit holding it (unk0_11 via lwz 0x0, unk0_17 via
 * lha 0x2, unk0_29 via lbz 0x3).
 * Names give the byte offset of the unit and the first bit inside the record word. */
struct BilliardsFrameBall
{
    /* bits  0-10 */ u32 unk0_0 : 11;
    /* bits 11-16 */ s32 unk0_11 : 6;
    /* bits 17-28 */ s32 unk0_17 : 12;
    /* bit  29    */ u32 unk0_29 : 1;
    /* bits 30-31 */ u32 unk0_30 : 2;
    /* bits 32-42 */ s32 unk4_0 : 11;
    /* bits 43-46 */ u32 unk4_11 : 4;
    /* bits 47-52 */ s32 unk4_15 : 6;
    /* bits 53-58 */ s32 unk4_21 : 6;
    /* bits 59-63 */ s32 unk4_27 : 5;
    /* bits 64-67 */ u32 unk8_0 : 4;
    /* bits 68-74 */ s32 unk8_4 : 7;
    /* bits 75-81 */ s32 unk8_11 : 7;
    /* bits 82-88 */ s32 unk8_18 : 7;
    /* bits 89-95 */ s32 unk8_25 : 7;
};  /* size 0xC on GC */


/* Per-player record (lbl_6_bss_A80[4], stride 8). */
struct BilliardsPlayer
{
    /*0x00*/ s8 playerId;
    /*0x01*/ s8 unk1;  /* 0-3: selects the player marker model */
    /*0x02*/ s8 unk2;  /* CPU shot strategy (0-3, billiards_6.c) */
    /*0x03*/ s8 unk3;
    /*0x04*/ s8 unk4;  /* nonzero: aiming guide shows the object ball path */
    /*0x05*/ s8 unk5;  /* read sign-extended (billiards_1.c) */
    /*0x06*/ s16 unk6;
};  /* size 0x8 */

/* Statistics of one player in one game mode (lbl_6_bss_EBA0[mode][player]), stride 0x2C. */
struct BilliardsStats
{
    /*0x00*/ s8 unk0;
    /*0x01*/ s8 unk1;
    /*0x02*/ s8 unk2;
    /*0x03*/ s8 unk3;
    /*0x04*/ s8 unk4;
    /*0x05*/ u8 filler5;
    /*0x06*/ s16 wins;
    /*0x08*/ s16 unk8;
    /*0x0A*/ s16 aces;
    /*0x0C*/ s16 runOuts;
    /*0x0E*/ s16 fouls;
    /*0x10*/ s16 chng;
    /*0x12*/ s16 breakAces;
    /*0x14*/ s16 breakRuns;
    /*0x16*/ s16 combos;
    /*0x18*/ s16 kisses;
    /*0x1A*/ s16 cannons;
    /*0x1C*/ s32 drops;
    /*0x20*/ s32 shots;
    /*0x24*/ s16 twoDas;
    /*0x26*/ s16 twoDtm;
    /*0x28*/ s16 unk28;
    /*0x2A*/ u8 filler2A[2];
};  /* size 0x2C */

/* Aiming target (lbl_6_bss_F604): where the cue ball goes and where the object ball goes. */
struct BilliardsAim
{
    /*0x00*/ Vec cueTarget;
    /*0x0C*/ Vec ballTarget;
};  /* size 0x18 */

/* One of the 0x40 small spinning objects (lbl_6_bss_F628), stride 0x24: the confetti / pieces
 * thrown out at the end of a game (fn_6_B498). */
struct BilliardsParticle
{
    /*0x00*/ s8 active;
    /*0x01*/ u8 filler1[3];
    /*0x04*/ Vec pos;
    /*0x10*/ Vec vel;
    /*0x1C*/ s16 rotX;
    /*0x1E*/ s16 rotY;
    /*0x20*/ s16 rotSpeedX;
    /*0x22*/ s16 rotSpeedY;
};  /* size 0x24 */

/* Small struct lbl_6_bss_F5E4. */
struct BilliardsF5E4
{
    /*0x00*/ s8 unk0;
    /*0x01*/ s8 unk1;
    /*0x02*/ s8 unk2;
    /*0x03*/ u8 filler3;
    /*0x04*/ s16 unk4;
};  /* size 0x8 */

/* ---- billiards.c .bss 0x0-0x10878: globals used by several TUs (defined in billiards.c, in
   address order). Types are first guesses from access widths: retype (same size!) in a separate
   small commit "billiards.h: retype lbl_6_bss_X", changing billiards.c's definition with it. ---- */
extern s16 lbl_6_bss_0;                          /* 0x00000 size 0x2 */
extern s8 lbl_6_bss_2;                           /* 0x00002 size 0x1 */
extern s16 lbl_6_bss_4;                          /* 0x00004 size 0x2 */
extern s8 lbl_6_bss_6;                           /* 0x00006 size 0x1 */
extern s16 lbl_6_bss_8;                          /* 0x00008 size 0x2 */
extern s16 lbl_6_bss_A;                          /* 0x0000A size 0x2 */
extern s8 lbl_6_bss_C;                           /* 0x0000C size 0x1 */
extern s8 lbl_6_bss_D;                           /* 0x0000D size 0x1 */
extern s8 lbl_6_bss_E;                           /* 0x0000E size 0x1 */
extern s8 lbl_6_bss_F;                           /* 0x0000F size 0x1 */
extern s8 lbl_6_bss_10;                          /* 0x00010 size 0x1 */
extern s8 lbl_6_bss_11;                          /* 0x00011 size 0x1 */
extern s8 lbl_6_bss_12;                          /* 0x00012 size 0x1 */
extern s8 lbl_6_bss_13;                          /* 0x00013 size 0x1 */
extern s8 lbl_6_bss_14;                          /* 0x00014 size 0x1 */
extern s8 lbl_6_bss_15;                          /* 0x00015 size 0x1 */
extern s8 lbl_6_bss_16;                          /* 0x00016 size 0x1 */
extern s8 lbl_6_bss_17;                          /* 0x00017 size 0x1 */
extern s8 lbl_6_bss_18;                          /* 0x00018 size 0x1 */
extern s8 lbl_6_bss_19;                          /* 0x00019 size 0x1 */
extern u8 lbl_6_bss_1A;                          /* 0x0001A size 0x1 */
extern s8 lbl_6_bss_1B;                          /* 0x0001B size 0x1 */
extern u8 lbl_6_bss_1C;                          /* 0x0001C size 0x1 */
extern s8 lbl_6_bss_1D;                          /* 0x0001D size 0x1 */
extern s8 lbl_6_bss_1E;                          /* 0x0001E size 0x1 */
extern s32 lbl_6_bss_20;                         /* 0x00020 size 0x4 */
extern s16 lbl_6_bss_24;                         /* 0x00024 size 0x2 */
extern s16 lbl_6_bss_26;                         /* 0x00026 size 0x2 */
extern s8 lbl_6_bss_28;                          /* 0x00028 size 0x1 */
extern u8 lbl_6_bss_29;                          /* 0x00029 size 0x1 */
extern s8 lbl_6_bss_2A;                          /* 0x0002A size 0x1 */
extern s8 lbl_6_bss_2B;                          /* 0x0002B size 0x1 */
extern s8 lbl_6_bss_2C;                          /* 0x0002C size 0x1 */
extern s8 lbl_6_bss_2D;                          /* 0x0002D size 0x1 */
extern s32 lbl_6_bss_30;                         /* 0x00030 size 0x4 */
extern s32 lbl_6_bss_34;                         /* 0x00034 size 0x4 */
extern u8 lbl_6_bss_38;                          /* 0x00038 size 0x1 */
extern s32 lbl_6_bss_3C;                         /* 0x0003C size 0x4 */
extern s32 lbl_6_bss_40;                         /* 0x00040 size 0x4 */
extern s32 lbl_6_bss_44;                         /* 0x00044 size 0x4 */
extern s32 lbl_6_bss_48;                         /* 0x00048 size 0x4 */
extern f32 lbl_6_bss_4C;                         /* 0x0004C size 0x4 */
extern f32 lbl_6_bss_50;                         /* 0x00050 size 0x4 player 2 lag power */
extern f32 lbl_6_bss_54;                         /* 0x00054 size 0x4 power meter speed */
extern f32 lbl_6_bss_58;                         /* 0x00058 size 0x4 player 2 lag power meter speed */
extern s8 lbl_6_bss_5C;                          /* 0x0005C size 0x1 */
extern s8 lbl_6_bss_5D;                          /* 0x0005D size 0x1 */
extern s8 lbl_6_bss_5E;                          /* 0x0005E size 0x1 */
extern s8 lbl_6_bss_5F;                          /* 0x0005F size 0x1 */
extern s8 lbl_6_bss_60;                          /* 0x00060 size 0x1 */
extern s8 lbl_6_bss_61;                          /* 0x00061 size 0x1 */
extern u8 lbl_6_bss_62;                          /* 0x00062 size 0x1 */
extern s16 lbl_6_bss_64;                         /* 0x00064 size 0x2 */
extern s16 lbl_6_bss_66;                         /* 0x00066 size 0x2 */
extern s16 lbl_6_bss_68;                         /* 0x00068 size 0x2 */
extern f32 lbl_6_bss_6C;                         /* 0x0006C size 0x4 */
extern f32 lbl_6_bss_70;                         /* 0x00070 size 0x4 */
extern f32 lbl_6_bss_74;                         /* 0x00074 size 0x4 */
extern f32 lbl_6_bss_78;                         /* 0x00078 size 0x4 */
extern s8 lbl_6_bss_7C;                          /* 0x0007C size 0x1 */
extern s8 lbl_6_bss_7D;                          /* 0x0007D size 0x1 */
extern u8 lbl_6_bss_7E;                          /* 0x0007E size 0x1 */
extern s8 lbl_6_bss_7F;                          /* 0x0007F size 0x1 */
extern s32 lbl_6_bss_80[16];                     /* 0x00080 size 0x40 */
extern struct BilliardsWall lbl_6_bss_C0[52];     /* 0x000C0 size 0x9C0 */
extern struct BilliardsPlayer lbl_6_bss_A80[4];   /* 0x00A80 size 0x20 */
extern struct BilliardsFrameBall lbl_6_bss_AA0[0x12C0];  /* 0x00AA0 size 0xE100 (300 frames x 16 balls?) */
extern struct BilliardsStats lbl_6_bss_EBA0[5][4]; /* 0x0EBA0 size 0x370 [game mode][player] */
extern struct BilliardsBall lbl_6_bss_EF10[16];  /* 0x0EF10 size 0x6C0 */
extern s8 lbl_6_bss_F5D0[4];                     /* 0x0F5D0 size 0x4 per player */
extern struct ControllerInfo *lbl_6_bss_F5D4;                      /* 0x0F5D4 size 0x4 */
extern PADStatus lbl_6_bss_F5D8;                 /* 0x0F5D8 size 0xC  the CPU player's pad input */
extern struct BilliardsF5E4 lbl_6_bss_F5E4;       /* 0x0F5E4 size 0x8 */
extern PADStatus lbl_6_bss_F5EC;                 /* 0x0F5EC size 0xC  replayed pad input (lbl_6_bss_F5D4 target) */
extern s8 lbl_6_bss_F5F8;                        /* 0x0F5F8 size 0x1 */
extern s32 lbl_6_bss_F5FC;                       /* 0x0F5FC size 0x4 */
extern u32 lbl_6_bss_F600;                       /* 0x0F600 size 0x4 */
extern struct BilliardsAim lbl_6_bss_F604;        /* 0x0F604 size 0x18 cue ball position at its first two contacts */
extern s16 lbl_6_bss_F61C;                       /* 0x0F61C size 0x2 frames Y has been held (fn_6_8554) */
extern s16 lbl_6_bss_F61E;                       /* 0x0F61E size 0x2 frames the d-pad has been held while aiming (fn_6_8554) */
extern s8 lbl_6_bss_F620[4];                     /* 0x0F620 size 0x4 kind of those contacts */
extern s8 lbl_6_bss_F624[4];                     /* 0x0F624 size 0x4 cushion/ball of those contacts */
extern struct BilliardsParticle lbl_6_bss_F628[0x40]; /* 0x0F628 size 0x900 */
extern struct BilliardsSoundReq lbl_6_bss_FF28[0x40]; /* 0x0FF28 size 0x400 delayed sound requests */
extern s16 lbl_6_bss_10328;                      /* 0x10328 size 0x2 frames until the crowd may react again */
extern Vec lbl_6_bss_1032C[16];                  /* 0x1032C size 0xC0 ball positions last frame (fn_6_F1CC) */
extern struct BilliardsHitLog lbl_6_bss_103EC[48]; /* 0x103EC size 0x480 */
extern s8 lbl_6_bss_1086C;                       /* 0x1086C size 0x1 */
extern s32 lbl_6_bss_10870[2];                   /* 0x10870 size 0x8 */

/* ---- billiards.c .rodata / .data used by other TUs ---- */
extern const struct BilliardsWallDef lbl_6_rodata_0[52];  /* 0x000 cushion segments */
extern const struct BilliardsPocket lbl_6_rodata_820[6];  /* 0x820 the six pockets */
extern Vec lbl_6_data_170;                      /* 0x170 */

/* ---- per-TU sections: prototypes of the functions each TU DEFINES that other TUs call.
   Functions you only CALL: declare them at the top of your own .c/.inc (same signature as the
   definition once it exists); the coordinator moves them here when unifying. ---- */

/* billiards.c (0x0-0x1508C) */
void fn_6_854(void);  /* reset the per-frame ball records */
void fn_6_CB4(void);  /* rack the balls */
s8 fn_6_12C10(s8 ball, s8 player);  /* nonzero: ball is a legal object ball for player */
BOOL fn_6_12CE0(s8 ball);  /* nonzero: ball is not the game ball (8 / last ball) */

/* billiards_1.c (0x1508C-0x19C50) */
void fn_6_1508C(s8 mode);  /* one frame of ball physics (mode 1 = real shot, 2 = struck ball not moved) */
void fn_6_18E44(s8 mode);  /* rolling, friction and the position step of every ball */

/* billiards_2.c (0x19C50-0x1CC80) */
void fn_6_19C50(struct Camera *camera, struct Ball *ball);  /* minigame camera callback */
s8 fn_6_1A9B8(void);  /* aiming view input; 1 = switched to the overhead view (callers sign-extend: s8) */
s8 fn_6_1AD14(void);  /* overhead view input; 1 = back to the aiming view */

/* billiards_3.c (0x1CC80-0x2A880) */
/* Depth-sorted draw of one ball (fn_6_1CC80 queues it, fn_6_29BE4 draws it). */
struct BilliardsBallNode
{
    struct OrdTblNode node;
    s32 modelId;  /* minigameGma model */
    Mtx mtx;      /* view from model */
};

/* billiards_4.c (0x2A880-0x2C670) */
void fn_6_2A880(int idx, int frame);  /* record ball idx's state of this frame (replay) */
void fn_6_2AEA0(void);  /* start the replay */
void fn_6_2B810(void);  /* one frame of the replay */
void fn_6_2C21C(void);  /* game over: rack positions and camera */
s8 fn_6_2C620(void);  /* the ball the player has to hit */

/* billiards_5.c (0x2C670-0x2DAD8) */
void fn_6_2D264(struct Ape *ape, int arg);  /* per-frame update of a ball's ape */

/* billiards_6.c (0x2DAD8-0x31870) */
void fn_6_2DAD8(void);  /* CPU player's pad input for this frame (lbl_6_bss_F5D8) */
void fn_6_305E8(void);  /* CPU ball in hand: choose the cue ball spot */

#endif
