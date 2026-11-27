/* Monkey Billiards: module entry, main state machine, ... (.text 0x0-0x1508C).
 * Original file name (OSPanic): mini_billiards.c */
#include "billiards.h"

/* ---- main_loop / DOL ---- */
u32 *OSGetStackPointer(void);
void g_set_minigame_specific_funcs(void (*tick)(void), void (*draw)(void), void *menu, void *camera);
void g_very_similar_to_puts(const char *);
void load_stage(int stageId);
void dest_all_events(void);
void g_something_with_iteratively_freeing_memory(void);
void SoundGroupLoad(int);
void fn_1_358E8(void);
s16 g_SoftStreamStart_with_some_defaults(int track);
void load_bmp_by_id(int id);
void g_load_minigame_gma_tpl(int idx);
void g_load_mal_files_from_disc(int chara, int lod, int mesh, int scene);
void event_init(int id);
void light_init(int stageId);
void enable_camera(int cameraId);
void camera_set_state(int state);
void fn_1_5FD20(void);
void set_camera_view_settings(int cameraId, float left, float top, float width, float height);
void fade_screen_to_color(s32 type, u32 color, int duration);
void g_fade_track_volume(int a, int b);
void g_reset_ball(struct Ball *ball);
extern s8 lbl_1_bss_243C;
extern s16 lbl_1_bss_1768;
extern s8 lbl_1_bss_176A;
extern float lbl_1_data_6DC4;
void debug_textdraw_set_pos(int x, int y);
int debug_textdraw_vsprintf_buf_1(char *fmt, ...);
void g_something_freeing_chara_heap_2(int chara, int lod, int mesh);
void g_something_freeing_chara_heap_4(int chara, int lod, int mesh);
void g_something_with_freeing_chara_heap_ape(struct Ape *ape);
void fn_1_A01C8(void);
void fn_1_E4DFC(s8 *charas, s8 *ranks, s8 id);
void fn_1_E67BC(int id);
void fn_1_E4708(s8 *charas, s8 *ranks);
void g_load_stage_for_menu_bg(s8 a, int b);
void fn_1_3061C(int a, int b);
void g_rumble_controller(int pad, int a, int b);
void call_SoundReqID_arg_0(s32 soundId);
double quat_to_axis_angle(Quat *q, Vec *axis);
extern s32 g_smth_with_sound;
extern s32 g_player_id_for_sound;
struct PauseMenuState
{
    s32 timer;
    u32 flags;
    s32 selection;
    s32 itemCount;
    s32 menuType;
    s8 padId;
    s8 playerId;
    s16 unk16;
    s8 screenshotState;
};
extern struct PauseMenuState g_related_to_pause_menu_input;
#ifdef __MWERKS__
u32 fn_80006E00(float x);  /* FPRF class after frsp: nonzero for inf, NaN and denormals */
#else
static u32 fn_80006E00(float x)
{
    if (x != x)
        return 3;
    if (x > 3.4028235e38f)
        return 2;
    if (x < -3.4028235e38f)
        return 6;
    if (x != 0.0f && x > -1.17549435e-38f && x < 1.17549435e-38f)
        return x > 0.0f ? 1 : 5;
    return 0;
}
#endif

/* ---- other billiards TUs / fragments ---- */
void fn_6_1CC80(void);
void fn_6_12854(void);
void fn_6_F0E4(void);
void fn_6_2A880(int idx, int arg1);
void fn_6_1435C(void);
void fn_6_2DAD8(void);
void fn_6_129B8(void);
void fn_6_129F8(void);
void fn_6_149AC(void);
void fn_6_1145C(s8 stat, s8 delta);
void fn_6_11EB0(void);
void fn_6_12968(void);
s8 fn_6_12C10(s8 ball, s8 player);
s8 fn_6_12D40(s8 player);
void fn_6_14C00(s16 msg);
void fn_6_4578(void);
void fn_6_4AC8(void);
void fn_6_5468(void);
void fn_6_5614(void);
void fn_6_6328(void);
void fn_6_66E4(void);
void fn_6_70A4(void);
void fn_6_7910(void);
void fn_6_7E3C(s8 respot);
void fn_6_8554(void);
void fn_6_A0BC(void);
void fn_6_A110(void);
void fn_6_ACD0(void);
void fn_6_B498(void);
void fn_6_E570(void);
void fn_6_E764(void);
void fn_6_F12C(s16 delay, s32 soundId);
void fn_6_F1CC(void);
void g_references_420_04(void);
void fn_6_1508C(s8 mode);
void fn_6_2A68C(void);
void fn_6_2AEA0(void);
void fn_6_2B810(void);

/* ---- .bss 0x0-0x10878 (declared in billiards.h) ---- */

s16 lbl_6_bss_0;                          /* 0x00000 size 0x2 */
s8 lbl_6_bss_2;                           /* 0x00002 size 0x1 */
s16 lbl_6_bss_4;                          /* 0x00004 size 0x2 */
s8 lbl_6_bss_6;                           /* 0x00006 size 0x1 */
s16 lbl_6_bss_8;                          /* 0x00008 size 0x2 */
s16 lbl_6_bss_A;                          /* 0x0000A size 0x2 */
s8 lbl_6_bss_C;                           /* 0x0000C size 0x1 */
s8 lbl_6_bss_D;                           /* 0x0000D size 0x1 */
s8 lbl_6_bss_E;                           /* 0x0000E size 0x1 */
s8 lbl_6_bss_F;                           /* 0x0000F size 0x1 */
s8 lbl_6_bss_10;                          /* 0x00010 size 0x1 */
s8 lbl_6_bss_11;                          /* 0x00011 size 0x1 */
s8 lbl_6_bss_12;                          /* 0x00012 size 0x1 */
s8 lbl_6_bss_13;                          /* 0x00013 size 0x1 */
s8 lbl_6_bss_14;                          /* 0x00014 size 0x1 */
s8 lbl_6_bss_15;                          /* 0x00015 size 0x1 */
s8 lbl_6_bss_16;                          /* 0x00016 size 0x1 */
s8 lbl_6_bss_17;                          /* 0x00017 size 0x1 */
s8 lbl_6_bss_18;                          /* 0x00018 size 0x1 */
s8 lbl_6_bss_19;                          /* 0x00019 size 0x1 */
u8 lbl_6_bss_1A;                          /* 0x0001A size 0x1 */
s8 lbl_6_bss_1B;                          /* 0x0001B size 0x1 */
u8 lbl_6_bss_1C;                          /* 0x0001C size 0x1 */
s8 lbl_6_bss_1D;                          /* 0x0001D size 0x1 */
s8 lbl_6_bss_1E;                          /* 0x0001E size 0x1 */
s32 lbl_6_bss_20;                         /* 0x00020 size 0x4 */
s16 lbl_6_bss_24;                         /* 0x00024 size 0x2 */
s16 lbl_6_bss_26;                         /* 0x00026 size 0x2 */
s8 lbl_6_bss_28;                          /* 0x00028 size 0x1 */
u8 lbl_6_bss_29;                          /* 0x00029 size 0x1 */
s8 lbl_6_bss_2A;                          /* 0x0002A size 0x1 */
s8 lbl_6_bss_2B;                          /* 0x0002B size 0x1 */
s8 lbl_6_bss_2C;                          /* 0x0002C size 0x1 */
s8 lbl_6_bss_2D;                          /* 0x0002D size 0x1 */
s32 lbl_6_bss_30;                         /* 0x00030 size 0x4 */
s32 lbl_6_bss_34;                         /* 0x00034 size 0x4 */
u8 lbl_6_bss_38;                          /* 0x00038 size 0x1 */
s32 lbl_6_bss_3C;                         /* 0x0003C size 0x4 */
s32 lbl_6_bss_40;                         /* 0x00040 size 0x4 */
s32 lbl_6_bss_44;                         /* 0x00044 size 0x4 */
s32 lbl_6_bss_48;                         /* 0x00048 size 0x4 */
f32 lbl_6_bss_4C;                         /* 0x0004C size 0x4 */
f32 lbl_6_bss_50;                         /* 0x00050 size 0x4 */
f32 lbl_6_bss_54;                         /* 0x00054 size 0x4 */
f32 lbl_6_bss_58;                         /* 0x00058 size 0x4 */
s8 lbl_6_bss_5C;                          /* 0x0005C size 0x1 */
s8 lbl_6_bss_5D;                          /* 0x0005D size 0x1 */
s8 lbl_6_bss_5E;                          /* 0x0005E size 0x1 */
s8 lbl_6_bss_5F;                          /* 0x0005F size 0x1 */
s8 lbl_6_bss_60;                          /* 0x00060 size 0x1 */
s8 lbl_6_bss_61;                          /* 0x00061 size 0x1 */
u8 lbl_6_bss_62;                          /* 0x00062 size 0x1 */
s16 lbl_6_bss_64;                         /* 0x00064 size 0x2 */
s16 lbl_6_bss_66;                         /* 0x00066 size 0x2 */
s16 lbl_6_bss_68;                         /* 0x00068 size 0x2 */
f32 lbl_6_bss_6C;                         /* 0x0006C size 0x4 */
f32 lbl_6_bss_70;                         /* 0x00070 size 0x4 */
f32 lbl_6_bss_74;                         /* 0x00074 size 0x4 */
f32 lbl_6_bss_78;                         /* 0x00078 size 0x4 */
s8 lbl_6_bss_7C;                          /* 0x0007C size 0x1 */
s8 lbl_6_bss_7D;                          /* 0x0007D size 0x1 */
u8 lbl_6_bss_7E;                          /* 0x0007E size 0x1 */
s8 lbl_6_bss_7F;                          /* 0x0007F size 0x1 */
s32 lbl_6_bss_80[16];                     /* 0x00080 size 0x40 */
struct BilliardsWall lbl_6_bss_C0[52];     /* 0x000C0 size 0x9C0 */
struct BilliardsPlayer lbl_6_bss_A80[4];   /* 0x00A80 size 0x20 */
struct BilliardsFrameBall lbl_6_bss_AA0[0x12C0];  /* 0x00AA0 size 0xE100 (300 frames x 16 balls?) */
struct BilliardsStats lbl_6_bss_EBA0[5][4]; /* 0x0EBA0 size 0x370 [game mode][player] */
struct BilliardsBall lbl_6_bss_EF10[16];  /* 0x0EF10 size 0x6C0 */
s8 lbl_6_bss_F5D0[4];                     /* 0x0F5D0 size 0x4 */
struct ControllerInfo *lbl_6_bss_F5D4;                      /* 0x0F5D4 size 0x4 */
PADStatus lbl_6_bss_F5D8;                   /* 0x0F5D8 size 0xC */
struct BilliardsF5E4 lbl_6_bss_F5E4;       /* 0x0F5E4 size 0x8 */
PADStatus lbl_6_bss_F5EC;                 /* 0x0F5EC size 0xC */
s8 lbl_6_bss_F5F8;                        /* 0x0F5F8 size 0x1 */
s32 lbl_6_bss_F5FC;                       /* 0x0F5FC size 0x4 */
u32 lbl_6_bss_F600;                       /* 0x0F600 size 0x4 */
struct BilliardsAim lbl_6_bss_F604;        /* 0x0F604 size 0x18 cue ball position at its first two contacts */
s16 lbl_6_bss_F61C;                       /* 0x0F61C size 0x2 */
s16 lbl_6_bss_F61E;                       /* 0x0F61E size 0x2 */
s8 lbl_6_bss_F620[4];                     /* 0x0F620 size 0x4 kind of those contacts */
s8 lbl_6_bss_F624[4];                     /* 0x0F624 size 0x4 cushion/ball of those contacts */
struct BilliardsParticle lbl_6_bss_F628[0x40]; /* 0x0F628 size 0x900 */
struct BilliardsSoundReq lbl_6_bss_FF28[0x40]; /* 0x0FF28 size 0x400 */
s16 lbl_6_bss_10328;                      /* 0x10328 size 0x2 */
Vec lbl_6_bss_1032C[16];                  /* 0x1032C size 0xC0 */
struct BilliardsHitLog lbl_6_bss_103EC[48]; /* 0x103EC size 0x480 */
s8 lbl_6_bss_1086C;                       /* 0x1086C size 0x1 */
s32 lbl_6_bss_10870[2];                   /* 0x10870 size 0x8 */

/* MWCC lays out .bss in order of first reference; this (unreferenced, dead-stripped) function
 * fixes that order before any code uses the variables. */
void billiards_pin_bss(void)
{
    void *p;

    p = &lbl_6_bss_0;
    p = &lbl_6_bss_2;
    p = &lbl_6_bss_4;
    p = &lbl_6_bss_6;
    p = &lbl_6_bss_8;
    p = &lbl_6_bss_A;
    p = &lbl_6_bss_C;
    p = &lbl_6_bss_D;
    p = &lbl_6_bss_E;
    p = &lbl_6_bss_F;
    p = &lbl_6_bss_10;
    p = &lbl_6_bss_11;
    p = &lbl_6_bss_12;
    p = &lbl_6_bss_13;
    p = &lbl_6_bss_14;
    p = &lbl_6_bss_15;
    p = &lbl_6_bss_16;
    p = &lbl_6_bss_17;
    p = &lbl_6_bss_18;
    p = &lbl_6_bss_19;
    p = &lbl_6_bss_1A;
    p = &lbl_6_bss_1B;
    p = &lbl_6_bss_1C;
    p = &lbl_6_bss_1D;
    p = &lbl_6_bss_1E;
    p = &lbl_6_bss_20;
    p = &lbl_6_bss_24;
    p = &lbl_6_bss_26;
    p = &lbl_6_bss_28;
    p = &lbl_6_bss_29;
    p = &lbl_6_bss_2A;
    p = &lbl_6_bss_2B;
    p = &lbl_6_bss_2C;
    p = &lbl_6_bss_2D;
    p = &lbl_6_bss_30;
    p = &lbl_6_bss_34;
    p = &lbl_6_bss_38;
    p = &lbl_6_bss_3C;
    p = &lbl_6_bss_40;
    p = &lbl_6_bss_44;
    p = &lbl_6_bss_48;
    p = &lbl_6_bss_4C;
    p = &lbl_6_bss_50;
    p = &lbl_6_bss_54;
    p = &lbl_6_bss_58;
    p = &lbl_6_bss_5C;
    p = &lbl_6_bss_5D;
    p = &lbl_6_bss_5E;
    p = &lbl_6_bss_5F;
    p = &lbl_6_bss_60;
    p = &lbl_6_bss_61;
    p = &lbl_6_bss_62;
    p = &lbl_6_bss_64;
    p = &lbl_6_bss_66;
    p = &lbl_6_bss_68;
    p = &lbl_6_bss_6C;
    p = &lbl_6_bss_70;
    p = &lbl_6_bss_74;
    p = &lbl_6_bss_78;
    p = &lbl_6_bss_7C;
    p = &lbl_6_bss_7D;
    p = &lbl_6_bss_7E;
    p = &lbl_6_bss_7F;
    p = &lbl_6_bss_80;
    p = &lbl_6_bss_C0;
    p = &lbl_6_bss_A80;
    p = &lbl_6_bss_AA0;
    p = &lbl_6_bss_EBA0;
    p = &lbl_6_bss_EF10;
    p = &lbl_6_bss_F5D0;
    p = &lbl_6_bss_F5D4;
    p = &lbl_6_bss_F5D8;
    p = &lbl_6_bss_F5E4;
    p = &lbl_6_bss_F5EC;
    p = &lbl_6_bss_F5F8;
    p = &lbl_6_bss_F5FC;
    p = &lbl_6_bss_F600;
    p = &lbl_6_bss_F604;
    p = &lbl_6_bss_F61C;
    p = &lbl_6_bss_F61E;
    p = &lbl_6_bss_F620;
    p = &lbl_6_bss_F624;
    p = &lbl_6_bss_F628;
    p = &lbl_6_bss_FF28;
    p = &lbl_6_bss_10328;
    p = &lbl_6_bss_1032C;
    p = &lbl_6_bss_103EC;
    p = &lbl_6_bss_1086C;
    p = &lbl_6_bss_10870;
}

/* ---- .rodata 0x0-0x8B0 ---- */

/* cushion segments of the table */
const struct BilliardsWallDef lbl_6_rodata_0[52] = {
    { { { -1.0f, 0.0f, -5.1538e-08f }, -10.66196f }, { { 5.1538e-08f, 0.0f, -1.0f }, 10.56042f }, 9.252148f, 0.5f },
    { { { -0.2290294f, 0.0f, 0.9734195f }, -1.306086f }, { { -0.9734195f, 0.0f, -0.2290294f }, 11.00126f }, 0.4528765f, 0.5f },
    { { { 1.0f, 0.0f, -1.03076e-07f }, 10.66196f }, { { 1.03076e-07f, 0.0f, 1.0f }, -10.56042f }, 9.252148f, 0.5f },
    { { { -0.573667f, 0.0f, 0.8190886f }, -22.17995f }, { { -0.8190886f, 0.0f, -0.573667f }, -9.358994f }, 0.8669975f, 0.5f },
    { { { 6.123234e-17f, 0.0f, 1.0f }, -21.68258f }, { { -1.0f, 0.0f, 6.123234e-17f }, 0.0f }, 8.648847f, 0.5f },
    { { { 0.8399355f, 0.0f, 0.5426863f }, 20.51966f }, { { -0.5426863f, 0.0f, 0.8399355f }, -10.95167f }, 0.7209526f, 0.5f },
    { { { 0.2290294f, 0.0f, 0.9734195f }, -1.306086f }, { { -0.9734195f, 0.0f, 0.2290294f }, -11.00126f }, 0.4528765f, 0.5f },
    { { { -0.8399352f, 0.0f, -0.5426868f }, -20.51966f }, { { 0.5426868f, 0.0f, -0.8399352f }, 10.95167f }, 0.7209528f, 0.5f },
    { { { -0.8399341f, 0.0f, 0.5426884f }, 20.51965f }, { { -0.5426884f, 0.0f, -0.8399341f }, 10.95167f }, 0.7209515f, 0.5f },
    { { { 0.573667f, 0.0f, 0.8190886f }, -22.17995f }, { { -0.8190886f, 0.0f, 0.573667f }, 9.358994f }, 0.8669975f, 0.5f },
    { { { 0.2290283f, 0.0f, -0.9734198f }, 1.306087f }, { { 0.9734198f, 0.0f, 0.2290283f }, -11.00126f }, 0.4528764f, 0.5f },
    { { { 0.8399352f, 0.0f, -0.5426868f }, -20.51966f }, { { 0.5426868f, 0.0f, 0.8399352f }, -10.95167f }, 0.7209528f, 0.5f },
    { { { 6.123234e-17f, 0.0f, -1.0f }, 21.68258f }, { { 1.0f, 0.0f, 6.123234e-17f }, 1.907349e-06f }, 8.648847f, 0.5f },
    { { { -1.0f, 0.0f, 2.06152e-07f }, 10.66195f }, { { -2.06152e-07f, 0.0f, -1.0f }, 10.56042f }, 9.252148f, 0.5f },
    { { { 0.5736652f, 0.0f, -0.8190899f }, 22.17995f }, { { 0.8190899f, 0.0f, 0.5736652f }, 9.358997f }, 0.8669969f, 0.5f },
    { { { -0.2290278f, 0.0f, -0.9734199f }, 1.306085f }, { { 0.9734199f, 0.0f, -0.2290278f }, 11.00126f }, 0.4528773f, 0.5f },
    { { { -0.5736675f, 0.0f, -0.8190883f }, 22.17995f }, { { 0.8190883f, 0.0f, -0.5736675f }, -9.358992f }, 0.8669968f, 0.5f },
    { { { 1.0f, 0.0f, -5.1538e-08f }, -10.66196f }, { { 5.1538e-08f, 0.0f, 1.0f }, -10.56042f }, 9.252148f, 0.5f },
    { { { -0.6233277f, 0.0f, -0.7819607f }, -21.0626f }, { { 0.7819607f, 0.0f, -0.6233277f }, -11.42146f }, 0.1004366f, 0.5f },
    { { { -1.83697e-16f, 0.0f, -1.0f }, -21.0f }, { { 1.0f, 0.0f, -1.83697e-16f }, -12.0f }, 0.5f, 0.5f },
    { { { 1.0f, 0.0f, -2.449294e-16f }, -22.25f }, { { 2.449294e-16f, 0.0f, 1.0f }, -12.5f }, 1.25f, 0.5f },
    { { { 6.123234e-17f, 0.0f, 1.0f }, -23.5f }, { { -1.0f, 0.0f, 6.123234e-17f }, -11.25f }, 1.25f, 0.5f },
    { { { -1.0f, 0.0f, 1.224647e-16f }, -23.25f }, { { -1.224647e-16f, 0.0f, -1.0f }, -1e+01f }, 0.25f, 0.5f },
    { { { -0.9778047f, 0.0f, -0.2095184f }, -22.83866f }, { { 0.2095184f, 0.0f, -0.9778047f }, -10.03457f }, 0.165003f, 0.5f },
    { { { -0.9815983f, 0.0f, 0.1909577f }, -1.351182f }, { { -0.1909577f, 0.0f, -0.9815983f }, -11.47105f }, 0.1516079f, 0.5f },
    { { { 6.123234e-17f, 0.0f, 1.0f }, -1.5f }, { { -1.0f, 0.0f, 6.123234e-17f }, -12.25f }, 0.75f, 0.5f },
    { { { 1.0f, 0.0f, 0.0f }, 0.0f }, { { 0.0f, 0.0f, 1.0f }, -13.0f }, 1.5f, 0.5f },
    { { { 6.123234e-17f, 0.0f, -1.0f }, 1.5f }, { { 1.0f, 0.0f, 6.123234e-17f }, -12.25f }, 0.75f, 0.5f },
    { { { -0.9815993f, 0.0f, -0.1909523f }, 1.351183f }, { { 0.1909523f, 0.0f, -0.9815993f }, -11.47105f }, 0.1516072f, 0.5f },
    { { { 0.9815983f, 0.0f, -0.1909577f }, 1.351182f }, { { 0.1909577f, 0.0f, 0.9815983f }, 11.47105f }, 0.1516079f, 0.5f },
    { { { 6.123234e-17f, 0.0f, -1.0f }, 1.5f }, { { 1.0f, 0.0f, 6.123234e-17f }, 12.25f }, 0.75f, 0.5f },
    { { { -1.0f, 0.0f, 1.224647e-16f }, 0.0f }, { { -1.224647e-16f, 0.0f, -1.0f }, 13.0f }, 1.5f, 0.5f },
    { { { 6.123234e-17f, 0.0f, 1.0f }, -1.5f }, { { -1.0f, 0.0f, 6.123234e-17f }, 12.25f }, 0.75f, 0.5f },
    { { { 0.9815983f, 0.0f, 0.1909577f }, -1.351182f }, { { -0.1909577f, 0.0f, 0.9815983f }, 11.47105f }, 0.1516079f, 0.5f },
    { { { 0.9778047f, 0.0f, -0.2095184f }, -22.83866f }, { { 0.2095184f, 0.0f, 0.9778047f }, 10.03457f }, 0.165003f, 0.5f },
    { { { 1.0f, 0.0f, -2.449294e-16f }, -23.25f }, { { 2.449294e-16f, 0.0f, 1.0f }, 1e+01f }, 0.25f, 0.5f },
    { { { 6.123234e-17f, 0.0f, 1.0f }, -23.5f }, { { -1.0f, 0.0f, 6.123234e-17f }, 11.25f }, 1.25f, 0.5f },
    { { { -1.0f, 0.0f, 1.224647e-16f }, -22.25f }, { { -1.224647e-16f, 0.0f, -1.0f }, 12.5f }, 1.25f, 0.5f },
    { { { -1.83697e-16f, 0.0f, -1.0f }, -21.0f }, { { 1.0f, 0.0f, -1.83697e-16f }, 12.0f }, 0.5f, 0.5f },
    { { { 0.6233277f, 0.0f, -0.7819607f }, -21.0626f }, { { 0.7819607f, 0.0f, 0.6233277f }, 11.42146f }, 0.1004366f, 0.5f },
    { { { 0.6233254f, 0.0f, 0.7819626f }, 21.0626f }, { { -0.7819626f, 0.0f, 0.6233254f }, 11.42146f }, 0.100437f, 0.5f },
    { { { 6.123234e-17f, 0.0f, 1.0f }, 21.0f }, { { -1.0f, 0.0f, 6.123234e-17f }, 12.0f }, 0.5f, 0.5f },
    { { { -1.0f, 0.0f, 3.814697e-07f }, 22.25f }, { { -3.814697e-07f, 0.0f, -1.0f }, 12.5f }, 1.25f, 0.5f },
    { { { -1.83697e-16f, 0.0f, -1.0f }, 23.5f }, { { 1.0f, 0.0f, -1.83697e-16f }, 11.25f }, 1.25f, 0.5f },
    { { { 1.0f, 0.0f, -2.449294e-16f }, 23.25f }, { { 2.449294e-16f, 0.0f, 1.0f }, 1e+01f }, 0.25f, 0.5f },
    { { { 0.9778053f, 0.0f, 0.2095157f }, 22.83866f }, { { -0.2095157f, 0.0f, 0.9778053f }, 10.03457f }, 0.1650029f, 0.5f },
    { { { -0.9778047f, 0.0f, 0.2095184f }, 22.83866f }, { { -0.2095184f, 0.0f, -0.9778047f }, -10.03457f }, 0.165003f, 0.5f },
    { { { -1.0f, 0.0f, 1.224647e-16f }, 23.25f }, { { -1.224647e-16f, 0.0f, -1.0f }, -9.999996f }, 0.25f, 0.5f },
    { { { -1.83697e-16f, 0.0f, -1.0f }, 23.5f }, { { 1.0f, 0.0f, -1.83697e-16f }, -11.25f }, 1.25f, 0.5f },
    { { { 1.0f, 0.0f, -3.814697e-07f }, 22.25f }, { { 3.814697e-07f, 0.0f, 1.0f }, -12.5f }, 1.25f, 0.5f },
    { { { 6.123234e-17f, 0.0f, 1.0f }, 21.0f }, { { -1.0f, 0.0f, 6.123234e-17f }, -12.0f }, 0.5f, 0.5f },
    { { { -0.62333f, 0.0f, 0.7819589f }, 21.0626f }, { { -0.7819589f, 0.0f, -0.62333f }, -11.42146f }, 0.1004362f, 0.5f },
};

/* the six pockets */
const struct BilliardsPocket lbl_6_rodata_820[6] = {
    { { 0.0f, 0.0f, -11.6813f }, 1.265159f, 0.0f, 1.0f },
    { { 0.0f, 0.0f, 11.6813f }, 1.265159f, 0.0f, -1.0f },
    { { -22.2417f, 0.0f, 11.1208f }, 1.1805075f, 0.70710677f, -0.70710677f },
    { { -22.2417f, 0.0f, -11.1208f }, 1.1805075f, 0.70710677f, 0.70710677f },
    { { 22.2417f, 0.0f, 11.1208f }, 1.1805075f, -0.70710677f, -0.70710677f },
    { { 22.2417f, 0.0f, -11.1208f }, 1.1805075f, -0.70710677f, 0.70710677f },
};

/* ---- .data 0x0-0x170 ---- */

/* unreferenced */
static u8 lbl_6_data_0[0x170] = {
    0xFE, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0xFE, 0x0D,
    0x0E, 0x0F, 0xFF, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
    0x0C, 0x0D, 0x0E, 0x0F, 0xFF, 0x00, 0x00, 0x00, 0x31, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x38, 0x00, 0xB4, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00,
    0x10, 0x00, 0x4C, 0x00, 0x00, 0x03, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00,
    0x38, 0x00, 0xB4, 0x00, 0x00, 0x0D, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x16, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x00, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x0D, 0x00, 0x00,
    0x18, 0x00, 0x00, 0x00, 0x00, 0x0E, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x00, 0x00,
};

Vec lbl_6_data_170 = { 0.0f, 0.0f, 0.0f };  /* 0x170 */

/* this TU */
static const u8 lbl_6_rodata_8B0[3] = { 1, 2, 3 };

void fn_6_11C(void);
void fn_6_854(void);
void fn_6_9E8(void);
void fn_6_CB4(void);
void fn_6_1CD0(void);
void fn_6_1F34(void);
void fn_6_1F78(void);

void _prolog(void)
{
    g_set_minigame_specific_funcs(fn_6_1F34, fn_6_1CC80, NULL, (void *)fn_6_19C50);
    fn_6_11C();
    sub_mode_request = 0xAE;
}

void _epilog(void)
{
    fn_6_12854();
}

void _unresolved(void)
{
    u32 i;
    u32 *sp;

    g_very_similar_to_puts("\nError: A called an unlinked function.\n");
    g_very_similar_to_puts("Address:      Back Chain    LR Save\n");
    i = 0;
    for (sp = OSGetStackPointer(); sp != NULL && (uptr)sp != 0xFFFFFFFF && i++ < 16; sp = (u32 *)(uptr)*sp)
        printf("0x%08x:   0x%08x    0x%08x\n", sp, sp[0], sp[1]);
    OSPanic("mini_billiards.c", 0xB3, "\n");
}

/* Module init: loads the stage, sounds, models and apes, sets up the cameras, copies the cushion
 * table, resets the balls and the game state. */
void fn_6_11C(void)
{
    int i;
    struct World *world;
    s8 *status;
    int n;

    load_stage(0xA0);
    for (i = 0; i < 16; i++)
        lbl_6_bss_80[i] = -1;
    dest_all_events();
    g_something_with_iteratively_freeing_memory();
    SoundGroupLoad(9);
    fn_1_358E8();
    g_SoftStreamStart_with_some_defaults(0x11);
    g_SoftStreamStart_with_some_defaults(0x12);
    g_SoftStreamStart_with_some_defaults(0x13);
    g_SoftStreamStart_with_some_defaults(0x14);
    load_bmp_by_id(8);
    g_load_minigame_gma_tpl(6);
    g_load_mal_files_from_disc(0, 2, 1, 0x11);
    g_load_mal_files_from_disc(1, 2, 1, 0x11);
    g_load_mal_files_from_disc(2, 2, 1, 0x11);
    g_load_mal_files_from_disc(3, 2, 1, 0x11);
    event_init(0x11);
    event_init(0x13);
    event_init(0x14);
    event_init(0xB);
    light_init(current_stage_id);
    world = world_infos;
    status = g_poolInfo.playerPool.statusList;
    for (n = 0; n < g_poolInfo.playerPool.count; n++, world++, status++)
    {
        if (*status == 2)
            world->state = 1;
    }
    enable_camera(0);
    enable_camera(1);
    camera_set_state(0);
    fn_1_5FD20();
    light_init(current_stage_id);
    for (i = 0; i < 4; i++)
        set_camera_view_settings(i, 0.0f, 0.0f, 1.0f, 1.0f);
    fade_screen_to_color(0x100, 0, 0x3C);
    sub_mode_request = 0xAE;
    g_fade_track_volume(9, 0);
    lbl_1_bss_243C = 0;
    event_init(0x10);
    enable_camera(0);
    enable_camera(1);
    enable_camera(2);
    camera_set_state(0x41);
    g_current_camera[1].mode = 0x42;
    g_current_camera[1].sub28.view.aspect = 1.3333334f;
    lbl_1_bss_1768 = 0x1800;
    lbl_6_bss_70 = math_tan(lbl_1_bss_1768 >> 1);
    lbl_6_bss_64 = -0x4000;
    lbl_6_bss_66 = 0;
    lbl_6_bss_68 = 0;
    lbl_6_bss_6C = modeCtrl.wideMode ? 79.0f : 94.0f;
    lbl_6_data_170.x = 0.0f;
    lbl_6_data_170.y = 0.0f;
    lbl_6_data_170.z = 0.0f;
    lbl_6_bss_5D = 0;
    lbl_6_bss_5E = 0;
    g_current_camera[0].unk26 = 10;
    g_current_camera[0].flags |= 0x10;
    g_current_camera[1].unk26 = 10;
    g_current_camera[1].flags |= 0x10;
    g_current_camera[2].unk26 = 10;
    g_current_camera[2].flags |= 0x10;
    lbl_6_bss_20 = 10;
    for (i = 0; i < 52; i++)
    {
        lbl_6_bss_C0[i].planes[0].n.x = lbl_6_rodata_0[i].face.n.x;
        lbl_6_bss_C0[i].planes[0].n.y = lbl_6_rodata_0[i].face.n.y;
        lbl_6_bss_C0[i].planes[0].n.z = lbl_6_rodata_0[i].face.n.z;
        lbl_6_bss_C0[i].planes[0].d = lbl_6_rodata_0[i].face.d;
        lbl_6_bss_C0[i].planes[1].n.x = 0.0f;
        lbl_6_bss_C0[i].planes[1].n.y = 1.0f;
        lbl_6_bss_C0[i].planes[1].n.z = 0.0f;
        lbl_6_bss_C0[i].planes[1].d = 0.5f;
        lbl_6_bss_C0[i].planes[2].n.x = lbl_6_rodata_0[i].side.n.x;
        lbl_6_bss_C0[i].planes[2].n.y = lbl_6_rodata_0[i].side.n.y;
        lbl_6_bss_C0[i].planes[2].n.z = lbl_6_rodata_0[i].side.n.z;
        lbl_6_bss_C0[i].planes[2].d = lbl_6_rodata_0[i].side.d;
    }
    for (i = 0; i < 4; i++)
    {
        g_reset_ball(&balls[i]);
        balls[i].flags = 0;
    }
    fn_6_CB4();
    lbl_6_bss_7C = 0;
    fn_6_854();
    fn_6_9E8();
    lbl_6_bss_13 = 0;
    lbl_6_bss_30 = 0;
    lbl_6_bss_E = lbl_6_bss_D;
    if ((dip_switches & 1) && (pad_status_groups[0].unk0[0].button & 0x10))
        lbl_6_bss_D = 1;
    else
        lbl_6_bss_D = 0;
    lbl_6_bss_F = 1;
    lbl_6_bss_10 = 1;
    for (i = 0; i < 4; i++)
    {
        lbl_6_bss_A80[i].playerId = i;
        lbl_6_bss_A80[i].unk3 = 0;
        lbl_6_bss_A80[i].unk6 = 0;
        lbl_6_bss_A80[i].unk4 = 1;
        lbl_6_bss_A80[i].unk5 = 0;
    }
    lbl_6_bss_15 = 0;
    lbl_1_bss_176A = 0;
    lbl_6_bss_14 = 0;
    lbl_6_bss_6 = 0;
    lbl_6_bss_16 = 0;
    lbl_6_bss_18 = 0;
    lbl_6_bss_19 = 0;
    lbl_6_bss_1A = 0;
    lbl_6_bss_34 = 0;
    lbl_6_bss_C = 0;
    lbl_6_bss_1E = 0;
    lbl_6_bss_7F = 4;
    fn_6_F0E4();
}

/* Resets the per-frame ball records and re-initialises the first lbl_6_bss_20 of them. */
void fn_6_854(void)
{
    int i;

    for (i = 0; i < 0x12C0; i++)
    {
        lbl_6_bss_AA0[i].unk0_0 = 0;
        lbl_6_bss_AA0[i].unk8_4 = 0;
        lbl_6_bss_AA0[i].unk8_11 = 0;
        lbl_6_bss_AA0[i].unk8_18 = 0;
        lbl_6_bss_AA0[i].unk0_29 = 0;
        lbl_6_bss_AA0[i].unk4_11 = 15;
        lbl_6_bss_AA0[i].unk0_17 = 0;
        lbl_6_bss_AA0[i].unk8_0 = 15;
        lbl_6_bss_AA0[i].unk4_0 = 0;
    }
    for (i = 0; i < lbl_6_bss_20; i++)
        fn_6_2A880(i, 0);
    lbl_6_bss_0 = 0;
}

/* Resets the first two lbl_6_bss_EBA0 records of each of the 5 groups. */
void fn_6_9E8(void)
{
    int i;
    int j;

    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 2; j++)
        {
            lbl_6_bss_EBA0[i][j].unk0 = -1;
            lbl_6_bss_EBA0[i][j].unk1 = 0;
            lbl_6_bss_EBA0[i][j].unk8 = 0;
            lbl_6_bss_EBA0[i][j].aces = 0;
            lbl_6_bss_EBA0[i][j].runOuts = 0;
            lbl_6_bss_EBA0[i][j].fouls = 0;
            lbl_6_bss_EBA0[i][j].chng = 0;
            lbl_6_bss_EBA0[i][j].breakAces = 0;
            lbl_6_bss_EBA0[i][j].breakRuns = 0;
            lbl_6_bss_EBA0[i][j].combos = 0;
            lbl_6_bss_EBA0[i][j].cannons = 0;
            lbl_6_bss_EBA0[i][j].kisses = 0;
            lbl_6_bss_EBA0[i][j].unk2 = 0;
            lbl_6_bss_EBA0[i][j].unk4 = 0;
            lbl_6_bss_EBA0[i][j].unk3 = 0;
            lbl_6_bss_EBA0[i][j].drops = 0;
            lbl_6_bss_EBA0[i][j].shots = 0;
            lbl_6_bss_EBA0[i][j].wins = 0;
            lbl_6_bss_EBA0[i][j].twoDas = 0;
            lbl_6_bss_EBA0[i][j].twoDtm = 0;
            lbl_6_bss_EBA0[i][j].unk28 = 0;
        }
    }
}

#define RANDF() ((f32)rand() / 32767.0f)

/* Racks the balls: random non-overlapping start positions, cue ball at the head spot, the object
 * balls in a diamond (9-ball, lbl_6_bss_20 == 10) or triangle (15 balls) at the foot spot, with a
 * little jitter, then shuffles the rack order according to the game rules (lbl_6_bss_C). */
void fn_6_CB4(void)
{
    Vec axis = { 1.0f, 1.0f, 1.0f };
    int i;
    int j;
    s8 overlap;
    struct BilliardsBall tmp2;
    int b;
    struct BilliardsBall tmp;

    for (i = 0; i < lbl_6_bss_20; i++)
    {
        lbl_6_bss_EF10[i].flags = 1;
        lbl_6_bss_EF10[i].unkC = 0.0f;
        lbl_6_bss_EF10[i].unk10 = 0.0f;
        lbl_6_bss_EF10[i].unk2 = 0;
        lbl_6_bss_EF10[i].lastHitType = -1;
        lbl_6_bss_EF10[i].lastHitId = -1;
        lbl_6_bss_EF10[i].lastBallHit = -1;
        lbl_6_bss_EF10[i].pocketed = 0;
        do
        {
            overlap = 0;
            lbl_6_bss_EF10[i].pos.x = 2.0f * (21.74168f * RANDF()) - 22.24168f - 0.5f;
            lbl_6_bss_EF10[i].pos.y = 0.5f;
            lbl_6_bss_EF10[i].pos.z = 2.0f * (10.62084f * RANDF()) - 11.12084f - 0.5f;
            for (j = 0; j < i; j++)
            {
                if (mathutil_sum_of_sq_2(lbl_6_bss_EF10[i].pos.x - lbl_6_bss_EF10[j].pos.x,
                                         lbl_6_bss_EF10[i].pos.z - lbl_6_bss_EF10[j].pos.z) < 1.0f)
                {
                    overlap = 1;
                    break;
                }
            }
        } while (overlap == 1);
        lbl_6_bss_EF10[i].unk20.x = lbl_6_bss_EF10[i].pos.x;
        lbl_6_bss_EF10[i].unk20.y = lbl_6_bss_EF10[i].pos.y;
        lbl_6_bss_EF10[i].unk20.z = lbl_6_bss_EF10[i].pos.z;
        lbl_6_bss_EF10[i].unk38.x = lbl_6_bss_EF10[i].unk38.y = lbl_6_bss_EF10[i].unk38.z = 0.0f;
        lbl_6_bss_EF10[i].unk8 = lbl_6_bss_EF10[i].unk7 = 2;
        quat_from_axis_angle(&lbl_6_bss_EF10[i].orient, &axis, 0);
        quat_from_axis_angle(&lbl_6_bss_EF10[i].rot, &axis, 0);
    }
    lbl_6_bss_EF10[0].unk38.x = 0.02f;
    lbl_6_bss_EF10[0].unk38.z = 0.0f;
    quat_from_axis_angle(&lbl_6_bss_EF10[0].rot, &axis, 0);
    lbl_6_bss_EF10[0].pos.x = -11.1209f;
    lbl_6_bss_EF10[0].pos.z = 0.0f;
    lbl_6_bss_EF10[1].pos.x = 22.2417 - 11.1208f + 0.02f * RANDF() - 0.01f;
    lbl_6_bss_EF10[1].pos.z = 0.02f * RANDF() - 0.01f;
    if (lbl_6_bss_20 == 10)
    {
        lbl_6_bss_EF10[7].pos.z = 0.505f + lbl_6_bss_EF10[1].pos.z;
        lbl_6_bss_EF10[7].pos.x = 0.87468565f + lbl_6_bss_EF10[1].pos.x;
        lbl_6_bss_EF10[5].pos.z = lbl_6_bss_EF10[1].pos.z - 0.505f;
        lbl_6_bss_EF10[5].pos.x = 0.87468565f + lbl_6_bss_EF10[1].pos.x;
        lbl_6_bss_EF10[4].pos.z = 0.505f + lbl_6_bss_EF10[7].pos.z;
        lbl_6_bss_EF10[4].pos.x = 0.87468565f + lbl_6_bss_EF10[7].pos.x;
        lbl_6_bss_EF10[9].pos.z = lbl_6_bss_EF10[7].pos.z - 0.505f;
        lbl_6_bss_EF10[9].pos.x = 0.87468565f + lbl_6_bss_EF10[7].pos.x;
        lbl_6_bss_EF10[2].pos.z = lbl_6_bss_EF10[5].pos.z - 0.505f;
        lbl_6_bss_EF10[2].pos.x = 0.87468565f + lbl_6_bss_EF10[5].pos.x;
        lbl_6_bss_EF10[8].pos.z = lbl_6_bss_EF10[4].pos.z - 0.505f;
        lbl_6_bss_EF10[8].pos.x = 0.87468565f + lbl_6_bss_EF10[4].pos.x;
        lbl_6_bss_EF10[6].pos.z = lbl_6_bss_EF10[9].pos.z - 0.505f;
        lbl_6_bss_EF10[6].pos.x = 0.87468565f + lbl_6_bss_EF10[9].pos.x;
        lbl_6_bss_EF10[3].pos.z = lbl_6_bss_EF10[8].pos.z - 0.505f;
        lbl_6_bss_EF10[3].pos.x = 0.87468565f + lbl_6_bss_EF10[8].pos.x;
    }
    else
    {
        lbl_6_bss_EF10[14].pos.z = 0.505f + lbl_6_bss_EF10[1].pos.z;
        lbl_6_bss_EF10[14].pos.x = 0.87468565f + lbl_6_bss_EF10[1].pos.x;
        lbl_6_bss_EF10[15].pos.z = lbl_6_bss_EF10[1].pos.z - 0.505f;
        lbl_6_bss_EF10[15].pos.x = 0.87468565f + lbl_6_bss_EF10[1].pos.x;
        lbl_6_bss_EF10[4].pos.z = 0.505f + lbl_6_bss_EF10[14].pos.z;
        lbl_6_bss_EF10[4].pos.x = 0.87468565f + lbl_6_bss_EF10[14].pos.x;
        lbl_6_bss_EF10[8].pos.z = lbl_6_bss_EF10[14].pos.z - 0.505f;
        lbl_6_bss_EF10[8].pos.x = 0.87468565f + lbl_6_bss_EF10[14].pos.x;
        lbl_6_bss_EF10[5].pos.z = lbl_6_bss_EF10[15].pos.z - 0.505f;
        lbl_6_bss_EF10[5].pos.x = 0.87468565f + lbl_6_bss_EF10[15].pos.x;
        lbl_6_bss_EF10[13].pos.z = 0.505f + lbl_6_bss_EF10[4].pos.z;
        lbl_6_bss_EF10[13].pos.x = 0.87468565f + lbl_6_bss_EF10[4].pos.x;
        lbl_6_bss_EF10[6].pos.z = lbl_6_bss_EF10[4].pos.z - 0.505f;
        lbl_6_bss_EF10[6].pos.x = 0.87468565f + lbl_6_bss_EF10[4].pos.x;
        lbl_6_bss_EF10[12].pos.z = lbl_6_bss_EF10[8].pos.z - 0.505f;
        lbl_6_bss_EF10[12].pos.x = 0.87468565f + lbl_6_bss_EF10[8].pos.x;
        lbl_6_bss_EF10[11].pos.z = lbl_6_bss_EF10[5].pos.z - 0.505f;
        lbl_6_bss_EF10[11].pos.x = 0.87468565f + lbl_6_bss_EF10[5].pos.x;
        lbl_6_bss_EF10[3].pos.z = 0.505f + lbl_6_bss_EF10[13].pos.z;
        lbl_6_bss_EF10[3].pos.x = 0.87468565f + lbl_6_bss_EF10[13].pos.x;
        lbl_6_bss_EF10[10].pos.z = lbl_6_bss_EF10[13].pos.z - 0.505f;
        lbl_6_bss_EF10[10].pos.x = 0.87468565f + lbl_6_bss_EF10[13].pos.x;
        lbl_6_bss_EF10[7].pos.z = lbl_6_bss_EF10[6].pos.z - 0.505f;
        lbl_6_bss_EF10[7].pos.x = 0.87468565f + lbl_6_bss_EF10[6].pos.x;
        lbl_6_bss_EF10[9].pos.z = lbl_6_bss_EF10[12].pos.z - 0.505f;
        lbl_6_bss_EF10[9].pos.x = 0.87468565f + lbl_6_bss_EF10[12].pos.x;
        lbl_6_bss_EF10[2].pos.z = lbl_6_bss_EF10[11].pos.z - 0.505f;
        lbl_6_bss_EF10[2].pos.x = 0.87468565f + lbl_6_bss_EF10[11].pos.x;
        if (lbl_6_bss_C == 2)
        {
            tmp2 = lbl_6_bss_EF10[15];
            lbl_6_bss_EF10[15] = lbl_6_bss_EF10[8];
            lbl_6_bss_EF10[8] = tmp2;
        }
    }
    for (i = 1; i < lbl_6_bss_20; i++)
    {
        lbl_6_bss_EF10[i].pos.x += 0.1f * (RANDF() - 0.5f);
        lbl_6_bss_EF10[i].pos.z += 0.1f * (RANDF() - 0.5f);
    }
    fn_6_1435C();
    for (i = 0; i < lbl_6_bss_20; i++)
    {
        lbl_6_bss_EF10[i].unk20.x = lbl_6_bss_EF10[i].pos.x - lbl_6_bss_EF10[i].unk38.x;
        lbl_6_bss_EF10[i].unk20.y = lbl_6_bss_EF10[i].pos.y - lbl_6_bss_EF10[i].unk38.y;
        lbl_6_bss_EF10[i].unk20.z = lbl_6_bss_EF10[i].pos.z - lbl_6_bss_EF10[i].unk38.z;
    }
    lbl_6_bss_3C = 0;
    lbl_6_bss_44 = 0;
    for (i = 0; i < 100; i++)
    {
        do
        {
            if (lbl_6_bss_C == 3)
            {
                do
                {
                    j = (rand() & 0x7FFF) % 14 + 2;
                    b = (rand() & 0x7FFF) % 14 + 2;
                } while (j == 8 || b == 8 || j / 8 != b / 8);
            }
            else if (lbl_6_bss_C == 2)
            {
                j = (rand() & 0x7FFF) % 11 + 4;
                b = (rand() & 0x7FFF) % 11 + 4;
            }
            else if (lbl_6_bss_C == 1)
            {
                j = (rand() & 3) * 2 + 2;
                b = (rand() & 3) * 2 + 2;
            }
            else
            {
                j = (rand() & 0x7FFF) % 7 + 2;
                b = (rand() & 0x7FFF) % 7 + 2;
            }
        } while (j == b);
        tmp = lbl_6_bss_EF10[j];
        lbl_6_bss_EF10[j] = lbl_6_bss_EF10[b];
        lbl_6_bss_EF10[b] = tmp;
    }
    for (i = 0; i < lbl_6_bss_7F; i++)
        lbl_6_bss_A80[i].unk5 = 0;
    lbl_6_bss_24 = 0;
    lbl_6_bss_26 = 0;
    lbl_6_bss_5C = 1;
    lbl_6_bss_2C = 0;
    lbl_6_bss_2D = 0;
    lbl_6_bss_5F = -1;
    lbl_6_bss_60 = 0;
    fn_6_1CD0();
    if (lbl_6_bss_C == 3 && lbl_6_bss_D != 0x18 && lbl_6_bss_D != 0x19)
    {
        lbl_6_bss_2B = 1;
        lbl_6_bss_F5D0[0] = lbl_6_bss_F5D0[1] = 0;
    }
}

/* Picks this frame's input for the current player: the CPU pad (lbl_6_bss_F5D8, fn_6_2DAD8),
 * the replayed input in lbl_6_bss_F5E4, or the player's real pad. */
void fn_6_1CD0(void)
{
    if (lbl_6_bss_A80[lbl_1_bss_176A].unk3 != 0)
    {
        if (lbl_6_bss_D == 0x1B)
        {
            lbl_6_bss_F5D4 = &pad_status_groups[player_pad_map[0]];
            return;
        }
        fn_6_2DAD8();
        lbl_6_bss_F5D4 = (struct ControllerInfo *)&lbl_6_bss_F5D8;
        return;
    }
    if (lbl_6_bss_F5E4.unk0 != 0)
    {
        if (lbl_6_bss_F5E4.unk4 > 0)
            lbl_6_bss_F5E4.unk4--;
        else if (lbl_6_bss_F5E4.unk4 < 0)
            lbl_6_bss_F5E4.unk4++;
    }
    if (lbl_6_bss_F5E4.unk0 != 0 && lbl_6_bss_F5E4.unk1 != 0)
    {
        lbl_6_bss_F5D4 = (struct ControllerInfo *)&lbl_6_bss_F5EC;
        if (!(pad_status_groups[player_pad_map[lbl_1_bss_176A]].unk0[0].button & PAD_BUTTON_A))
            lbl_6_bss_F = 0;
        if (lbl_6_bss_F5E4.unk4 == 0
            && (pad_status_groups[player_pad_map[lbl_1_bss_176A]].unk0[0].button & PAD_BUTTON_A)
            && lbl_6_bss_F == 0)
        {
            lbl_6_bss_F = 3;
            lbl_6_bss_F5E4.unk4 = -10;
            lbl_6_bss_F5E4.unk1 = 0;
            lbl_6_bss_F5D4 = &pad_status_groups[player_pad_map[lbl_1_bss_176A]];
        }
    }
    else
        lbl_6_bss_F5D4 = &pad_status_groups[player_pad_map[lbl_1_bss_176A]];
}

/* Main tick (minigame tick callback). */
void fn_6_1F34(void)
{
    fn_6_129B8();
    fn_6_1F78();
    if (!(g_some_other_flags & 0xA))
        fn_6_149AC();
    fn_6_129F8();
}

/* Main per-frame update: debug keys, the input source, the per-state handlers (lbl_6_bss_D),
 * the break/lag result, and the end-of-shot logic once every ball has stopped. */
void fn_6_1F78(void)
{
    int i;
    s8 pocketed;
    float energy;
    float spin;
    float e;
    Vec axis;
    s8 charas[5];
    s8 ranks[5];

    if (lbl_6_bss_D != 0x1B)
        lbl_6_bss_34++;
    if (lbl_6_bss_F5F8 != 0)
    {
        debug_textdraw_set_pos(0x2C, 0x23);
        debug_textdraw_vsprintf_buf_1("mode:%d", lbl_6_bss_D);
        debug_textdraw_set_pos(0x2C, 0x24);
        debug_textdraw_vsprintf_buf_1("time:%d", lbl_6_bss_30);
    }
    if (g_some_other_flags & 0xA)
        return;

    lbl_6_bss_29 = 0;
    if (lbl_6_bss_18 > 0)
        lbl_6_bss_18--;
    else if (lbl_6_bss_18 < 0)
        lbl_6_bss_18++;

    /* debug: toggle the mode/time display */
    if ((dip_switches & 2) && (pad_status_groups[1].unk0[0].button & PAD_TRIGGER_Z)
        && (pad_status_groups[0].unk0[2].button & PAD_BUTTON_RIGHT))
        lbl_6_bss_F5F8 = 1 - lbl_6_bss_F5F8;
    /* debug: stop every ball */
    if ((dip_switches & 1) && (pad_status_groups[0].unk0[0].button & PAD_BUTTON_UP)
        && (pad_status_groups[1].unk0[0].button & PAD_BUTTON_DOWN))
    {
        for (i = 0; i < lbl_6_bss_20; i++)
        {
            lbl_6_bss_EF10[i].unk20.x = lbl_6_bss_EF10[i].pos.x;
            lbl_6_bss_EF10[i].unk20.y = lbl_6_bss_EF10[i].pos.y;
            lbl_6_bss_EF10[i].unk20.z = lbl_6_bss_EF10[i].pos.z;
            lbl_6_bss_EF10[i].unk38.x = 0.0f;
            lbl_6_bss_EF10[i].unk38.y = 0.0f;
            lbl_6_bss_EF10[i].unk38.z = 0.0f;
            lbl_6_bss_EF10[i].rot.x = 0.0f;
            lbl_6_bss_EF10[i].rot.y = 0.0f;
            lbl_6_bss_EF10[i].rot.z = 0.0f;
            lbl_6_bss_EF10[i].rot.w = 1.0f;
        }
    }
    /* debug: jump to state 0x18 */
    if ((dip_switches & 1) && (pad_status_groups[1].unk0[0].button & PAD_TRIGGER_Z)
        && (pad_status_groups[0].unk0[2].button & PAD_TRIGGER_L))
    {
        lbl_6_bss_E = lbl_6_bss_D;
        lbl_6_bss_30 = 0;
        fade_screen_to_color(0x100, 0xFFFFFF, 4);
        lbl_6_bss_13 = 0;
        lbl_6_bss_D = 0x18;
        cameras[0].eye.x = 2.0f * lbl_6_bss_EF10[9].pos.x;
        cameras[0].eye.y = 10.0f;
        cameras[0].eye.z = 2.0f * lbl_6_bss_EF10[9].pos.z;
        fn_6_2AEA0();
        lbl_6_bss_2 = 99;
    }
    /* debug: take the 8/9 ball off the table */
    if ((dip_switches & 1) && (pad_status_groups[1].unk0[0].button & PAD_TRIGGER_Z)
        && (pad_status_groups[0].unk0[2].button & PAD_TRIGGER_Z))
    {
        if (lbl_6_bss_C == 3)
            lbl_6_bss_EF10[8].flags = 0;
        else
            lbl_6_bss_EF10[9].flags = 0;
    }
    /* debug: pocket the object balls */
    if ((dip_switches & 1) && lbl_6_bss_D == 0x15 && (pad_status_groups[1].unk0[0].button & PAD_TRIGGER_Z)
        && (pad_status_groups[0].unk0[2].button & PAD_BUTTON_DOWN))
    {
        lbl_6_bss_11 = lbl_6_bss_5D;
        if (lbl_6_bss_EF10[1].flags == 1)
        {
            lbl_6_bss_EF10[1].flags = 0;
            lbl_6_bss_EF10[1].pocketed = 1;
            lbl_6_bss_38 += 1;
        }
        if (lbl_6_bss_EF10[2].flags == 1)
        {
            lbl_6_bss_EF10[2].flags = 0;
            lbl_6_bss_EF10[2].pocketed = 1;
            lbl_6_bss_38 += 2;
        }
        if (lbl_6_bss_EF10[3].flags == 1)
        {
            lbl_6_bss_EF10[3].flags = 0;
            lbl_6_bss_EF10[3].pocketed = 1;
            lbl_6_bss_38 += 3;
        }
        if (lbl_6_bss_EF10[4].flags == 1)
        {
            lbl_6_bss_EF10[4].flags = 0;
            lbl_6_bss_EF10[4].pocketed = 1;
            lbl_6_bss_38 += 4;
        }
        if (lbl_6_bss_EF10[5].flags == 1)
        {
            lbl_6_bss_EF10[5].flags = 0;
            lbl_6_bss_EF10[5].pocketed = 1;
            lbl_6_bss_38 += 5;
        }
        if (lbl_6_bss_EF10[6].flags == 1)
        {
            lbl_6_bss_EF10[6].flags = 0;
            lbl_6_bss_EF10[6].pocketed = 1;
            lbl_6_bss_38 += 6;
        }
        if (lbl_6_bss_EF10[7].flags == 1)
        {
            lbl_6_bss_EF10[7].flags = 0;
            lbl_6_bss_EF10[7].pocketed = 1;
            lbl_6_bss_38 += 7;
        }
        if (lbl_6_bss_C != 3 && lbl_6_bss_EF10[8].flags == 1)
        {
            lbl_6_bss_EF10[8].flags = 0;
            lbl_6_bss_EF10[8].pocketed = 1;
            lbl_6_bss_38 += 8;
        }
        if (lbl_6_bss_C == 3)
            lbl_6_bss_2B = 0;
        if (lbl_6_bss_C == 3 || lbl_6_bss_C == 2)
        {
            if (lbl_6_bss_EF10[9].flags == 1)
            {
                lbl_6_bss_EF10[9].flags = 0;
                lbl_6_bss_EF10[9].pocketed = 1;
                lbl_6_bss_38 += 9;
            }
            if (lbl_6_bss_EF10[10].flags == 1)
            {
                lbl_6_bss_EF10[10].flags = 0;
                lbl_6_bss_EF10[10].pocketed = 1;
                lbl_6_bss_38 += 10;
            }
            if (lbl_6_bss_EF10[11].flags == 1)
            {
                lbl_6_bss_EF10[11].flags = 0;
                lbl_6_bss_EF10[11].pocketed = 1;
                lbl_6_bss_38 += 11;
            }
            if (lbl_6_bss_EF10[12].flags == 1)
            {
                lbl_6_bss_EF10[12].flags = 0;
                lbl_6_bss_EF10[12].pocketed = 1;
                lbl_6_bss_38 += 12;
            }
            if (lbl_6_bss_EF10[13].flags == 1)
            {
                lbl_6_bss_EF10[13].flags = 0;
                lbl_6_bss_EF10[13].pocketed = 1;
                lbl_6_bss_38 += 13;
            }
            if (lbl_6_bss_EF10[14].flags == 1)
            {
                lbl_6_bss_EF10[14].flags = 0;
                lbl_6_bss_EF10[14].pocketed = 1;
                lbl_6_bss_38 += 14;
            }
            if (lbl_6_bss_EF10[15].flags == 1)
            {
                lbl_6_bss_EF10[15].flags = 0;
                lbl_6_bss_EF10[15].pocketed = 1;
                lbl_6_bss_38 += 15;
            }
        }
    }
    /* debug: take the cue ball off the table */
    if ((dip_switches & 1) && lbl_6_bss_D == 0x15 && (pad_status_groups[1].unk0[0].button & PAD_TRIGGER_Z)
        && (pad_status_groups[0].unk0[2].button & PAD_TRIGGER_R))
        lbl_6_bss_EF10[0].flags = 0;
    /* debug: quit to the results */
    if ((dip_switches & 1) && (pad_status_groups[1].unk0[0].button & PAD_BUTTON_B)
        && (pad_status_groups[0].unk0[2].button & PAD_TRIGGER_Z) && lbl_6_bss_D != 0x1B)
    {
        for (i = 0; i < 4; i++)
        {
            g_something_freeing_chara_heap_2(i, 0, 0);
            g_something_freeing_chara_heap_2(i, 1, 0);
            g_something_freeing_chara_heap_2(i, 2, 0);
        }
        for (i = 0; i < 16; i++)
        {
            if (lbl_6_bss_EF10[i].unk68 != NULL)
            {
                g_something_with_freeing_chara_heap_ape(lbl_6_bss_EF10[i].unk68);
                lbl_6_bss_EF10[i].unk68 = NULL;
            }
        }
        fn_1_A01C8();
        g_something_freeing_chara_heap_4(0, 2, 1);
        g_something_freeing_chara_heap_4(1, 2, 1);
        g_something_freeing_chara_heap_4(2, 2, 1);
        g_something_freeing_chara_heap_4(3, 2, 1);
        for (i = 0; i < lbl_6_bss_20; i++)
            lbl_6_bss_EF10[i].flags = 0;
        event_init(0xE);
        camera_set_state(0x46);
        lbl_1_data_6DC4 = 0.1f;
        if (pad_status_groups[1].unk0[0].button & PAD_BUTTON_A)
        {
            charas[4] = lbl_6_bss_A80[0].unk2;
            charas[0] = 0x40;
            charas[1] = 0x41;
            charas[2] = 0x42;
            charas[3] = 0x43;
            ranks[4] = 0;
            ranks[0] = 3;
            ranks[1] = 3;
            ranks[2] = 3;
            ranks[3] = 3;
            g_related_to_pause_menu_input.flags |= 2;
            lbl_6_bss_28 = 5;
            event_init(0xC);
            fn_1_E4DFC(charas, ranks, 0);
            fn_1_E67BC(0xC);
        }
        else
        {
            charas[0] = lbl_6_bss_A80[0].unk2;
            if (lbl_6_bss_A80[0].unk3 != 0)
                charas[0] |= 0x40;
            charas[1] = lbl_6_bss_A80[1].unk2;
            if (lbl_6_bss_A80[1].unk3 != 0)
                charas[1] |= 0x40;
            charas[2] = charas[3] = -1;
            if (lbl_6_bss_A80[0].unk6 > lbl_6_bss_A80[1].unk6)
            {
                ranks[0] = 0;
                ranks[1] = 1;
            }
            else
            {
                ranks[0] = 1;
                ranks[1] = 0;
            }
            g_related_to_pause_menu_input.flags |= 2;
            event_init(0xC);
            fn_1_E4708(charas, ranks);
            g_load_stage_for_menu_bg(3, 1);
        }
        lbl_6_bss_E = lbl_6_bss_D;
        lbl_6_bss_30 = 0;
        lbl_6_bss_D = 0x1B;
        lbl_6_bss_1C = 0;
        fn_6_12968();
        return;
    }

    if (lbl_6_bss_D != 9)
    {
        fn_6_1CD0();
        if (!(lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_A))
            lbl_6_bss_F = 0;
        if (!(lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_Y))
            lbl_6_bss_10 = 0;
    }
    if (((u8)(lbl_6_bss_D - 0xD) <= 5 || (u8)(lbl_6_bss_D - 0x14) <= 2 || lbl_6_bss_D == 0x1A)
        && (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_X))
        lbl_6_bss_1D = 1;
    else
        lbl_6_bss_1D = 0;
    for (i = 0; i < lbl_6_bss_20; i++)
    {
        if (lbl_6_bss_EF10[i].flags < 0)
            lbl_6_bss_EF10[i].flags++;
    }
    lbl_6_bss_30++;
    lbl_6_bss_40++;

    switch (lbl_6_bss_D)
    {
    case 0:
        fn_6_4578();
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        fn_6_4AC8();
        break;
    case 8:
        fn_6_E764();
        break;
    case 9:
        fn_6_5614();
        break;
    case 10:
        if (lbl_6_bss_30 > 35)
        {
            if (lbl_6_bss_4C < math_sqrt(0.0430595f))
                call_SoundReqID_arg_0(0x84);
            else if (lbl_6_bss_4C < 0.27502677f)
                call_SoundReqID_arg_0(0x85);
            else
                call_SoundReqID_arg_0(0x82);
            if (lbl_6_bss_50 < math_sqrt(0.0430595f))
                call_SoundReqID_arg_0(0x84);
            else if (lbl_6_bss_50 < 0.27502677f)
                call_SoundReqID_arg_0(0x85);
            else
                call_SoundReqID_arg_0(0x82);
            g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
            g_player_id_for_sound = lbl_1_bss_176A;
            if (lbl_6_bss_5C != 0)
                fn_6_F12C(2, 0x20);
            else
                fn_6_F12C(2, 0x1F);
            lbl_6_bss_E = lbl_6_bss_D;
            lbl_6_bss_30 = 0;
            lbl_6_bss_D = 11;
        }
        break;
    case 11:
        lbl_6_bss_4 = 0;
        for (i = 0; i < 3; i++)
            fn_6_1508C(0);
        fn_6_F1CC();
        break;
    case 12:
        if (fabs(lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[1].pos.x) > 0.125f)
        {
            if (lbl_6_bss_EF10[0].pos.x < lbl_6_bss_EF10[1].pos.x)
            {
                lbl_6_bss_EF10[0].unk68->flags |= 0x80000;
                lbl_1_bss_176A = 0;
                lbl_6_bss_17 = 0;
            }
            else
            {
                lbl_6_bss_EF10[1].unk68->flags |= 0x80000;
                lbl_1_bss_176A = 1;
                lbl_6_bss_17 = 1;
            }
            lbl_6_bss_EF10[1 - lbl_1_bss_176A].unk10 = -0.008333334f;
            lbl_6_bss_EF10[lbl_1_bss_176A].unkC = 1.0f;
            if (lbl_6_bss_30 == 1)
            {
                g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
                g_player_id_for_sound = lbl_1_bss_176A;
                call_SoundReqID_arg_0(0x12D);
            }
        }
        break;
    case 13:
        fn_6_6328();
        break;
    case 14:
        fn_6_66E4();
        break;
    case 19:
        fn_6_70A4();
        break;
    case 15:
    case 16:
    case 17:
    case 18:
    case 20:
        fn_6_8554();
        if (dip_switches & 1)
            fn_6_12D40(lbl_1_bss_176A);
        break;
    case 21:
        lbl_6_bss_4 = 0;
        for (i = 0; i < 3; i++)
        {
            s8 prev = lbl_6_bss_11;

            fn_6_1508C(1);
            if (lbl_6_bss_A80[lbl_1_bss_176A].unk3 == 0 && prev == 0 && lbl_6_bss_11 == lbl_6_bss_5D)
                g_rumble_controller(player_pad_map[lbl_1_bss_176A], 1, 10);
        }
        fn_6_2A68C();
        fn_6_F1CC();
        if ((lbl_6_bss_11 == lbl_6_bss_5D && (lbl_6_bss_C == 0 || lbl_6_bss_C == 1) && lbl_6_bss_EF10[9].flags != 1)
            || (lbl_6_bss_C == 3 && lbl_6_bss_EF10[8].flags != 1 && lbl_6_bss_5D == 8 && lbl_6_bss_5F != -1
                && mathutil_sum_of_sq_2(lbl_6_bss_EF10[8].pos.x - lbl_6_rodata_820[lbl_6_bss_5F].pos.x,
                                        lbl_6_bss_EF10[8].pos.z - lbl_6_rodata_820[lbl_6_bss_5F].pos.z) < 9.0f)
            || (lbl_6_bss_C == 2
                && (lbl_6_bss_38 + (s8)lbl_6_bss_A80[lbl_1_bss_176A].unk5 > 60
                    || (lbl_6_bss_38 + (s8)lbl_6_bss_A80[lbl_1_bss_176A].unk5 == 60
                        && (s8)lbl_6_bss_A80[1 - lbl_1_bss_176A].unk5 == 60))))
            lbl_6_bss_EF10[0].unk68->flags |= 0x80000;
        fn_6_11EB0();
        break;
    case 22:
        fn_6_A110();
        break;
    case 23:
        fn_6_ACD0();
        break;
    case 24:
        fn_6_2B810();
        break;
    case 25:
        fn_6_B498();
        break;
    case 26:
        g_references_420_04();
        break;
    case 27:
        fn_6_E570();
        break;
    case 28:
        fn_6_A0BC();
        break;
    }

    if (lbl_6_bss_D == 12)
    {
        /* lag for the break: the ball closer to the head cushion breaks */
        if (lbl_6_bss_30 > 180)
        {
            lbl_6_bss_30 = 0;
            lbl_6_bss_E = lbl_6_bss_D;
            if (fabs(lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[1].pos.x) <= 0.125f)
            {
                fn_6_5468();
                lbl_6_bss_D = 9;
            }
            else
            {
                if (lbl_6_bss_EF10[0].pos.x < lbl_6_bss_EF10[1].pos.x)
                    lbl_1_bss_176A = 0;
                else
                    lbl_1_bss_176A = 1;
                fn_6_CB4();
                g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
                g_player_id_for_sound = lbl_1_bss_176A;
                call_SoundReqID_arg_0(0x1E);
                if (lbl_6_bss_C == 0 || lbl_6_bss_C == 1)
                {
                    fn_6_1145C(5, 1);
                    if (lbl_6_bss_C == 0)
                        fn_6_1145C(4, 1);
                }
                lbl_6_bss_D = 13;
                fn_6_14C00(1);
                fn_6_7910();
            }
            g_fade_track_volume(100, 8);
        }
    }
    else if (lbl_6_bss_D != 0x19 && lbl_6_bss_D != 0x1A && lbl_6_bss_D != 0xD && lbl_6_bss_D != 0xE
             && lbl_6_bss_D != 0x18 && lbl_6_bss_D != 0x17 && lbl_6_bss_D != 0x16 && lbl_6_bss_D != 0x1B
             && lbl_6_bss_D != 0xC && lbl_6_bss_D != 0x14 && lbl_6_bss_D != 8)
    {
        /* wait until every ball has stopped */
        energy = 0.0f;
        spin = 0.0f;
        pocketed = 0;
        for (i = 0; i < lbl_6_bss_20; i++)
        {
            if (lbl_6_bss_EF10[i].flags == 0)
                continue;
            if (lbl_6_bss_EF10[i].flags < 0)
            {
                if (lbl_6_bss_EF10[i].unkC > 1.1920929e-7f)
                    lbl_6_bss_EF10[i].unk10 = -0.0055555557f;
                pocketed = 1;
            }
            else
            {
                e = mathutil_vec_sq_len(&lbl_6_bss_EF10[i].unk38);
                if (fn_80006E00(e) != 0)
                    e = 0.0f;
                if (e > 0.000003f && lbl_6_bss_EF10[i].unkC < 1.1920929e-7f)
                {
                    lbl_6_bss_EF10[i].unkC = lbl_6_bss_EF10[i].unk10 = 0.125f;
                }
                energy += e;
                e = quat_to_axis_angle(&lbl_6_bss_EF10[i].rot, &axis);
                if (fn_80006E00(e) != 0)
                    e = 0.0f;
                spin += 0.5f * (0.5f * (e * e));
            }
        }
        if (energy + spin < 0.003f)
        {
            for (i = 0; i < lbl_6_bss_20; i++)
            {
                if (lbl_6_bss_EF10[i].flags == 1 && lbl_6_bss_EF10[i].unk10 <= 1.1920929e-7f)
                {
                    lbl_6_bss_EF10[i].unk10 = 0.008333334f;
                    if (lbl_6_bss_EF10[i].unkC <= 1.1920929e-7f)
                        lbl_6_bss_EF10[i].unkC = 0.008333334f;
                }
            }
        }
        if (energy + spin < 0.000003f && pocketed == 0)
        {
            s8 n;

            lbl_6_bss_5C = 0;
            lbl_6_bss_30 = 0;
            lbl_6_bss_E = lbl_6_bss_D;
            for (i = 0; i < lbl_6_bss_20; i++)
            {
                lbl_6_bss_EF10[i].unk38.x = 0.0f;
                lbl_6_bss_EF10[i].unk38.y = 0.0f;
                lbl_6_bss_EF10[i].unk38.z = 0.0f;
                lbl_6_bss_EF10[i].rot.x = 0.0f;
                lbl_6_bss_EF10[i].rot.y = 0.0f;
                lbl_6_bss_EF10[i].rot.z = 0.0f;
                lbl_6_bss_EF10[i].rot.w = 1.0f;
                lbl_6_bss_EF10[i].lastHitType = -1;
                lbl_6_bss_EF10[i].lastHitId = -1;
                lbl_6_bss_EF10[i].lastBallHit = -1;
            }
            lbl_6_bss_26++;
            lbl_6_bss_F5D0[0] = 0;
            lbl_6_bss_F5D0[1] = 0;
            n = 0;
            for (i = 1; i < 8; i++)
            {
                if (lbl_6_bss_EF10[i].flags != 1)
                    n++;
            }
            if (n == 7)
                lbl_6_bss_F5D0[(s8)lbl_6_bss_2A] = 1;
            n = 0;
            for (i = 9; i < 16; i++)
            {
                if (lbl_6_bss_EF10[i].flags != 1)
                    n++;
            }
            if (n == 7)
                lbl_6_bss_F5D0[1 - (s8)lbl_6_bss_2A] = 1;

            if (lbl_6_bss_D == 11)
            {
                /* end of the lag shot */
                lbl_6_bss_30 = 0;
                lbl_6_bss_E = lbl_6_bss_D;
                lbl_6_bss_D = 12;
                if (fabs(lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[1].pos.x) > 0.125f)
                {
                    fn_1_3061C(0x154, 0x155);
                    g_fade_track_volume(0, 8);
                }
                else
                {
                    g_smth_with_sound = 0;
                    g_player_id_for_sound = 0;
                    call_SoundReqID_arg_0(0x1D1);
                }
            }
            else if ((lbl_6_bss_C != 3 || lbl_6_bss_EF10[8].flags == 1 || lbl_6_bss_26 == 1)
                     && (lbl_6_bss_EF10[0].flags != 1 || lbl_6_bss_11 == 0
                         || (lbl_6_bss_C != 3 && lbl_6_bss_11 != lbl_6_bss_5D)
                         || (lbl_6_bss_C == 3 && lbl_6_bss_EF10[8].flags == 1 && lbl_6_bss_11 > 0
                             && lbl_6_bss_2B == 0 && lbl_6_bss_F5D0[lbl_1_bss_176A] == 0
                             && fn_6_12C10(lbl_6_bss_11, lbl_1_bss_176A) == 0)))
            {
                /* turn over (or foul): reset the camera and switch players */
                if (lbl_6_bss_11 == 0 && lbl_6_bss_EF10[0].flags != 0)
                {
                    g_smth_with_sound = 0;
                    g_player_id_for_sound = 0;
                    call_SoundReqID_arg_0(0x179);
                }
                cameras[0].eye.z = 0.0f;
                if (lbl_6_bss_EF10[0].flags != 1)
                {
                    cameras[0].eye.x = 0.0f;
                    cameras[0].eye.y = 2.0f;
                }
                else
                {
                    cameras[0].eye.x = -22.24168f;
                    cameras[0].eye.y = 10.0f;
                }
                lbl_6_bss_EF10[0].unkC = 1.0f;
                lbl_6_bss_EF10[0].unk10 = 0.0f;
                for (i = 1; i < lbl_6_bss_20; i++)
                {
                    lbl_6_bss_EF10[i].unkC = 0.0f;
                    lbl_6_bss_EF10[i].unk10 = 0.0f;
                }
                g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
                g_player_id_for_sound = lbl_1_bss_176A;
                call_SoundReqID_arg_0(0x1C);
                fn_1_3061C(0x150, 0x151);
                g_fade_track_volume(0, 8);
                lbl_6_bss_12 = 0;
                fn_6_1145C(2, 1);
                lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk2 = 0;
                lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk4 = 0;
                lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk3 = 0;
                fn_6_7E3C(0);
                lbl_6_bss_E = lbl_6_bss_D;
                lbl_6_bss_30 = 0;
                lbl_6_bss_D = 0x17;
            }
            else
            {
                /* the player continues: count streak stats, score rotation points */
                if ((s8)lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk2 > 0)
                {
                    fn_6_1145C(6, lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk2);
                    lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk2 = 0;
                }
                if ((s8)lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk4 > 0)
                {
                    fn_6_1145C(7, lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk4);
                    lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk4 = 0;
                }
                if ((s8)lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk3 > 0)
                {
                    fn_6_1145C(8, lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk3);
                    lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk3 = 0;
                }
                if (lbl_6_bss_C == 1)
                {
                    for (i = 3; i <= 9; i += 2)
                    {
                        if (lbl_6_bss_EF10[i].pocketed != 0)
                        {
                            int pts = (i == 9) ? 2 : 1;
                            int sum;
                            int k;
                            int j;

                            if (fabs(lbl_6_bss_EF10[i].pos.x) > lbl_6_rodata_820[0].radius)
                            {
                                sum = pts * 3;
                                for (j = 1; j < 4; j++)
                                {
                                    k = (lbl_1_bss_176A + j) & 3;
                                    if (lbl_6_bss_A80[k].unk6 >= pts)
                                        lbl_6_bss_A80[k].unk6 -= pts;
                                    else
                                    {
                                        sum -= pts - lbl_6_bss_A80[k].unk6;
                                        lbl_6_bss_A80[k].unk6 = 0;
                                    }
                                }
                                lbl_6_bss_A80[lbl_1_bss_176A].unk6 += sum;
                            }
                            else
                            {
                                sum = pts * 6;
                                for (j = 1; j < 4; j++)
                                {
                                    k = (lbl_1_bss_176A + j) & 3;
                                    if (lbl_6_bss_A80[k].unk6 >= pts * 2)
                                        lbl_6_bss_A80[k].unk6 -= pts * 2;
                                    else
                                    {
                                        sum -= pts * 2 - lbl_6_bss_A80[k].unk6;
                                        lbl_6_bss_A80[k].unk6 = 0;
                                    }
                                }
                                lbl_6_bss_A80[lbl_1_bss_176A].unk6 += sum;
                            }
                        }
                    }
                    if (lbl_6_bss_EF10[0].flags == 1 && lbl_6_bss_EF10[1].flags != 1
                        && lbl_6_bss_EF10[2].flags != 1 && lbl_6_bss_EF10[3].flags != 1
                        && lbl_6_bss_EF10[4].flags != 1 && lbl_6_bss_EF10[5].flags != 1
                        && lbl_6_bss_EF10[6].flags != 1 && lbl_6_bss_EF10[7].flags != 1
                        && lbl_6_bss_EF10[8].flags != 1 && lbl_6_bss_EF10[9].flags != 1)
                    {
                        fn_6_1145C(0x10, 1);
                        if (lbl_6_bss_EF10[0].pos.x < 11.1208f - 22.2417)
                        {
                            fn_6_1145C(0xF, 1);
                            g_smth_with_sound = 0;
                            g_player_id_for_sound = 0;
                            call_SoundReqID_arg_0(0x3A5);
                        }
                    }
                }
                else if (lbl_6_bss_C == 2)
                    lbl_6_bss_A80[lbl_1_bss_176A].unk5 += lbl_6_bss_38;
                lbl_6_bss_D = 0x16;
            }
        }
    }
    /* debug: toggle lbl_6_bss_7C */
    if ((dip_switches & 1) && (pad_status_groups[0].unk0[0].button & PAD_BUTTON_X)
        && (pad_status_groups[0].unk0[2].button & PAD_BUTTON_LEFT))
        lbl_6_bss_7C = 1 - lbl_6_bss_7C;
    lbl_6_bss_7E = 0;
}

/* functions 0x0-0x4578 here; the rest of the TU's functions live in fragments, in address order */
#include "billiards/billiards_4578.inc"
#include "billiards/billiards_8554.inc"
#include "billiards/billiards_CC6C.inc"
#include "billiards/billiards_11EB0.inc"
