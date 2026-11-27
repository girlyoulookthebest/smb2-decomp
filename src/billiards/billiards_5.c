/* Monkey Billiards: the monkeys riding the balls (.text 0x2C670-0x2DAD8): orientation of the
 * ape from its ball's roll, its animation (aiming, waiting, rolling speed, falling in a pocket).
 * Original file name (OSPanic): mini_billiards.c */
#include "billiards.h"
#include "skeleton.h"

/* ---- DOL / main_loop ---- */
int fn_1_11465C(struct Ape *ape, int a, int b);
void fn_1_1132D0(struct Ape *ape, int b, int c, int d);
void fn_1_D1F28(struct Ape *ape);
void fn_1_D2510(struct Ape *ape);
void mtxa_rotate_y_sin_cos(float sin, float cos);
void mtxa_to_quat(Quat *q);
/* float parameter moved forward (ABI-identical on GC; the PC shim defines them this way) */
void g_math_unk7(Quat *q, float t, Vec *out, Vec *axis);

/* ---- this TU ---- */
float fn_6_2C670(struct Ape *ape);
void fn_6_2CA60(struct Ape *ape, float speed);

/* Apply the ball's spin to the ape's orientation (mtxA); when the ball rolls slowly (or the ape
   is flagged 0x20000) also turn the ape back towards upright. A separate static function in
   the original: its statics and float literals come first in .rodata, and MWCC's auto-inliner
   (-inline auto) puts it into fn_6_2D264; the linker strips the leftover copy. It is right at the
   auto-inline size limit: the comma expressions keep it under (as separate statements it is
   no longer inlined). */
static void fn_6_2D264_roll(struct Ape *ape, Mtx mtx)
{
    static const Vec upInit = { 0.0f, 1.0f, 0.0f };
    static const Vec yAxisInit = { 0.0f, 1.0f, 0.0f };
    static const Vec crossInit = { 0.0f, 1.0f, 0.0f };
    static const Vec fromInit = { 0.0f, 1.0f, 0.0f };
    Quat q;
    Quat rot;
    Vec up;
    Vec yAxis;
    Vec crossA;
    Vec upTmp;
    Vec from;
    Vec *p;
    float tilt;

    rot.x = lbl_6_bss_EF10[ape->ballIdx].rot.x;
    rot.y = lbl_6_bss_EF10[ape->ballIdx].rot.y;
    rot.z = lbl_6_bss_EF10[ape->ballIdx].rot.z;
    rot.w = lbl_6_bss_EF10[ape->ballIdx].rot.w;
    mtxa_from_quat(&rot);
    mtxa_to_mtx(mtx);
    mtxa_from_quat(&ape->rot);
    mtxa_normalize_basis();
    mtxa_mult_left(mtx);
    mtxa_normalize_basis();
    if ((ape->flags & 0x20000) || !(lbl_6_bss_EF10[ape->ballIdx].rot.w < 0.9941f))
    {
        mtxa_to_mtx(mtx);
        upTmp = upInit, p = &upTmp, up = *p;
        mtxa_rigid_inv_tf_vec(&up, &up);
        yAxis = yAxisInit;
        tilt = 1.0f - vec_dot_normalized(&up, &yAxis);
        if (!(ape->flags & 0x20000) && tilt > 0.01f)
        {
            crossA = crossInit;
            mathutil_vec_cross_prod(&crossA, &up, &up);
            quat_from_axis_angle(&q, &up, 0x38E);
        }
        else
        {
            quat_from_dirs(&q, (from = fromInit, &from), &up);
        }
        quat_normalize(&q);
        mtxa_from_quat(&q);
        mtxa_normalize_basis();
        mtxa_mult_left(mtx);
    }
}

/* Tilt the ape (in mtxA) towards its ball's rolling direction; returns the animation speed for
   the rolling animation (0 when the ball is still or the ape is not aiming). */
float fn_6_2C670(struct Ape *ape)
{
    static const Vec zeroInit = { 0.0f, 0.0f, 0.0f };
    static const Vec fwdInit = { 0.0f, 0.0f, -1.0f };
    static const Vec backInit = { 0.0f, 0.0f, -1.0f };
    static const Vec upInit = { 0.0f, 1.0f, 0.0f };
    Mtx mtx;
    Vec dir;
    Vec axis;
    Quat q;
    Vec fwd;
    Vec up;
    Vec spin;
    Quat rot;
    Vec zero;
    Vec back;
    float len;
    float dot;

    dir.x = lbl_6_bss_EF10[ape->ballIdx].unk38.x;
    dir.y = 0.0f;
    dir.z = lbl_6_bss_EF10[ape->ballIdx].unk38.z;
    len = math_sqrt(mathutil_vec_sq_len(&dir));
    if (len < 0.00027777778f)
        return 0.0f;
    vec_normalize_len(&dir);
    mtxa_rigid_inv_tf_vec(&dir, &dir);
    zero = zeroInit;
    {
        Vec *p = &zero;

        axis = *p;
    }
    if (dir.z > -0.992f)
    {
        fwd = fwdInit;
        dot = mathutil_vec_dot_prod(&fwd, &dir);
        if (dot >= 0.9999999f || dot <= -0.9999999f)
        {
            fwd.x = 1.0f;
            fwd.z = 0.0f;
        }
        mathutil_vec_cross_prod(&fwd, &dir, &axis);
        quat_from_axis_angle(&q, &axis, 0x2D8);
    }
    else
    {
        Vec *p;

        back = backInit;
        p = &back;
        quat_from_dirs(&q, p, &dir);
    }
    mtxa_push();
    mtxa_from_quat(&q);
    mtxa_normalize_basis();
    mtxa_to_mtx(mtx);
    mtxa_pop();
    mtxa_mult_right(mtx);
    mtxa_push();
    up = upInit;
    rot.x = lbl_6_bss_EF10[ape->ballIdx].rot.x;
    rot.y = lbl_6_bss_EF10[ape->ballIdx].rot.y;
    rot.z = lbl_6_bss_EF10[ape->ballIdx].rot.z;
    rot.w = lbl_6_bss_EF10[ape->ballIdx].rot.w;
    g_math_unk7(&rot, 0.5f, &spin, &up);
    len = math_sqrt(mathutil_vec_sq_len(&spin));
    mtxa_pop();
    if ((u8)(lbl_6_bss_D - 11) <= 1 || (u8)(lbl_6_bss_D - 21) <= 1 || lbl_6_bss_D == 24)
        return 3.0f * (1.5f * len);
    return 0.0f;
}

/* Pick the ape's animation for this frame (speed: from fn_6_2C670). */
void fn_6_2CA60(struct Ape *ape, float speed)
{
    u32 group;
    u32 type;
    int anim;

    if (fn_1_11465C(ape, 17, 0) != 0 && !(ape->flags & 0x2000))
        return;
    group = 17;
    if (((u8)(lbl_6_bss_D - 14) <= 3 || lbl_6_bss_D == 18)
        && ((lbl_6_bss_C != 3 && lbl_6_bss_5D == ape->ballIdx)
            || (lbl_6_bss_C == 3
                && ((lbl_6_bss_2B == 1 && ape->ballIdx != 8 && ape->ballIdx != 0)
                    || (ape->ballIdx == 8 && lbl_6_bss_F5D0[lbl_1_bss_176A] == 1)
                    || (ape->ballIdx != 8 && ape->ballIdx != 0 && (s8)lbl_6_bss_2A == lbl_1_bss_176A
                        && ape->ballIdx < 8)
                    || ((s8)lbl_6_bss_2A != lbl_1_bss_176A && ape->ballIdx >= 8)))))
    {
        /* the player's own balls: aiming pose */
        type = 1;
        anim = 0;
    }
    else if (ape->flags & 0x80000)
    {
        group = 0;
        type = 7;
        if (lbl_6_bss_D == 25)
        {
            if (ape->ballIdx == 0)
                anim = (lbl_6_bss_A80[lbl_1_bss_176A].unk6 % 5) * 2;
            else
                anim = 0;
        }
        else
            anim = 10;
    }
    else if ((lbl_6_bss_D != 24
              && (fn_1_11465C(ape, 17, 0) != 0
                  || (fn_1_11465C(ape, 0, 6) != 0 && ((struct Skeleton *)ape->bodyAnim)->clock.loops < 3)))
             || (lbl_6_bss_D == 24 && (ape->flags & 0x800000)))
    {
        group = 0;
        type = 6;
        anim = 0;
        if (fn_1_11465C(ape, 17, 0) != 0)
            ape->flags &= ~0x1000;
    }
    else if ((lbl_6_bss_D == 20 || lbl_6_bss_D == 10) && lbl_6_bss_30 == 0 && ape->ballIdx == 0)
    {
        /* player 1's cue ape: shot power */
        type = 0;
        if (lbl_6_bss_4C < 0.3f)
            anim = 3;
        else if (lbl_6_bss_4C < 0.5f)
            anim = 2;
        else if ((lbl_6_bss_5C == 0 && lbl_6_bss_4C < 0.9f) || (lbl_6_bss_5C == 1 && lbl_6_bss_4C < 0.7f))
            anim = 1;
        else
            anim = 0;
        ape->flags |= 0x1000;
    }
    else if (lbl_6_bss_D == 10 && lbl_6_bss_30 == 0 && ape->ballIdx == 1)
    {
        /* player 2's lag ape */
        type = 0;
        if (lbl_6_bss_50 < 0.5f)
            anim = 3;
        else if (lbl_6_bss_50 < 0.9f)
            anim = 2;
        else
            anim = 1;
        ape->flags |= 0x1000;
    }
    else if (ape->flags & 2)
    {
        group = 0;
        type = 5;
        anim = 0;
    }
    else if (ape->flags & 0x200000)
    {
        group = 0;
        type = 8;
        anim = 0;
    }
    else if (ape->flags & 1)
    {
        /* idle: the frame counter is the speed (not used by this animation) */
        group = 0;
        type = 1;
        anim = 0;
        if (ape->ballIdx == 0 && ((u8)(lbl_6_bss_D - 9) <= 3 || lbl_6_bss_D == 8) && ape->ballIdx == 1)
            speed = 0.0f;
        else
            speed = ape->unk27C++;
    }
    else
    {
        group = 0;
        type = 2;
        anim = 9;
    }

    if (group != 0 || type != 1)
        ape->unk27C = 0;
    if (group == 0 && type == 2)
    {
        /* rolling: animation by speed */
        if (speed > 0.25f)
            anim = 11;
        else if (speed > 0.2f)
            anim = 10;
        else if (speed > 0.15f)
            anim = 9;
        else if (speed > 0.1f)
            anim = 8;
        else if (speed > 0.075f)
            anim = 7;
        else if (speed > 0.06f)
            anim = 6;
        else if (speed > 0.05f)
            anim = 5;
        else if (speed > 0.04f)
            anim = 4;
        else if (speed > 0.03f)
            anim = 3;
        else if (speed > 0.02f)
            anim = 2;
        else if (speed > 0.01f)
            anim = 1;
        else
            anim = 0;
        if (ape->ballIdx == 0 && (s8)lbl_6_bss_62 != 0)
        {
            ape->unk68 = 17;
            ape->unk6C = 102;
            ape->unk70 = anim;
        }
        else
        {
            ape->unk68 = group;
            ape->unk6C = type;
            ape->unk70 = anim;
        }
    }
    else
        fn_1_1132D0(ape, group, type, anim);
}

/* Per-frame update of the ape riding ball ape->ballIdx: orientation, animation, position. */
void fn_6_2D264(struct Ape *ape, int arg)
{
    static const Vec zeroInit = { 0.0f, 0.0f, 0.0f };
    Mtx mtx;
    Vec dir;
    Vec zero;
    float speed;

#ifndef __MWERKS__
    speed = 0.0f;  /* the original leaves it unset on the paths that face a direction */
#endif
    switch (arg)
    {
    case 3:
        fn_1_D1F28(ape);
        return;
    }
    if (g_some_other_flags & 0xA)
        return;
    if (lbl_6_bss_EF10[ape->ballIdx].flags == 0)
        return;
    ape->flags &= ~0x13;
    if (mathutil_vec_sq_len(&lbl_6_bss_EF10[ape->ballIdx].unk38) < 3e-6f
        || (lbl_6_bss_D != 11 && lbl_6_bss_D != 21 && lbl_6_bss_D != 24 && lbl_6_bss_D != 26
            && lbl_6_bss_D != 28))
        ape->flags |= 1;
    if ((s8)lbl_6_bss_29 != 0 || (lbl_6_bss_D == 25 && ape->ballIdx != 0))
    {
        /* face the ball to hit (cue ape) or the cue ball */
        if (lbl_6_bss_D == 9)
        {
            dir.x = 1.0f;
            dir.y = 0.0f;
            dir.z = 0.0f;
        }
        else
        {
            float x;
            float z;

            if (ape->ballIdx == 0)
            {
                if (lbl_6_bss_5D != 0)
                {
                    x = lbl_6_bss_EF10[lbl_6_bss_5D].pos.x;
                    z = lbl_6_bss_EF10[lbl_6_bss_5D].pos.z;
                }
                else
                {
                    x = lbl_6_bss_EF10[9].pos.x;
                    z = lbl_6_bss_EF10[9].pos.z;
                }
            }
            else
            {
                x = lbl_6_bss_EF10[0].pos.x;
                z = lbl_6_bss_EF10[0].pos.z;
            }
            dir.x = x - lbl_6_bss_EF10[ape->ballIdx].pos.x;
            dir.y = 0.0f;
            dir.z = z - lbl_6_bss_EF10[ape->ballIdx].pos.z;
        }
        vec_normalize_len(&dir);
        mtxa_from_identity();
        mtxa_translate_xyz(lbl_6_bss_EF10[ape->ballIdx].pos.x, lbl_6_bss_EF10[ape->ballIdx].pos.y,
                           lbl_6_bss_EF10[ape->ballIdx].pos.z);
        mtxa_rotate_y_sin_cos(dir.x, dir.z);
        mtxa_rotate_y_sin_cos(0.0f, -1.0f);
    }
    else if ((ape->ballIdx == 0 && (lbl_6_bss_D == 23 || lbl_6_bss_D == 25)) || lbl_6_bss_D == 8
             || (lbl_6_bss_D == 26 && (ape->flags & 1)))
    {
        /* face the camera */
        dir.x = cameras[0].eye.x - lbl_6_bss_EF10[ape->ballIdx].pos.x;
        dir.y = 0.0f;
        dir.z = cameras[0].eye.z - lbl_6_bss_EF10[ape->ballIdx].pos.z;
        vec_normalize_len(&dir);
        mtxa_from_identity();
        mtxa_translate_xyz(lbl_6_bss_EF10[ape->ballIdx].pos.x, lbl_6_bss_EF10[ape->ballIdx].pos.y,
                           lbl_6_bss_EF10[ape->ballIdx].pos.z);
        mtxa_rotate_y_sin_cos(dir.x, dir.z);
        mtxa_rotate_y_sin_cos(0.0f, -1.0f);
    }
    else
    {
        /* roll with the ball, then turn back upright */
        fn_6_2D264_roll(ape, mtx);
        speed = fn_6_2C670(ape);
    }
    mtxa_to_quat(&ape->rot);
    fn_6_2CA60(ape, speed);
    fn_1_D2510(ape);
    mtxa_push();
    mtxa_from_quat(&ape->rot);
    mtxa_tf_vec_xyz(0.0f, -0.12f, 0.0f, &ape->unk264);
    mtxa_pop();
    ape->pos.x = lbl_6_bss_EF10[ape->ballIdx].pos.x;
    ape->pos.y = lbl_6_bss_EF10[ape->ballIdx].pos.y;
    ape->pos.z = lbl_6_bss_EF10[ape->ballIdx].pos.z;
    zero = zeroInit;
    {
        Vec *p = &zero;

        ape->unk270 = *p;
    }
    ape->flags &= ~0x80000;
}
