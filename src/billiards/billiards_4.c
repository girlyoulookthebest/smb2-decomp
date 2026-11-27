/* Monkey Billiards: the shot replay (.text 0x2A880-0x2C670). While the balls roll, every ball's
 * state is packed into a 12-byte record per frame (lbl_6_bss_AA0, a ring of 4800 records); the
 * replay plays the records back (normal speed, then the pocketed ball's close-up), and the end of
 * the game re-racks the table for the next rack's camera.
 * Original file name (OSPanic): mini_billiards.c */
#include "billiards.h"

/* ---- DOL / main_loop ---- */
void debug_textdraw_set_pos(int x, int y);
int debug_textdraw_vsprintf_buf_0(char *fmt, ...);
int fn_1_11465C(struct Ape *ape, int a, int b);
void fn_1_D250C(float a);
void fn_1_A08E4(void);
void fn_1_A08FC(void);
void fade_screen_to_color(s32 type, u32 color, int duration);

/* ---- billiards.c ---- */
void fn_6_7910(void);
s8 fn_6_11C94(s8 arg);

/* ---- this TU ---- */
void fn_6_2AFE0(int idx);
s8 fn_6_2C620(void);

/* Number of records in lbl_6_bss_AA0 */
#define FRAME_RECORDS 4800

/* Table half extents used to quantize ball positions (x 12 bits, z 11 bits). */
#define TABLE_HALF_X 22.24168f
#define TABLE_HALF_Z 11.12084f

/* ---- .bss 0x108F8-0x109D0 ---- */
Vec lbl_6_bss_108F8;      /* 0x108F8 cue ball position before the replay */
Vec lbl_6_bss_10904;      /* 0x10904 position of the ball to hit during the replay */
Vec lbl_6_bss_10910[16];  /* 0x10910 racked ball positions (fn_6_2C21C) */

/* Record ball idx's state for frame `frame` into the next frame record. */
void fn_6_2A880(int idx, int frame)
{
    s32 x;
    s32 z;

    if ((float)frame > 8191.0f)
    {
        frame = 0x1FFF;
        if (dip_switches & DIP_DISP)
        {
            debug_textdraw_set_pos(5, 30);
            debug_textdraw_vsprintf_buf_0("Encode Over.");
        }
    }
    lbl_6_bss_AA0[lbl_6_bss_0].unk0_0 = frame;
    if (lbl_6_bss_EF10[idx].flags == 0)
        lbl_6_bss_AA0[lbl_6_bss_0].unk0_29 = 0;
    else
        lbl_6_bss_AA0[lbl_6_bss_0].unk0_29 = 1;
    if (lbl_6_bss_80[idx] != -1 && fn_1_11465C(lbl_6_bss_EF10[idx].unk68, 0, 6) != 0)
        lbl_6_bss_AA0[lbl_6_bss_0].unk0_30 = 1;
    else
        lbl_6_bss_AA0[lbl_6_bss_0].unk0_30 = 0;
    lbl_6_bss_AA0[lbl_6_bss_0].unk4_11 = idx;
    lbl_6_bss_AA0[lbl_6_bss_0].unk8_4 = (s32)(63.0f * lbl_6_bss_EF10[idx].orient.x);
    lbl_6_bss_AA0[lbl_6_bss_0].unk8_11 = (s32)(63.0f * lbl_6_bss_EF10[idx].orient.y);
    lbl_6_bss_AA0[lbl_6_bss_0].unk8_18 = (s32)(63.0f * lbl_6_bss_EF10[idx].orient.z);
    lbl_6_bss_AA0[lbl_6_bss_0].unk8_25 = (s32)(63.0f * lbl_6_bss_EF10[idx].orient.w);
    x = 92.079376f * lbl_6_bss_EF10[idx].pos.x;  /* 2048 / TABLE_HALF_X */
    z = 92.079376f * lbl_6_bss_EF10[idx].pos.z;
    if (x > 0x7FF)
        x = 0x7FF;
    else if (x < -0x800)
        x = -0x800;
    if (z > 0x3FF)
        z = 0x3FF;
    else if (z < -0x400)
        z = -0x400;
    lbl_6_bss_AA0[lbl_6_bss_0].unk0_17 = x;
    lbl_6_bss_AA0[lbl_6_bss_0].unk4_0 = z;
    lbl_6_bss_AA0[lbl_6_bss_0].unk8_0 = (u32)(7.5f * (1.5f + lbl_6_bss_EF10[idx].pos.y));
    lbl_6_bss_AA0[lbl_6_bss_0].unk0_11 = (s32)(31.0f * lbl_6_bss_EF10[idx].rot.x);
    lbl_6_bss_AA0[lbl_6_bss_0].unk4_15 = (s32)(31.0f * lbl_6_bss_EF10[idx].rot.y);
    lbl_6_bss_AA0[lbl_6_bss_0].unk4_21 = (s32)(31.0f * lbl_6_bss_EF10[idx].rot.z);
    lbl_6_bss_AA0[lbl_6_bss_0].unk4_27 = (s32)(15.0f * lbl_6_bss_EF10[idx].rot.w);
    lbl_6_bss_0 = (lbl_6_bss_0 + 1) % FRAME_RECORDS;
}

/* Start the replay: frame range of the records, then show the first frame. */
void fn_6_2AEA0(void)
{
    int i;
    int j;
    int minFrame;
    int maxFrame;

    if (lbl_6_bss_2 == 0)
        lbl_6_bss_108F8 = lbl_6_bss_EF10[0].pos;
    fn_6_7910();
    minFrame = 100000;
    maxFrame = 0;
    for (j = 0; j < FRAME_RECORDS; j++)
    {
        if (minFrame > lbl_6_bss_AA0[j].unk0_0)
            minFrame = lbl_6_bss_AA0[j].unk0_0;
        if (maxFrame < lbl_6_bss_AA0[j].unk0_0)
            maxFrame = lbl_6_bss_AA0[j].unk0_0;
    }
    lbl_6_bss_8 = minFrame;
    lbl_6_bss_A = maxFrame;
    for (i = 0; i < lbl_6_bss_20; i++)
        fn_6_2AFE0(i);
}

/* Replay: set ball idx from its records of frame lbl_6_bss_8 (and lbl_6_bss_8 - 1 for the
   previous position and the velocity). */
void fn_6_2AFE0(int idx)
{
    s16 cur = -1;
    s16 prev = -1;
    int i;

    for (i = 0; i < FRAME_RECORDS; i++)
    {
        if (idx == lbl_6_bss_AA0[i].unk4_11)
        {
            if (lbl_6_bss_8 == lbl_6_bss_AA0[i].unk0_0)
                cur = i;
            if (lbl_6_bss_8 - 1 == lbl_6_bss_AA0[i].unk0_0)
                prev = i;
        }
    }
    if (prev == -1)
        prev = cur;
    if (cur != -1)
    {
        lbl_6_bss_EF10[idx].flags = lbl_6_bss_AA0[cur].unk0_29;
        if (lbl_6_bss_80[idx] != -1)
        {
            if (lbl_6_bss_AA0[cur].unk0_30 == 1)
            {
                lbl_6_bss_EF10[idx].unk68->unk24C = 0;
                lbl_6_bss_EF10[idx].unk68->flags |= 0x800000;
            }
            else
                lbl_6_bss_EF10[idx].unk68->flags &= ~0x800000;
        }
        lbl_6_bss_EF10[idx].unkC = 0.0f;
        lbl_6_bss_EF10[idx].unk10 = 0.0f;
        lbl_6_bss_EF10[idx].pos.x = TABLE_HALF_X * (0.00048828125f * lbl_6_bss_AA0[cur].unk0_17);
        lbl_6_bss_EF10[idx].pos.z = TABLE_HALF_Z * (0.0009765625f * lbl_6_bss_AA0[cur].unk4_0);
        lbl_6_bss_EF10[idx].pos.y = 0.13333334f * lbl_6_bss_AA0[cur].unk8_0 - 1.5f;
        lbl_6_bss_EF10[idx].orient.x = lbl_6_bss_AA0[cur].unk8_4 / 63.0f;
        lbl_6_bss_EF10[idx].orient.y = lbl_6_bss_AA0[cur].unk8_11 / 63.0f;
        lbl_6_bss_EF10[idx].orient.z = lbl_6_bss_AA0[cur].unk8_18 / 63.0f;
        lbl_6_bss_EF10[idx].orient.w = lbl_6_bss_AA0[cur].unk8_25 / 63.0f;
        quat_normalize(&lbl_6_bss_EF10[idx].orient);
        lbl_6_bss_EF10[idx].rot.x = lbl_6_bss_AA0[cur].unk0_11 / 31.0f;
        lbl_6_bss_EF10[idx].rot.y = lbl_6_bss_AA0[cur].unk4_15 / 31.0f;
        lbl_6_bss_EF10[idx].rot.z = lbl_6_bss_AA0[cur].unk4_21 / 31.0f;
        lbl_6_bss_EF10[idx].rot.w = lbl_6_bss_AA0[cur].unk4_27 / 15.0f;
        quat_normalize(&lbl_6_bss_EF10[idx].rot);
        lbl_6_bss_EF10[idx].unk20.x = TABLE_HALF_X * (0.00048828125f * lbl_6_bss_AA0[prev].unk0_17);
        lbl_6_bss_EF10[idx].unk20.z = TABLE_HALF_Z * (0.0009765625f * lbl_6_bss_AA0[prev].unk4_0);
        lbl_6_bss_EF10[idx].unk20.y = 0.13333334f * lbl_6_bss_AA0[prev].unk8_0 - 1.5f;
        lbl_6_bss_EF10[idx].unk38.x = lbl_6_bss_EF10[idx].pos.x - lbl_6_bss_EF10[idx].unk20.x;
        lbl_6_bss_EF10[idx].unk38.y = lbl_6_bss_EF10[idx].pos.y - lbl_6_bss_EF10[idx].unk20.y;
        lbl_6_bss_EF10[idx].unk38.z = lbl_6_bss_EF10[idx].pos.z - lbl_6_bss_EF10[idx].unk20.z;
        lbl_6_bss_EF10[idx].stepT = 0.0f;
    }
}

/* One frame of the replay. lbl_6_bss_2 is the pass: 0 the whole shot, 1 its last 160 frames
   from the side, 2 its last 100 frames from behind the pocket nearest the ball to hit (B skips
   to it), 3 over (back to aiming); 99 replays forever. */
void fn_6_2B810(void)
{
    int i;
    s8 target;

    if (fn_6_11C94(1) != 0 && lbl_6_bss_8 < lbl_6_bss_A)
    {
        lbl_6_bss_8 = lbl_6_bss_A + 1;
        lbl_6_bss_2 = 2;
    }
    if (lbl_6_bss_8 <= lbl_6_bss_A)
    {
        for (i = 0; i < lbl_6_bss_20; i++)
            fn_6_2AFE0(i);
        fn_1_D250C(1.0f);
    }
    else
    {
        fn_1_D250C(0.0f);
        if (lbl_6_bss_8 == lbl_6_bss_A + 1)
            lbl_6_bss_18 = -30;
        if (lbl_6_bss_8 == lbl_6_bss_A + 20)
            fade_screen_to_color(0x101, 0xFFFFFF, 10);
    }
    target = fn_6_2C620();
    lbl_6_bss_EF10[0].unk10 = 0.0f;
    lbl_6_bss_EF10[0].unkC = 1.0f;
    for (i = 1; i < lbl_6_bss_20; i++)
    {
        lbl_6_bss_EF10[i].unkC = 0.0f;
        lbl_6_bss_EF10[i].unk10 = 0.0f;
    }
    lbl_6_bss_EF10[target].unkC = 1.0f;
    lbl_6_bss_EF10[target].unk10 = 0.0f;
    lbl_6_bss_10904.x = lbl_6_bss_EF10[target].pos.x;
    lbl_6_bss_10904.y = lbl_6_bss_EF10[target].pos.y;
    lbl_6_bss_10904.z = lbl_6_bss_EF10[target].pos.z;
    lbl_6_bss_8++;
    if ((lbl_6_bss_2 == 2 && lbl_6_bss_8 >= lbl_6_bss_A + 30)
        || (lbl_6_bss_2 != 2 && lbl_6_bss_8 > lbl_6_bss_A))
    {
        fn_1_D250C(1.0f);
        if (lbl_6_bss_2 != 99)
            lbl_6_bss_2++;
        if (lbl_6_bss_2 < 3 || lbl_6_bss_2 == 99)
        {
            if (lbl_6_bss_2 == 2)
            {
                /* close-up: camera behind the pocket nearest to the ball */
                int best = 0;
                float bestDist = 1000000.0f;
                float dist;

                for (i = 0; i < 6; i++)
                {
                    dist = mathutil_sum_of_sq_2(lbl_6_rodata_820[i].pos.x - lbl_6_bss_EF10[target].pos.x,
                                                lbl_6_rodata_820[i].pos.z - lbl_6_bss_EF10[target].pos.z);
                    if (dist < bestDist)
                    {
                        bestDist = dist;
                        best = i;
                    }
                }
                cameras[0].eye.x = lbl_6_rodata_820[best].pos.x - lbl_6_rodata_820[best].dirX * lbl_6_rodata_820[best].radius;
                cameras[0].eye.y = 1.0f;
                cameras[0].eye.z = lbl_6_rodata_820[best].pos.z - lbl_6_rodata_820[best].dirZ * lbl_6_rodata_820[best].radius;
            }
            if (lbl_6_bss_2 == 0)
                lbl_6_bss_108F8 = lbl_6_bss_EF10[0].pos;
            fn_6_7910();
            {
                int maxFrame;
                int minFrame;
                int j;
                int k;

                minFrame = 100000;
                maxFrame = 0;
                for (j = 0; j < FRAME_RECORDS; j++)
                {
                    if (minFrame > lbl_6_bss_AA0[j].unk0_0)
                        minFrame = lbl_6_bss_AA0[j].unk0_0;
                    if (maxFrame < lbl_6_bss_AA0[j].unk0_0)
                        maxFrame = lbl_6_bss_AA0[j].unk0_0;
                }
                lbl_6_bss_8 = minFrame;
                lbl_6_bss_A = maxFrame;
                for (k = 0; k < lbl_6_bss_20; k++)
                    fn_6_2AFE0(k);
            }
            lbl_6_bss_30 = 0;
            if (lbl_6_bss_2 == 1)
            {
                lbl_6_bss_8 = lbl_6_bss_A - 160;
                cameras[0].eye.z = 0.0f;
                cameras[0].eye.x = 44.48336f;  /* 2 * TABLE_HALF_X */
                cameras[0].eye.y = 12.5f;
            }
            else if (lbl_6_bss_2 == 2)
                lbl_6_bss_8 = lbl_6_bss_A - 100;
            else
                lbl_6_bss_8 = 0;
            if (lbl_6_bss_8 < 0)
                lbl_6_bss_8 = 0;
        }
        else
        {
            /* replay over: back to the cue ball's aiming view */
            fn_6_854();
            if (lbl_6_bss_C == 2)
            {
                target = 15;
                lbl_6_bss_EF10[15].flags = 1;
            }
            lbl_6_bss_E = lbl_6_bss_D;
            lbl_6_bss_30 = 0;
            lbl_6_bss_D = 25;
            lbl_6_bss_EF10[0].pos = lbl_6_bss_108F8;
            cameras[0].eye.x = lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[target].pos.x;
            cameras[0].eye.y = 0.0f;
            cameras[0].eye.z = lbl_6_bss_EF10[0].pos.z - lbl_6_bss_EF10[target].pos.z;
            vec_normalize_len(&cameras[0].eye);
            cameras[0].eye.x = 24.866955f * cameras[0].eye.x + lbl_6_bss_EF10[0].pos.x;
            cameras[0].eye.y = 2.0f;
            cameras[0].eye.z = 24.866955f * cameras[0].eye.z + lbl_6_bss_EF10[0].pos.z;
            lbl_6_bss_EF10[0].unkC = 1.0f;
            lbl_6_bss_EF10[0].unk10 = 0.0f;
            lbl_6_bss_EF10[target].unkC = 1.0f;
            lbl_6_bss_EF10[target].unk10 = 0.0f;
            lbl_6_bss_EF10[target].unk38.y = 0.4f;
            for (i = 1; i < lbl_6_bss_20; i++)
            {
                if (i != target)
                {
                    lbl_6_bss_EF10[i].unkC = 0.0f;
                    lbl_6_bss_EF10[i].unk10 = 0.0f;
                    lbl_6_bss_EF10[i].unk38.x = 0.0f;
                    lbl_6_bss_EF10[i].unk38.y = 0.0f;
                    lbl_6_bss_EF10[i].unk38.z = 0.0f;
                    lbl_6_bss_EF10[i].rot.x = 0.0f;
                    lbl_6_bss_EF10[i].rot.y = 0.0f;
                    lbl_6_bss_EF10[i].rot.z = 0.0f;
                    lbl_6_bss_EF10[i].rot.w = 1.0f;
                }
            }
            fn_1_A08E4();
            fade_screen_to_color(0x100, 0xFFFFFF, 4);
        }
    }
}

/* Game over: record the rack positions (racking a copy of the balls), clear the table and put
   the camera behind the 9 ball's spot. */
void fn_6_2C21C(void)
{
    Vec dir;
    struct BilliardsBall saved[16];
    int i;
    int first;

    memcpy_handler(saved, lbl_6_bss_EF10, lbl_6_bss_20 * sizeof(struct BilliardsBall));
    fn_6_CB4();
    for (i = 0; i < lbl_6_bss_20; i++)
    {
        lbl_6_bss_10910[i].x = lbl_6_bss_EF10[i].pos.x;
        lbl_6_bss_10910[i].y = lbl_6_bss_EF10[i].pos.y;
        lbl_6_bss_10910[i].z = lbl_6_bss_EF10[i].pos.z;
    }
    memcpy_handler(lbl_6_bss_EF10, saved, lbl_6_bss_20 * sizeof(struct BilliardsBall));
    /* mode 1 with the cue ball at x < -11.12: the cue ball keeps its place */
    if (lbl_6_bss_C == 1 && lbl_6_bss_EF10[0].pos.x < -11.120899981689455)
        first = 1;
    else
        first = 0;
    for (i = first; i < lbl_6_bss_20; i++)
    {
        lbl_6_bss_EF10[i].flags = 0;
        lbl_6_bss_EF10[i].unk2C.x = lbl_6_bss_10910[i].x;
        lbl_6_bss_EF10[i].unk2C.y = lbl_6_bss_10910[i].y;
        lbl_6_bss_EF10[i].unk2C.z = lbl_6_bss_10910[i].z;
        lbl_6_bss_EF10[i].unkC = 0.0f;
        lbl_6_bss_EF10[i].unk10 = 0.0f;
    }
    lbl_6_bss_EF10[9].pos.x = lbl_6_bss_10910[lbl_6_bss_20 - 1].x;
    lbl_6_bss_EF10[9].pos.y = 10.0f;
    lbl_6_bss_EF10[9].pos.z = lbl_6_bss_10910[lbl_6_bss_20 - 1].z;
    lbl_6_bss_EF10[0].unkC = 1.0f;
    lbl_6_bss_EF10[0].unk10 = 0.0f;
    lbl_6_bss_EF10[0].rot.x = 0.0f;
    lbl_6_bss_EF10[0].rot.y = 0.0f;
    lbl_6_bss_EF10[0].rot.z = 0.0f;
    lbl_6_bss_EF10[0].rot.w = 1.0f;
    dir.x = lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[9].pos.x;
    dir.z = lbl_6_bss_EF10[0].pos.z - lbl_6_bss_EF10[9].pos.z;
    dir.y = 0.0f;
    vec_normalize_len(&dir);
    cameras[0].eye.x = lbl_6_bss_EF10[9].pos.x + 2.0f * (24.866955f * dir.x);
    cameras[0].eye.z = lbl_6_bss_EF10[9].pos.z + 2.0f * (24.866955f * dir.z);
    cameras[0].eye.y = 15.0f;
    lbl_6_bss_15++;
    lbl_6_bss_30 = 0;
    lbl_6_bss_E = lbl_6_bss_D;
    lbl_6_bss_D = 26;
    fn_1_A08FC();
}

/* The ball the player has to hit (9 ball; 8 ball in mode 3; mode 2: lbl_6_bss_2D). */
s8 fn_6_2C620(void)
{
    switch (lbl_6_bss_C)
    {
    case 3:
        return 8;
    case 0:
    case 1:
    default:
        return 9;
    case 2:
        return lbl_6_bss_2D;
    }
}
