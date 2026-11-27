/* Monkey Billiards: the computer opponent (shot planning, cue ball placement, pad input)
 * (.text 0x2DAD8-0x31870). */
#include "billiards.h"

/* DOL / main_loop */
extern s8 lbl_1_bss_176A;  /* current player */
/* Projects a point through mtxa to 640x480 screen pixels (out->z keeps the view depth). */
void g_math_unk17(Vec *pos, Vec *out, float tanHalfFov, float aspect);
void g_math_sin_cos_wrapper(s16 angle, float *sin, float *cos);
float fn_1_10E394(double x1, double y1, double x2, double y2, double px, double py);
s8 fn_1_10EA30(Vec *p, Vec *a, Vec *b, Vec *out);  /* foot of the perpendicular from p on segment ab (x, z) */

/* billiards.c / billiards_1.c */
s8 fn_6_12C10(s8 ball, s8 player);
void fn_6_1508C(s8 mode);

#ifndef __MWERKS__
/* PC: these two DOL entry points are labels inside Sega's asm math library, which the port
   does not export; same results. */
#define g_math_unk17 billiards_g_math_unk17
#define g_math_sin_cos_wrapper billiards_g_math_sin_cos_wrapper
static void g_math_unk17(Vec *pos, Vec *out, float tanHalfFov, float aspect)
{
    mtxa_tf_point(pos, out);
    if (fabs(out->z) > 1.1920928955078125e-07)
    {
        float s = 240.0f / (out->z * tanHalfFov);

        out->x = 320.0f + (1.3333334f * (-out->x * s)) / aspect;
        out->y = 240.0f + out->y * s;
    }
    else
        out->x = out->y = 10000.0f;
}

static void g_math_sin_cos_wrapper(s16 angle, float *sin, float *cos)
{
    float sc[2];

    math_sin_cos_v(angle, sc);
    *sin = sc[0];
    *cos = sc[1];
}
#endif

#ifndef __MWERKS__
#define __fmadds(a, b, c) ((a) * (b) + (c))
#endif

/* The computer player's plan for the current shot (lbl_6_bss_109D0). */
struct BilliardsCpu
{
    /*0x00*/ float targetX;  /* where to put the cue ball / move the aim to (x, z) */
    /*0x04*/ float targetZ;
    /*0x08*/ float power;
    /*0x0C*/ s16 angle;      /* shot direction */
    /*0x0E*/ s8 unkE;        /* wanted state of lbl_6_bss_5C (toggled with the Y button) */
    /*0x10*/ float aimX;     /* point the cue ball goes to (x, z) */
    /*0x14*/ float aimZ;
    /*0x18*/ float aim2X;    /* a point further along the shot (x, z) */
    /*0x1C*/ float aim2Z;
    /*0x20*/ s8 level;       /* skill 0-15 */
};  /* size 0x24 */

struct BilliardsCpu lbl_6_bss_109D0;

void fn_6_2E708(void);
void fn_6_2E78C(void);
void fn_6_2E844(void);
void fn_6_2E8B0(void);
void fn_6_2E9C8(void);
void fn_6_305E8(void);
s8 fn_6_316FC(void);

/* Fills the CPU player's pad input (lbl_6_bss_F5D8) for this frame from its plan. */
void fn_6_2DAD8(void)
{
    Vec p;
    Vec scr1;
    Vec v;
    float slack;
    s16 angle;
    s16 step;
    s16 diff;
    s8 moved;

    lbl_6_bss_109D0.level = lbl_6_bss_7D * 4;
    if (lbl_6_bss_28 > 0)
        lbl_6_bss_109D0.level += lbl_6_bss_28 - 1;
    if (lbl_6_bss_109D0.level > 15)
        lbl_6_bss_109D0.level = 15;
    slack = (0.05f + 0.00625f * (16.0f - lbl_6_bss_109D0.level)) * ((float)rand() / 32767.0f);
    lbl_6_bss_F5D8.substickX = 0;
    lbl_6_bss_F5D8.substickY = 0;
    lbl_6_bss_F5D8.stickX = 0;
    lbl_6_bss_F5D8.stickY = 0;
    if (lbl_6_bss_30 == 0 || (lbl_6_bss_D == 9 && lbl_6_bss_30 == 1))
        fn_6_2E708();

    if (lbl_6_bss_D == 21 || lbl_6_bss_D == 11)
    {
        lbl_6_bss_F5D8.button = 0;
    }
    else if (lbl_6_bss_D == 13)
    {
        /* slide the cue ball sideways to the planned spot, then confirm */
        lbl_6_bss_F5D8.button = 0;
        if (lbl_6_bss_109D0.targetZ - lbl_6_bss_EF10[0].pos.z < -0.5f)
            lbl_6_bss_F5D8.stickY = (rand() & 0x7FFF) % 40 + 20;
        else if (lbl_6_bss_109D0.targetZ - lbl_6_bss_EF10[0].pos.z > 0.5f)
            lbl_6_bss_F5D8.stickY = -((rand() & 0x7FFF) % 40) - 20;
        else if (frame_counter & 1)
            lbl_6_bss_F5D8.button = PAD_BUTTON_A;
        else
            lbl_6_bss_F5D8.button = 0;
    }
    else if (lbl_6_bss_D == 14)
    {
        /* move the cue ball (ball in hand) to the planned spot, then confirm */
        mtxa_from_identity();
        mtxa_translate_xyz(lbl_6_bss_EF10[0].pos.x, 0.0f, lbl_6_bss_EF10[0].pos.z);
        mtxa_rotate_y(lbl_6_bss_66 + lbl_6_bss_68);
        v.x = lbl_6_bss_109D0.targetX;
        v.y = 0.0f;
        v.z = lbl_6_bss_109D0.targetZ;
        mtxa_rigid_inv_tf_point(&v, &v);
        if (mathutil_vec_len(&v) < 0.01f || lbl_6_bss_30 > 600)
        {
            if (frame_counter & 1)
                lbl_6_bss_F5D8.button = PAD_BUTTON_A;
            else
                lbl_6_bss_F5D8.button = 0;
        }
        else
        {
            v.x *= 10.0f;
            v.z *= 10.0f;
            if (fabs(v.x) < 1.0)
            {
                if (v.x > 1.1920929e-07f)
                    v.x = 1.0f;
                else if (v.x < -1.1920929e-07f)
                    v.x = -1.0f;
            }
            if (fabs(v.z) < 1.0)
            {
                if (v.z > 1.1920929e-07f)
                    v.z = 1.0f;
                else if (v.z < -1.1920929e-07f)
                    v.z = -1.0f;
            }
            if (v.x > 60.0f)
                v.x = 60.0f;
            else if (v.x < -60.0f)
                v.x = -60.0f;
            if (v.z > 60.0f)
                v.z = 60.0f;
            else if (v.z < -60.0f)
                v.z = -60.0f;
            lbl_6_bss_F5D8.stickX = (s8)(int)v.x;
            lbl_6_bss_F5D8.stickY = -(s8)v.z;
        }
    }
    else if (lbl_6_bss_E == 13)
    {
        if (frame_counter & 1)
            lbl_6_bss_F5D8.button = PAD_BUTTON_A;
        else
            lbl_6_bss_F5D8.button = 0;
    }
    else if (lbl_6_bss_D != 18 && lbl_6_bss_D != 9)
    {
        /* aiming: turn to the planned angle, tilt the view, then shoot */
        moved = 0;
        angle = math_atan2(-lbl_6_bss_EF10[0].unk38.x, -lbl_6_bss_EF10[0].unk38.z);
        step = (u16)(angle - lbl_6_bss_109D0.angle - 0x8000);
        if (step != 0)
        {
            if (step < 0)
                step = step / 2 - 1;
            else
                step = step / 2 + 1;
            if (step < -60)
                step = -60;
            else if (step > 60)
                step = 60;
            else if (step < 16 && step > 0)
                step = 16;
            else if (step > -16 && step < 0)
                step = -16;
            diff = angle - lbl_6_bss_66 - lbl_6_bss_68;
            if (abs(diff) < 0x2000)
                lbl_6_bss_F5D8.stickX = step;
            else if (abs(diff) > 0x6000)
                lbl_6_bss_F5D8.stickX = -step;
            else if (diff > 0x1000)
                lbl_6_bss_F5D8.stickY = step;
            else if (diff < -0x1000)
                lbl_6_bss_F5D8.stickY = -step;
            moved = 1;
        }
        camera_apply_viewport_if_changed(0);
        mtxa_from_mtxb();
        p.x = lbl_6_bss_109D0.aimX;
        p.y = 0.5f;
        p.z = lbl_6_bss_109D0.aimZ;
        g_math_unk17(&p, &scr1, cameras[0].sub28.view.tanHalfFov, cameras[0].sub28.view.aspect);
        p.x = lbl_6_bss_109D0.aim2X;
        p.z = lbl_6_bss_109D0.aim2Z;
        g_math_unk17(&p, &v, cameras[0].sub28.view.tanHalfFov, cameras[0].sub28.view.aspect);
        /* step now holds the screen angle of the shot line */
        step = math_atan2(scr1.x - v.x, scr1.y - v.y);
        math_sqrt(mathutil_sum_of_sq_2(scr1.x - v.x, scr1.y - v.y));
        /* angle now holds the turn threshold for the view tilt */
        if (lbl_6_bss_6C < 15.0f)
            angle = 0x400;
        else if (lbl_6_bss_6C < 30.0f)
            angle = 0x200;
        else
            angle = 0x100;
        if (v.z > 0.0f || scr1.z > 0.0f)
        {
            lbl_6_bss_F5D8.substickX = 60;
            lbl_6_bss_F5D8.substickY = -60;
            moved = 1;
        }
        else if (abs(step) > angle && fabs(scr1.x - v.x) > 4.0)
        {
            if (abs(step) < 0x2000)
            {
                if (v.x > 32.0f && v.x < 608.0f && v.y > 32.0f && v.y < 448.0f)
                    lbl_6_bss_F5D8.substickY = 60;
                else if (v.x < 0.0f || v.x > 640.0f || v.y < 0.0f || v.y > 480.0f)
                    lbl_6_bss_F5D8.substickY = -60;
            }
            if (step < 0)
                step = step / 32 - 1;
            else
                step = step / 32 + 1;
            if (step < -60)
                step = -60;
            else if (step > 60)
                step = 60;
            lbl_6_bss_F5D8.substickX = step;
            moved = 1;
        }
        if ((moved == 0 || lbl_6_bss_30 > 900) && lbl_6_bss_F == 0)
            lbl_6_bss_F5D8.button = PAD_BUTTON_A;
        else
            lbl_6_bss_F5D8.button = 0;
    }
    else
    {
        /* power gauge: release when it reaches the planned power */
        float gauge;
        u16 button;

        if (lbl_6_bss_D == 9 && lbl_1_bss_176A == 1)
            gauge = lbl_6_bss_50;
        else
            gauge = lbl_6_bss_4C;
        if (fabs(gauge - lbl_6_bss_109D0.power) < 3e-06f + slack)
            button = PAD_BUTTON_A;
        else
            button = 0;
        lbl_6_bss_F5D8.button = button;
        if ((lbl_6_bss_5C == 0 && lbl_6_bss_109D0.unkE != 0) || (lbl_6_bss_5C != 0 && lbl_6_bss_109D0.unkE == 0))
            lbl_6_bss_F5D8.button |= PAD_BUTTON_Y;
    }
}

/* Plans the CPU's shot at the start of a turn, for the current game phase. */
void fn_6_2E708(void)
{
    if (lbl_6_bss_E == 13)
    {
        fn_6_2E844();
        return;
    }
    switch (lbl_6_bss_D)
    {
    case 13:
        fn_6_2E78C();
        break;
    case 9:
        fn_6_2E8B0();
        break;
    case 15:
        fn_6_2E9C8();
        break;
    }
}

/* Plan for the break: a random spot along the head string, full power. */
void fn_6_2E78C(void)
{
    lbl_6_bss_109D0.targetZ = 2.0f * (10.05942f * ((float)rand() / 32767.0f)) - 10.05942f;
    lbl_6_bss_109D0.targetX = 0.0f;
    lbl_6_bss_109D0.angle = 0;
    lbl_6_bss_109D0.power = 1.0f;
    lbl_6_bss_109D0.unkE = 1;
}

/* Default plan: centre spot, full power. */
void fn_6_2E844(void)
{
    lbl_6_bss_109D0.targetZ = 0.0f;
    lbl_6_bss_109D0.targetX = 0.0f;
    lbl_6_bss_109D0.angle = 0;
    lbl_6_bss_109D0.power = 1.0f;
    lbl_6_bss_109D0.unkE = 1;
}

/* Plan for a power-gauge phase: power 0.7, off by a skill-dependent amount either way. */
void fn_6_2E8B0(void)
{
    float error;

    lbl_6_bss_109D0.targetX = 0.0f;
    lbl_6_bss_109D0.targetZ = 0.0f;
    error = 0.21428572f * (0.2f * (15 - lbl_6_bss_109D0.level))
          - 0.21428572f * (0.1f * (15 - lbl_6_bss_109D0.level));
    if (rand() & 1)
        error = -error;
    lbl_6_bss_109D0.power = 0.7f + error;
    lbl_6_bss_109D0.unkE = 0;
}

#define CPU_OBJ lbl_6_bss_EF10[lbl_6_bss_5D]  /* the ball the CPU means to hit (lbl_6_bss_5D) */

/* Shot planner: for the player's strategy, tries pocket shots, combination shots and bank
   shots (the table mirrored at each cushion), runs the ball simulation (fn_6_1508C) on a copy
   of the balls for each candidate, and stores the chosen angle, aim points and power in
   lbl_6_bss_109D0. Then spoils the angle a bit according to the skill level. */
void fn_6_2E9C8(void)
{
    struct BilliardsBall backup[16];
    int i;
    int j;
    int frames;
    int k;
    int cushion;
    int mode;
    int m;
    int targetBall;
    s16 best;
    /* target kinds tried in order, per strategy (lbl_6_bss_A80[].unk2):
       0 pockets, 1 other balls, 2 break-like shots around the object ball, 3 the ball to hit
       first; -1 none */
    s32 modes[4][4] = {
        {0, 1, 2, -1},
        {0, 1, 2, -1},
        {3, 0, 1, 2},
        {0, 1, 2, -1},
    };
    int usedCushion = 0;
    Vec bestContact = {0.0f, 0.0f, 0.0f};
    Vec bestTarget = {0.0f, 0.0f, 0.0f};
    Vec dir;
    Vec aim;
    Vec contact;
    Vec target;
    s8 outside;
    int n;
    float cz;
    float cx;
    float sz;
    float sx;
    float dot;
    float bestDot;
    float savedDot;
    float dist;
    float objX;
    float objZ;
    float mx;
    float mz;
    float entry;  /* how squarely the object ball enters the pocket */
    s16 jitter;
    s16 maxJitter;

    dist = 0.0f;
    bestDot = -1.0f;
    best = -1;
    dot = 0.0f;
    savedDot = 0.0f;
#ifndef __MWERKS__
    target.x = target.y = target.z = 0.0f;  /* PC: mode 2 normalizes it before it is set (below) */
#endif
    targetBall = fn_6_316FC();
    if (CPU_OBJ.pos.x > 21.181581f || CPU_OBJ.pos.x < -21.181581f
     || CPU_OBJ.pos.z > 10.05942f || CPU_OBJ.pos.z < -10.05942f)
        outside = 1;
    else
        outside = 0;

    for (m = 0; m < 4; m++)
    {
        mode = modes[lbl_6_bss_A80[lbl_1_bss_176A].unk2][m];
        if (mode == -1 || (mode == 3 && targetBall == -1))
            continue;
        for (k = 0; k < 5; k++)
        {
            /* the table mirrored at cushion k: x' = cx + sx * (x - cx), z' = cz + sz * (z - cz) */
            if (outside)
            {
                cx = 0.0f;
                cz = 0.0f;
                sx = 1.0f;
                sz = 1.0f;
                cushion = 0;
            }
            else if (lbl_6_bss_A80[lbl_1_bss_176A].unk2 == 1)
            {
                switch (k)
                {
                case 0:
                    cx = 21.18258f;
                    cz = 0.0f;
                    sx = -1.0f;
                    sz = 1.0f;
                    cushion = 1;
                    break;
                case 1:
                    cx = -21.18258f;
                    cz = 0.0f;
                    sx = -1.0f;
                    sz = 1.0f;
                    cushion = 2;
                    break;
                case 2:
                    cx = 0.0f;
                    cz = 10.06042f;
                    sx = 1.0f;
                    sz = -1.0f;
                    cushion = 3;
                    break;
                case 3:
                    cx = 0.0f;
                    cz = -10.06042f;
                    sx = 1.0f;
                    sz = -1.0f;
                    cushion = 4;
                    break;
                case 4:
                default:
                    cx = 0.0f;
                    cz = 0.0f;
                    sx = 1.0f;
                    sz = 1.0f;
                    cushion = 0;
                    break;
                }
            }
            else
            {
                switch (k)
                {
                case 0:
                    cx = 0.0f;
                    cz = 0.0f;
                    sx = 1.0f;
                    sz = 1.0f;
                    cushion = 0;
                    break;
                case 1:
                    cx = 21.18258f;
                    cz = 0.0f;
                    sx = -1.0f;
                    sz = 1.0f;
                    cushion = 1;
                    break;
                case 2:
                    cx = -21.18258f;
                    cz = 0.0f;
                    sx = -1.0f;
                    sz = 1.0f;
                    cushion = 2;
                    break;
                case 3:
                    cx = 0.0f;
                    cz = 10.06042f;
                    sx = 1.0f;
                    sz = -1.0f;
                    cushion = 3;
                    break;
                case 4:
                default:
                    cx = 0.0f;
                    cz = -10.06042f;
                    sx = 1.0f;
                    sz = -1.0f;
                    cushion = 4;
                    break;
                }
            }

            if (mode == 0)
                n = 6;
            else if (mode == 1)
                n = lbl_6_bss_20 - 1;
            else if (mode == 2)
                n = 3;
            else
                n = 1;

            for (i = 0; i < n; i++)
            {
                /* where the object ball should go */
                switch (mode)
                {
                case 0:
                    target.x = cx + sx * (lbl_6_rodata_820[i].pos.x + lbl_6_rodata_820[i].dirX * lbl_6_rodata_820[i].radius - cx);
                    target.y = 0.0f;
                    target.z = cz + sz * (lbl_6_rodata_820[i].pos.z + lbl_6_rodata_820[i].dirZ * lbl_6_rodata_820[i].radius - cz);
                    break;
                case 1:
                    j = lbl_6_bss_20 - 1 - i;
                    if (lbl_6_bss_EF10[j].flags != 1 || j == lbl_6_bss_5D)
                        continue;
                    target.x = cx + sx * (lbl_6_bss_EF10[j].pos.x - cx);
                    target.y = 0.0f;
                    target.z = cz + sz * (lbl_6_bss_EF10[j].pos.z - cz);
                    break;
                case 3:
                    target.x = cx + sx * (lbl_6_bss_EF10[targetBall].pos.x - cx);
                    target.y = 0.0f;
                    target.z = cz + sz * (lbl_6_bss_EF10[targetBall].pos.z - cz);
                    break;
                case 2:
                default:
                    /* straight on, or slightly to either side */
                    objX = cx + sx * (CPU_OBJ.pos.x - cx);
                    objZ = cz + sz * (CPU_OBJ.pos.z - cz);
                    dir.x = objX - lbl_6_bss_EF10[0].pos.x;
                    dir.y = 0.0f;
                    dir.z = objZ - lbl_6_bss_EF10[0].pos.z;
                    vec_normalize_len(&target);  /* (sic: not dir) */
                    switch (i)
                    {
                    case 0:
                        target.x = objX + 0.01f * dir.x;
                        target.z = objZ + 0.01f * dir.z;
                        break;
                    case 1:
                        target.x = 0.002f * dir.x + (objX + 0.01f * dir.z);
                        target.z = 0.002f * dir.z + (objZ - 0.01f * dir.x);
                        break;
                    case 2:
                    default:
                        target.x = 0.002f * dir.x + (objX - 0.01f * dir.z);
                        target.z = 0.002f * dir.z + (objZ + 0.01f * dir.x);
                        break;
                    }
                    break;
                }

                /* where the cue ball must touch the object ball */
                objX = cx + sx * (CPU_OBJ.pos.x - cx);
                objZ = cz + sz * (CPU_OBJ.pos.z - cz);
                dir.x = target.x - objX;
                dir.y = 0.0f;
                dir.z = target.z - objZ;
                vec_normalize_len(&dir);
                contact.x = objX - 2.0f * (0.5f * dir.x);
                contact.y = 0.5f;
                contact.z = objZ - 2.0f * (0.5f * dir.z);
                mx = (contact.x + cx * sx - cx) / sx;
                mz = (contact.z + cz * sz - cz) / sz;
                if (mx < -21.18258f || mx > 21.18258f || mz < -10.06042f || mz > 10.06042f)
                    continue;
                /* room for the cue ball there */
                for (j = 1; j < lbl_6_bss_20; j++)
                {
                    if (j == lbl_6_bss_5D || lbl_6_bss_EF10[j].flags != 1)
                        continue;
                    mx = cx + sx * (lbl_6_bss_EF10[j].pos.x - cx);
                    mz = cz + sz * (lbl_6_bss_EF10[j].pos.z - cz);
                    if (mathutil_sum_of_sq_2(contact.x - mx, contact.z - mz) < 1.0f)
                        break;
                }
                if (j != lbl_6_bss_20)
                    continue;
                /* nothing between the object ball and its target */
                if (mode != 2)
                {
                    for (j = 1; j < lbl_6_bss_20; j++)
                    {
                        if (j == lbl_6_bss_5D || lbl_6_bss_EF10[j].flags != 1)
                            continue;
                        if (mode == 1 && j == lbl_6_bss_20 - 1 - i)
                            continue;
                        if (mode == 3 && j == targetBall)
                            continue;
                        mx = cx + sx * (lbl_6_bss_EF10[j].pos.x - cx);
                        mz = cz + sz * (lbl_6_bss_EF10[j].pos.z - cz);
                        if (fn_1_10E394(objX, objZ, target.x, target.z, mx, mz) < 1.0f)
                            break;
                    }
                    if (j != lbl_6_bss_20)
                        continue;
                }
                /* nothing between the cue ball and the contact point (real and mirrored balls) */
                for (j = 1; j < lbl_6_bss_20; j++)
                {
                    if (lbl_6_bss_EF10[j].flags != 1)
                        continue;
                    if ((cushion != 0 || j != lbl_6_bss_5D)
                     && fn_1_10E394(contact.x, contact.z, lbl_6_bss_EF10[0].pos.x, lbl_6_bss_EF10[0].pos.z,
                                    lbl_6_bss_EF10[j].pos.x, lbl_6_bss_EF10[j].pos.z) < 1.000003f)
                        break;
                    mx = cx + sx * (lbl_6_bss_EF10[j].pos.x - cx);
                    mz = cz + sz * (lbl_6_bss_EF10[j].pos.z - cz);
                    if (cushion != 0 && j != lbl_6_bss_5D
                     && fn_1_10E394(contact.x, contact.z, lbl_6_bss_EF10[0].pos.x, lbl_6_bss_EF10[0].pos.z, mx, mz) < 1.000003f)
                        break;
                }
                if (j != lbl_6_bss_20)
                    continue;
                /* a bank shot must not pass over a pocket */
                if (cushion > 0)
                {
                    for (j = 0; j < 6; j++)
                    {
                        if (fn_1_10E394(contact.x, contact.z, lbl_6_bss_EF10[0].pos.x, lbl_6_bss_EF10[0].pos.z,
                                        lbl_6_rodata_820[j].pos.x, lbl_6_rodata_820[j].pos.z) < 2.0f * lbl_6_rodata_820[j].radius)
                            break;
                    }
                    if (j != 6)
                        continue;
                }
                mx = lbl_6_bss_EF10[0].pos.x;
                mz = lbl_6_bss_EF10[0].pos.z;
                aim.x = contact.x - mx;
                aim.y = 0.0f;
                aim.z = contact.z - mz;
                vec_normalize_len(&aim);
                if (mode != 2)
                {
                    /* cut angle under 80 degrees */
                    dot = mathutil_vec_dot_prod(&aim, &dir);
                    if (dot < 0.17364818f)
                        continue;
                }
                /* try it: the cue ball must not be pocketed */
                memcpy_handler(backup, lbl_6_bss_EF10, lbl_6_bss_20 * sizeof(struct BilliardsBall));
                lbl_6_bss_EF10[0].unk38.x = 1.5f * aim.x;
                lbl_6_bss_EF10[0].unk38.z = 1.5f * aim.z;
                if (lbl_6_bss_A80[lbl_1_bss_176A].unk2 == 3 || mode != 0)
                    frames = 360;
                else if (dot > 0.984807753012208)
                    frames = 21;
                else if (dot > 0.8660254f)
                    frames = 45;
                else if (dot > 0.34202015f)
                    frames = 180;
                else
                    frames = 360;
                if (lbl_6_bss_109D0.level < 11)
                    frames /= 2;
                for (j = 0; j < frames; j++)
                {
                    lbl_6_bss_48 = -1;
                    lbl_6_bss_4 = 0;
                    fn_6_1508C(0);
                    if (lbl_6_bss_EF10[0].flags != 1)
                        break;
                }
                memcpy_handler(lbl_6_bss_EF10, backup, lbl_6_bss_20 * sizeof(struct BilliardsBall));
                if (j != frames)
                    continue;
                if (mode == 0)
                {
                    /* pocket shots: the one entering its pocket most squarely and the most direct cut */
                    aim.x = sx * -lbl_6_rodata_820[i].dirX;
                    aim.y = 0.0f;
                    aim.z = sz * -lbl_6_rodata_820[i].dirZ;
                    entry = mathutil_vec_dot_prod(&aim, &dir);
                    if (entry > 0.25881904f && dot > bestDot)
                    {
                        bestDot = dot;
                        best = i;
                        bestContact = contact;
                        bestTarget = target;
                        savedDot = dot;
                    }
                    continue;
                }
                best = i;
                bestContact = contact;
                bestTarget = target;
                break;
            }

            if (best > -1)
            {
                lbl_6_bss_109D0.angle = math_atan2(bestContact.x - lbl_6_bss_EF10[0].pos.x, bestContact.z - lbl_6_bss_EF10[0].pos.z);
                {
                    float dz = bestContact.z - lbl_6_bss_EF10[0].pos.z;
                    entry = bestContact.x - lbl_6_bss_EF10[0].pos.x; /* entry reused as dx (dead here) */
                    entry *= entry;
                    dist = math_sqrt(__fmadds(dz, dz, entry));
                }
                usedCushion = cushion;
                if (mode == 0)
                {
                    float dz = bestTarget.z - bestContact.z;
                    entry = bestTarget.x - bestContact.x;
                    entry *= entry;
                    dist += math_sqrt(__fmadds(dz, dz, entry));
                }
                lbl_6_bss_109D0.aimX = bestContact.x;
                lbl_6_bss_109D0.aimZ = bestContact.z;
                lbl_6_bss_109D0.aim2X = bestTarget.x;
                lbl_6_bss_109D0.aim2Z = bestTarget.z;
                /* fold mirrored points back onto the table */
                if (lbl_6_bss_109D0.aimX > 21.18258f)
                    lbl_6_bss_109D0.aimX = 21.18258f - (lbl_6_bss_109D0.aimX - 21.18258f);
                if (lbl_6_bss_109D0.aimX < -21.18258f)
                    lbl_6_bss_109D0.aimX = -(21.18258f + lbl_6_bss_109D0.aimX) - 21.18258f;
                if (lbl_6_bss_109D0.aimZ > 10.06042f)
                    lbl_6_bss_109D0.aimZ = 10.06042f - (lbl_6_bss_109D0.aimZ - 10.06042f);
                if (lbl_6_bss_109D0.aimZ < -10.06042f)
                    lbl_6_bss_109D0.aimZ = -(10.06042f + lbl_6_bss_109D0.aimZ) - 10.06042f;
                if (lbl_6_bss_109D0.aim2X > 21.18258f)
                    lbl_6_bss_109D0.aim2X = 21.18258f - (lbl_6_bss_109D0.aim2X - 21.18258f);
                if (lbl_6_bss_109D0.aim2X < -21.18258f)
                    lbl_6_bss_109D0.aim2X = -(21.18258f + lbl_6_bss_109D0.aim2X) - 21.18258f;
                if (lbl_6_bss_109D0.aim2Z > 10.06042f)
                    lbl_6_bss_109D0.aim2Z = 10.06042f - (lbl_6_bss_109D0.aim2Z - 10.06042f);
                if (lbl_6_bss_109D0.aim2Z < -10.06042f)
                    lbl_6_bss_109D0.aim2Z = -(10.06042f + lbl_6_bss_109D0.aim2Z) - 10.06042f;
                lbl_6_bss_109D0.targetX = bestContact.x;
                lbl_6_bss_109D0.targetZ = bestContact.z;
                goto found;
            }
        }
    }
found:
    if (m == 4 && k == 5)
    {
        /* nothing found: random directions until one hits the object ball first */
        j = 0;
        do
        {
            dir.x = 2.0f * ((float)rand() / 32767.0f) - 1.0f;
            dir.y = 0.0f;
            dir.z = 2.0f * ((float)rand() / 32767.0f) - 1.0f;
            vec_normalize_len(&dir);
            memcpy_handler(backup, lbl_6_bss_EF10, lbl_6_bss_20 * sizeof(struct BilliardsBall));
            lbl_6_bss_EF10[0].unk38.x = 1.5f * dir.x;
            lbl_6_bss_EF10[0].unk38.z = 1.5f * dir.z;
            lbl_6_bss_EF10[0].rot.x = 0.0f;
            lbl_6_bss_EF10[0].rot.y = 0.0f;
            lbl_6_bss_EF10[0].rot.z = 0.0f;
            lbl_6_bss_EF10[0].rot.w = 1.0f;
            while (1)
            {
                lbl_6_bss_48 = 0;
                lbl_6_bss_4 = 0;
                if (++j > 1000)
                    break;
                fn_6_1508C(0);
                vec_normalize_len(&lbl_6_bss_EF10[0].unk38);
                if (lbl_6_bss_48 == 2)
                {
                    /* first ball hit: the first one moving */
                    for (i = 1; i < lbl_6_bss_20; i++)
                    {
                        if (mathutil_vec_sq_len(&lbl_6_bss_EF10[i].unk38) > 1.1920929e-07f)
                            break;
                    }
                    if (i == lbl_6_bss_5D)
                        j = -1;
                    break;
                }
                lbl_6_bss_EF10[0].unk38.x *= 1.5f;
                lbl_6_bss_EF10[0].unk38.z *= 1.5f;
            }
            memcpy_handler(lbl_6_bss_EF10, backup, lbl_6_bss_20 * sizeof(struct BilliardsBall));
        } while (j != -1 && j <= 1000);
        lbl_6_bss_109D0.angle = math_atan2(dir.x, dir.z);
        lbl_6_bss_109D0.aimX = lbl_6_bss_EF10[0].pos.x + dir.x;
        lbl_6_bss_109D0.aimZ = lbl_6_bss_EF10[0].pos.z + dir.z;
        lbl_6_bss_109D0.aim2X = lbl_6_bss_EF10[0].pos.x + 2.0f * dir.x;
        lbl_6_bss_109D0.aim2Z = lbl_6_bss_EF10[0].pos.z + 2.0f * dir.z;
        lbl_6_bss_109D0.targetX = 0.0f;
        lbl_6_bss_109D0.targetZ = 0.0f;
        lbl_6_bss_109D0.power = 1.0f;
        lbl_6_bss_109D0.unkE = 0;
    }
    else if (mode == 0)
    {
        /* power from the distance, more for thinner cuts */
        float d;

        if (usedCushion != 0)
            d = dist *= 1.0526316f;
        else
            d = dist;
        if (savedDot > 0.984807753012208)
            lbl_6_bss_109D0.power = 0.4f + 0.005f * d;
        else if (savedDot > 0.8660254f)
            lbl_6_bss_109D0.power = 0.4f + 0.006666667f * d;
        else if (savedDot > 0.70710677f)
            lbl_6_bss_109D0.power = 0.4f + 0.01f * d;
        else if (savedDot > 0.5f)
            lbl_6_bss_109D0.power = 0.4f + 0.013333334f * d;
        else if (savedDot > 0.34202015f)
            lbl_6_bss_109D0.power = 0.4f + 0.025f * d;
        else if (savedDot > 0.25881904f)
            lbl_6_bss_109D0.power = 0.4f + 0.1f * d;
        else
            lbl_6_bss_109D0.power = 2.0f;
        if (lbl_6_bss_109D0.power > 1.0f)
        {
            lbl_6_bss_109D0.power = 1.0f;
            lbl_6_bss_109D0.unkE = 1;
        }
        else
            lbl_6_bss_109D0.unkE = 0;
    }
    else if (lbl_6_bss_C != 3)
    {
        lbl_6_bss_109D0.power = 1.0f;
        if (lbl_6_bss_109D0.level >= 12)
            lbl_6_bss_109D0.unkE = 1;
        else
            lbl_6_bss_109D0.unkE = 0;
    }
    else
    {
        lbl_6_bss_109D0.unkE = 0;
        lbl_6_bss_109D0.power = 0.4f + 0.005f * dist;
    }
    if (lbl_6_bss_A80[lbl_1_bss_176A].unk2 == 3)
    {
        lbl_6_bss_109D0.power = 1.0f;
        lbl_6_bss_109D0.unkE = 1;
    }

    if ((m != 4 || k != 5) && lbl_6_bss_109D0.level != 15)
    {
        /* miss on purpose: a random angle error, smaller for better players, kept only if
           the cue ball still hits the object ball first */
        maxJitter = 64;
        j = 0;
        do
        {
            jitter = (rand() & 0x7FFF) % ((16 - lbl_6_bss_109D0.level) * 16) - (16 - lbl_6_bss_109D0.level) * 16 / 2;
            if (jitter > 64)
                jitter = 64;
            else if (jitter < -64)
                jitter = -64;
            if (lbl_1_bss_176A == 2 && lbl_6_bss_A80[1 - lbl_1_bss_176A].unk6 == 0
             && lbl_6_bss_109D0.level < 10 && lbl_6_bss_5D == 9)
            {
                if (jitter < 0)
                    jitter = -maxJitter;
                else
                    jitter = maxJitter;
                maxJitter--;
            }
            g_math_sin_cos_wrapper(jitter + lbl_6_bss_109D0.angle, &dir.x, &dir.z);
            memcpy_handler(backup, lbl_6_bss_EF10, lbl_6_bss_20 * sizeof(struct BilliardsBall));
            lbl_6_bss_EF10[0].unk38.x = 1.5f * dir.x;
            lbl_6_bss_EF10[0].unk38.z = 1.5f * dir.z;
            lbl_6_bss_EF10[0].rot.x = 0.0f;
            lbl_6_bss_EF10[0].rot.y = 0.0f;
            lbl_6_bss_EF10[0].rot.z = 0.0f;
            lbl_6_bss_EF10[0].rot.w = 1.0f;
            while (1)
            {
                lbl_6_bss_48 = 0;
                lbl_6_bss_4 = 0;
                if (++j > 1000)
                    break;
                fn_6_1508C(0);
                vec_normalize_len(&lbl_6_bss_EF10[0].unk38);
                if (lbl_6_bss_48 == 2)
                {
                    for (i = 1; i < lbl_6_bss_20; i++)
                    {
                        if (mathutil_vec_sq_len(&lbl_6_bss_EF10[i].unk38) > 1.1920929e-07f)
                            break;
                    }
                    if (i == lbl_6_bss_5D)
                        j = -j;
                    break;
                }
                lbl_6_bss_EF10[0].unk38.x *= 1.5f;
                lbl_6_bss_EF10[0].unk38.z *= 1.5f;
            }
            memcpy_handler(lbl_6_bss_EF10, backup, lbl_6_bss_20 * sizeof(struct BilliardsBall));
        } while (j >= 0 && j <= 1000);
        lbl_6_bss_109D0.angle += jitter;
    }
}

/* Ball in hand: picks where the CPU puts the cue ball (behind the object ball, lined up with
   a pocket or the target ball), stores it in targetX/Z and puts the cue ball back. */
void fn_6_305E8(void)
{
    Vec target;
    Vec cuePos;
    Vec bestTarget;
    Vec dir;
    Vec v;
    Vec p;
    float bestDot;
    float dot;
    int i;
    int j;
    int pass;
    int best;
    int start;
    float dx;
    float dz;
    s8 kitchen;
    s8 b;

    start = 0;
    if (lbl_6_bss_C == 3 && lbl_6_bss_26 == 1)
        start = 1;
    kitchen = start;
    lbl_6_bss_EF10[0].flags = 1;
    lbl_6_bss_EF10[0].pos.y = 0.5f;
    if (lbl_6_bss_A80[lbl_1_bss_176A].unk3 == 0)
    {
        if (kitchen)
        {
            lbl_6_bss_EF10[0].pos.x = -11.1209f;
            lbl_6_bss_EF10[0].pos.z = 0.0f;
        }
        else
        {
            lbl_6_bss_EF10[0].pos.x = 0.0f;
            lbl_6_bss_EF10[0].pos.z = 0.0f;
        }
    }

    if ((lbl_6_bss_A80[lbl_1_bss_176A].unk2 == 2 && (lbl_6_bss_C == 0 || lbl_6_bss_C == 1) && lbl_6_bss_5D < 9)
     || (lbl_6_bss_C == 2 && lbl_6_bss_5D < 15)
     || (lbl_6_bss_C == 3 && lbl_6_bss_5D != 8))
        start = -1;
    else
        start = 0;
    pass = start;
    /* pass -1: aim through the target ball; 0: into a pocket with a clear path; 1: any pocket */
    for (; pass < 2; pass++)
    {
        best = -1;
        bestDot = -1.0f;
        for (i = 0; i < 6; i++)
        {
            if (pass <= 0)
            {
                if (pass == -1)
                {
                    b = fn_6_316FC();
                    if (b == -1)
                        continue;
                    target.x = lbl_6_bss_EF10[b].pos.x;
                    target.z = lbl_6_bss_EF10[b].pos.z;
                }
                else
                {
                    target.x = lbl_6_rodata_820[i].pos.x + lbl_6_rodata_820[i].dirX * lbl_6_rodata_820[i].radius;
                    target.z = lbl_6_rodata_820[i].pos.z + lbl_6_rodata_820[i].dirZ * lbl_6_rodata_820[i].radius;
                }
                for (j = 1; j < lbl_6_bss_20 + pass; j++)
                {
                    if (j != lbl_6_bss_5D && lbl_6_bss_EF10[j].flags == 1
                     && fn_1_10E394(CPU_OBJ.pos.x, CPU_OBJ.pos.z, target.x, target.z,
                                    lbl_6_bss_EF10[j].pos.x, lbl_6_bss_EF10[j].pos.z) < 1.005f)
                        break;
                }
            }
            if (j != lbl_6_bss_20 + pass && pass != 1)
                continue;
            dir.x = CPU_OBJ.pos.x - target.x;
            dir.y = 0.0f;
            dir.z = CPU_OBJ.pos.z - target.z;
            vec_normalize_len(&dir);
            cuePos.x = 2.01f * (0.5f * dir.x) + CPU_OBJ.pos.x;
            cuePos.y = 0.5f;
            cuePos.z = 2.01f * (0.5f * dir.z) + CPU_OBJ.pos.z;
            if (cuePos.x > 21.181581f || cuePos.x < -21.181581f || cuePos.z > 10.05942f || cuePos.z < -10.05942f)
                continue;
            for (j = 1; j < lbl_6_bss_20 + pass; j++)
            {
                if (j != lbl_6_bss_5D && lbl_6_bss_EF10[j].flags == 1
                 && math_sqrt(mathutil_sum_of_sq_2(cuePos.x - lbl_6_bss_EF10[j].pos.x, cuePos.z - lbl_6_bss_EF10[j].pos.z)) < 1.005f)
                    break;
            }
            if (pass == -1)
            {
                bestTarget = target;
                best = 0;
            }
            if (j != lbl_6_bss_20 + pass)
                continue;
            v.x = lbl_6_rodata_820[i].dirX;
            v.y = 0.0f;
            v.z = lbl_6_rodata_820[i].dirZ;
            dot = mathutil_vec_dot_prod(&dir, &v);
            if (dot < 0.34202015f)
                continue;
            /* prefer shots pointing towards the table centre (the foot spot in the kitchen game) */
            if (kitchen)
                v.x = -16.15124073944092 - CPU_OBJ.pos.x;
            else
                v.x = -CPU_OBJ.pos.x;
            v.z = -CPU_OBJ.pos.z;
            vec_normalize_len(&v);
            dot = mathutil_vec_dot_prod(&dir, &v);
            if (dot > bestDot)
            {
                best = i;
                bestDot = dot;
                bestTarget = target;
            }
        }
        if (best != -1)
            break;
    }

    if (best == -1)
    {
        /* nothing lined up: any free spot right next to the object ball */
        for (i = 0; i < 0x10000; i += 100)
        {
            g_math_sin_cos_wrapper(i, &dir.x, &dir.z);
            dir.x *= 1.005f;
            dir.z *= 1.005f;
            cuePos.x = dir.x + CPU_OBJ.pos.x;
            cuePos.z = dir.z + CPU_OBJ.pos.z;
            for (j = 1; j < lbl_6_bss_20; j++)
            {
                if (lbl_6_bss_5D != j && lbl_6_bss_EF10[j].flags == 1
                 && math_sqrt(mathutil_sum_of_sq_2(cuePos.x - lbl_6_bss_EF10[j].pos.x, cuePos.z - lbl_6_bss_EF10[j].pos.z)) < 1.005f)
                    break;
            }
            if (j == lbl_6_bss_20)
                break;
        }
        /* (sic: a free spot found is thrown away, the centre spot used instead) */
        if (i == 0x10000)
        {
            lbl_6_bss_EF10[0].pos.x = cuePos.x;
            lbl_6_bss_EF10[0].pos.z = cuePos.z;
        }
        else
        {
            lbl_6_bss_EF10[0].pos.x = 0.0f;
            lbl_6_bss_EF10[0].pos.z = 0.0f;
        }
    }
    else
    {
        p.x = kitchen ? -16.151241f : 0.0f;
        p.y = p.z = 0.0f;
        dir.x = CPU_OBJ.pos.x - bestTarget.x;
        dir.y = 0.0f;
        dir.z = CPU_OBJ.pos.z - bestTarget.z;
        vec_normalize_len(&dir);
        v.x = 2.0f * (24.866955f * dir.x) + CPU_OBJ.pos.x;
        v.y = 0.0f;
        v.z = 2.0f * (24.866955f * dir.z) + CPU_OBJ.pos.z;
        target.x = 2.01f * (0.5f * dir.x) + CPU_OBJ.pos.x;
        target.y = 0.0f;
        target.z = 2.01f * (0.5f * dir.z) + CPU_OBJ.pos.z;
        /* the point of the shot line closest to the spot, if clear */
        if (fn_1_10EA30(&p, &target, &v, &cuePos) != 0 && cuePos.z < 10.05942f && cuePos.z > -10.05942f)
        {
            for (i = 0; i < lbl_6_bss_20; i++)
            {
                if (i != lbl_6_bss_5D && lbl_6_bss_EF10[i].flags == 1
                 && fn_1_10E394(target.x, target.z, cuePos.x, cuePos.z,
                                lbl_6_bss_EF10[i].pos.x, lbl_6_bss_EF10[i].pos.z) < 1.0025f)
                    break;
            }
            if (i == lbl_6_bss_20)
            {
                lbl_6_bss_EF10[0].pos.x = cuePos.x;
                lbl_6_bss_EF10[0].pos.z = cuePos.z;
                goto placed;
            }
        }
        /* else up to 5 ball diameters behind the object ball, nearest last */
        for (i = 5; i > 0; i--)
        {
            lbl_6_bss_EF10[0].pos.x = CPU_OBJ.pos.x + 2.005f * (0.5f * dir.x) * i;
            lbl_6_bss_EF10[0].pos.z = CPU_OBJ.pos.z + 2.005f * (0.5f * dir.z) * i;
            if (lbl_6_bss_EF10[0].pos.x > 21.181581f || lbl_6_bss_EF10[0].pos.x < -21.181581f
             || lbl_6_bss_EF10[0].pos.z > 10.05942f || lbl_6_bss_EF10[0].pos.z < -10.05942f)
                continue;
            for (j = 1; j < lbl_6_bss_20; j++)
            {
                if (j != lbl_6_bss_5D && lbl_6_bss_EF10[j].flags == 1
                 && fn_1_10E394(lbl_6_bss_EF10[0].pos.x, lbl_6_bss_EF10[0].pos.z, CPU_OBJ.pos.x, CPU_OBJ.pos.z,
                                lbl_6_bss_EF10[j].pos.x, lbl_6_bss_EF10[j].pos.z) < 1.005f)
                    break;
            }
            if (j == lbl_6_bss_20)
                break;
        }
    }
placed:
    if (kitchen && lbl_6_bss_EF10[0].pos.x > -11.120899981689455)
    {
        /* must stay in the kitchen: push it back behind the head string, clear of the balls */
        lbl_6_bss_EF10[0].pos.x = -11.1209f;
        do
        {
            for (i = 1; i < lbl_6_bss_20; i++)
            {
                dx = lbl_6_bss_EF10[i].pos.x - lbl_6_bss_EF10[0].pos.x;
                dz = lbl_6_bss_EF10[i].pos.z - lbl_6_bss_EF10[0].pos.z;
                /* squared distance, dz kept for the push-back offset */
                dx = dx * dx;
                dx = __fmadds(dz, dz, dx);
                if (dx < 1.0f)
                {
                    lbl_6_bss_EF10[0].pos.x = lbl_6_bss_EF10[i].pos.x - math_sqrt(1.010025f - dz * dz);
                    if (lbl_6_bss_EF10[0].pos.x > lbl_6_bss_EF10[i].pos.x - 3e-06f)
                        lbl_6_bss_EF10[0].pos.x = lbl_6_bss_EF10[i].pos.x - 0.01f;
                    break;
                }
            }
        } while (i != lbl_6_bss_20);
    }
    lbl_6_bss_109D0.targetX = lbl_6_bss_EF10[0].pos.x;
    lbl_6_bss_109D0.targetZ = lbl_6_bss_EF10[0].pos.z;
    if (kitchen)
    {
        lbl_6_bss_EF10[0].pos.x = -11.1209f;
        lbl_6_bss_EF10[0].pos.z = 0.0f;
    }
    else
    {
        lbl_6_bss_EF10[0].pos.x = 0.0f;
        lbl_6_bss_EF10[0].pos.z = 0.0f;
    }
    /* the start position for sliding it there: clear of the balls */
    do
    {
        pass = 0;
        for (i = 1; i < lbl_6_bss_20; i++)
        {
            if (lbl_6_bss_EF10[i].flags == 1
             && mathutil_sum_of_sq_2(lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[i].pos.x,
                                     lbl_6_bss_EF10[0].pos.z - lbl_6_bss_EF10[i].pos.z) < 1.010025f)
            {
                lbl_6_bss_EF10[0].pos.x -= 0.5f;
                pass = 1;
            }
        }
    } while (pass == 1);
}

/* The ball the CPU must hit first: the 9 in 9-ball modes (0/1), the highest ball left in
   mode 2, else the lowest legal one. -1 if none. */
s8 fn_6_316FC(void)
{
    s8 ball;
    s8 i;

    ball = -1;

    if (lbl_6_bss_C == 0 || lbl_6_bss_C == 1)
    {
        ball = 9;
    }
    else if (lbl_6_bss_C == 2)
    {
        for (i = 15; i > 0; i--)
        {
            if (i != lbl_6_bss_5D && lbl_6_bss_EF10[i].flags == 1)
            {
                ball = i;
                break;
            }
        }
    }
    else
    {
        for (i = 1; i < lbl_6_bss_20; i++)
        {
            if (i != lbl_6_bss_5D && lbl_6_bss_EF10[i].flags == 1 && fn_6_12C10(i, lbl_1_bss_176A) != 0)
            {
                ball = i;
                break;
            }
        }
    }
    return ball;
}
