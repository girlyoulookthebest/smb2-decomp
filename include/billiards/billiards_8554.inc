/* fragment of billiards.c, see the TU */
/* .text 0x8554-0xCC6C: the shot-state handlers fn_6_8554 (states 15-18, 20), fn_6_A0BC (28),
 * fn_6_A110 (22), fn_6_ACD0 (23) and fn_6_B498 (25), called from fn_6_1F78. */

void fn_6_7300(s8 dir);
void fn_6_8060(void);
void mtxa_rotate_y_sin_cos(float sin, float cos);
s8 fn_6_11C94(s8 mode);
BOOL fn_6_12CE0(s8 ball);
void fn_6_2C21C(void);
s8 fn_6_2C620(void);
void mtxa_rotate_z_sin_cos(float sin, float cos);
void event_dest(int id);
/* skeleton.c: distance from a point to a segment (see billiards_1.c: float parameters in the
   original's prototype, ABI-identical on GC) */
#ifdef __MWERKS__
float fn_1_10E394(float x1, float y1, float x2, float y2, float px, float py);
#else
float fn_1_10E394(double x1, double y1, double x2, double y2, double px, double py);
#endif
extern s32 locale;
s32 SoundCheckStateID(int id);
/* skeleton.c: sweep of a circle against a point (see billiards_1.c); the original's prototype
   lists the radius after the vectors and returns s8 (ABI-identical on GC). */
#ifdef __MWERKS__
s8 fn_1_10E5B8(Vec *a, Vec *b, Vec *c, float r, Vec *out, s8 which, float *tOut);
#define SWEEP_CIRCLE_POINT_8554(r, a, b, c, out, which, t) fn_1_10E5B8(a, b, c, r, out, which, t)
#else
int fn_1_10E5B8(float r, Vec *a, Vec *b, Vec *c, Vec *out, s8 which, float *tOut);
#define SWEEP_CIRCLE_POINT_8554 fn_1_10E5B8
#endif

/* The two predicted contact points lbl_6_bss_F604.cueTarget / .ballTarget, indexed as the
   original's Vec[2] (the PC build selects the member instead of indexing past cueTarget). */
#ifdef __MWERKS__
#define AIM_TARGET(i) ((&lbl_6_bss_F604.cueTarget)[i])
#else
#define AIM_TARGET(i) (*((i) == 0 ? &lbl_6_bss_F604.cueTarget : &lbl_6_bss_F604.ballTarget))
#endif

/* States 15-18 and 20 (the shot): 15 aiming (stick / d-pad turn the cue, B = camera back
 * behind the cue ball, fn_6_1A9B8's Y = overhead view 16), 16 overhead view (fn_6_1AD14),
 * 17 view along the object ball's path (C stick orbits / zooms, B = overhead view), 18 power
 * and spin (power oscillates, Y toggles lbl_6_bss_5C, the stick or d-pad sets the spin point,
 * A starts the stroke 20, B goes back), 20 the stroke, then the shot (state 21). A in 15-17
 * goes to 18 (or, in mode 3 with the 8 ball next, to pocket selection 19).
 * Every frame it also simulates the shot to find where the cue ball and the object ball go
 * (lbl_6_bss_F604) and restores the balls afterwards. */
void fn_6_8554(void)
{
    float t;
    float sincos[2];
    Vec from;
    Vec to;
    Vec dir;
    struct BilliardsBall saved[16];
    int i;
    int bestPocket;
    float stickX;
    float stickY;
    s8 dpad;
    s16 absX;
    s16 absY;
    s16 target;
    s16 angle;
    int pocket;
    s16 diff;
    s16 step;
    s16 stick;
    float d;
    float spin;
    float inv;
    float best;
    float dot;

    /* turn the cue */
    if (lbl_6_bss_D != 18 && lbl_6_bss_D != 20)
    {
        stickX = lbl_6_bss_F5D4->unk0[0].stickX;
        stickY = lbl_6_bss_F5D4->unk0[0].stickY;
        dpad = lbl_6_bss_F5D4->unk0[0].button & 0xF;
        if (dpad != 0)
        {
            if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_RIGHT)
                stickX = 1.0f;
            else if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_LEFT)
                stickX = -1.0f;
            if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_UP)
                stickY = 1.0f;
            else if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_DOWN)
                stickY = -1.0f;
            lbl_6_bss_F61E++;
        }
        else if (lbl_6_bss_F61E > 0)
            lbl_6_bss_F61E--;
        absX = stickX;
        absY = stickY;
        if (absX < 0)
            absX = -absX;
        if (absY < 0)
            absY = -absY;
        if (absX > 0 || absY > 0 || dpad != 0)
        {
            target = math_atan2(-stickY, stickX) - lbl_6_bss_66 - lbl_6_bss_68;
            angle = math_atan2(lbl_6_bss_EF10[0].unk38.z, lbl_6_bss_EF10[0].unk38.x);
            /* turn speed from the stick deflection */
            step = math_sqrt(stickX * stickX + stickY * stickY);
            if (step < 16)
                step = 1;
            else if (step >= 59)
                step = 128;
            else
                step = 1.0888889f * (s16)(step - 15.0f);
            if (dpad != 0)
            {
                if (lbl_6_bss_F61E < 8)
                    step = 1;
                else if (lbl_6_bss_F61E < 30)
                    step = 8;
                else if (lbl_6_bss_F61E < 120)
                    step = 64;
                else
                    step = 256;
            }
            diff = (u16)(angle - target);
            if (diff < -0x100)
                angle += step;
            else if (diff > 0x100)
                angle -= step;
            math_sin_cos_v(angle, sincos);
            lbl_6_bss_EF10[0].unk38.z = sincos[0];
            lbl_6_bss_EF10[0].unk38.x = sincos[1];
            lbl_6_bss_EF10[0].unk38.x *= 1.5f;
            lbl_6_bss_EF10[0].unk38.z *= 1.5f;
        }
    }

    /* trial shot: where does the cue ball hit first? */
    memcpy_handler(saved, lbl_6_bss_EF10, lbl_6_bss_20 * sizeof(struct BilliardsBall));
    lbl_6_bss_3C = 0;
    lbl_6_bss_44 = 0;
    lbl_6_bss_48 = 0;
    lbl_6_bss_4 = 0;
    do
    {
        for (i = 1; i < lbl_6_bss_20; i++)
        {
            lbl_6_bss_EF10[i].unk38.x = 0.0f;
            lbl_6_bss_EF10[i].unk38.y = 0.0f;
            lbl_6_bss_EF10[i].unk38.z = 0.0f;
            lbl_6_bss_EF10[i].rot.x = 0.0f;
            lbl_6_bss_EF10[i].rot.y = 0.0f;
            lbl_6_bss_EF10[i].rot.z = 0.0f;
            lbl_6_bss_EF10[i].rot.w = 1.0f;
        }
        fn_6_1508C(2);
        if (mathutil_vec_sq_len(&lbl_6_bss_EF10[0].unk38) < 1.1920929e-7f)
        {
            for (i = lbl_6_bss_48; i < 2; i++)
            {
                AIM_TARGET(i).x = lbl_6_bss_EF10[0].unk20.x;
                AIM_TARGET(i).y = lbl_6_bss_EF10[0].unk20.y;
                AIM_TARGET(i).z = lbl_6_bss_EF10[0].unk20.z;
            }
            lbl_6_bss_48 = 2;
        }
        else
        {
            vec_normalize_len(&lbl_6_bss_EF10[0].unk38);
            lbl_6_bss_EF10[0].unk38.x *= 1.5f;
            lbl_6_bss_EF10[0].unk38.z *= 1.5f;
        }
    } while (lbl_6_bss_48 < 2);
    if (lbl_6_bss_C == 3)
    {
        for (i = 0; i < 2; i++)
        {
            if (lbl_6_bss_F620[i] == 3 && fn_6_12C10(lbl_6_bss_F624[i], lbl_1_bss_176A) != 0)
            {
                lbl_6_bss_5E = lbl_6_bss_F624[i];
                break;
            }
        }
        if (i != 2 && lbl_6_bss_D == 16)
            lbl_6_bss_5D = lbl_6_bss_5E;
    }
    memcpy_handler(lbl_6_bss_EF10, saved, lbl_6_bss_20 * sizeof(struct BilliardsBall));

    /* power gauge */
    if (lbl_6_bss_D == 18)
    {
        if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_Y) && (s8)lbl_6_bss_10 == 0)
        {
            lbl_6_bss_10 = 1;
            if (lbl_6_bss_F61C == 0)
            {
                call_SoundReqID_arg_0(0x15A);
                lbl_6_bss_5C = 1 - lbl_6_bss_5C;
            }
            lbl_6_bss_F61C++;
        }
        else
            lbl_6_bss_F61C = 0;
        lbl_6_bss_4C += lbl_6_bss_54;
        if (lbl_6_bss_4C > 1.0222193f)
        {
            lbl_6_bss_4C = 1.0222223f;
            lbl_6_bss_54 = -0.022222223f;
        }
        else if (lbl_6_bss_4C < 0.000003f)
        {
            lbl_6_bss_4C = 0.0f;
            lbl_6_bss_54 = 0.022222223f;
        }
    }

    if (lbl_6_bss_D == 15)
    {
        if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_B) && lbl_6_bss_30 > 30)
        {
            if (lbl_6_bss_68 != 0)
            {
                lbl_6_bss_30 = 0;
                call_SoundReqID_arg_0(0x10D);
                lbl_6_data_170.x = lbl_6_bss_EF10[0].pos.x;
                lbl_6_data_170.y = 1.0f + lbl_6_bss_EF10[0].pos.y;
                lbl_6_data_170.z = lbl_6_bss_EF10[0].pos.z;
                lbl_6_bss_66 = math_atan2(-lbl_6_bss_EF10[0].unk38.x, -lbl_6_bss_EF10[0].unk38.z);
                lbl_6_bss_68 = 0;
                lbl_6_bss_64 = -0x800;
                lbl_6_bss_6C = 20.0f;
            }
            if ((s8)lbl_6_bss_5E > 0 && (s8)lbl_6_bss_5E < lbl_6_bss_20
                && lbl_6_bss_EF10[(s8)lbl_6_bss_5E].flags != 0 && lbl_6_bss_C == 3
                && fn_6_12C10(lbl_6_bss_5E, lbl_1_bss_176A) != 0)
                lbl_6_bss_5D = lbl_6_bss_5E;
        }
        if (fn_6_1A9B8() != 0)
        {
            lbl_6_bss_30 = 0;
            lbl_6_bss_E = lbl_6_bss_D;
            lbl_6_bss_D = 16;
        }
    }
    else if (lbl_6_bss_D == 16)
    {
        if (fn_6_1AD14() != 0)
        {
            lbl_6_bss_30 = 0;
            lbl_6_bss_E = lbl_6_bss_D;
            lbl_6_bss_D = 15;
        }
    }
    else if (lbl_6_bss_D == 17)
    {
        lbl_6_bss_66 = math_atan2(lbl_6_bss_F604.ballTarget.x - lbl_6_bss_EF10[lbl_6_bss_5D].pos.x,
                                  lbl_6_bss_F604.ballTarget.z - lbl_6_bss_EF10[lbl_6_bss_5D].pos.z);
        lbl_6_bss_64 = -0x800;
        stick = lbl_6_bss_F5D4->unk0[0].substickX;
        if (stick < 15 && stick > -15)
        {
            if (stick > 0)
                stick = 1;
            else if (stick < 0)
                stick = -1;
        }
        else if (stick == 60 || stick == -60)
            stick = 4.266667f * stick;
        else
            stick = 2.511111f * (s16)(stick - 15.0f);
        lbl_6_bss_68 += stick;
        if (lbl_6_bss_F5D4->unk0[0].substickY > 15)
            lbl_6_bss_6C -= 1.0f;
        else if (lbl_6_bss_F5D4->unk0[0].substickY < -15)
            lbl_6_bss_6C += 1.0f;
        if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_B) && lbl_6_bss_30 > 30)
        {
            call_SoundReqID_arg_0(0x10D);
            lbl_6_data_170.x = 0.0f;
            lbl_6_data_170.y = 0.0f;
            lbl_6_data_170.z = 0.0f;
            lbl_6_bss_64 = -0x4000;
            lbl_6_bss_66 = 0;
            lbl_6_bss_68 = 0;
            lbl_6_bss_6C = modeCtrl.wideMode ? 79.0f : 94.0f;
            lbl_6_bss_30 = 0;
            lbl_6_bss_E = lbl_6_bss_D;
            lbl_6_bss_D = 16;
        }
    }

    /* spin point (lbl_6_bss_74, lbl_6_bss_78), kept inside the cue ball outline */
    if (lbl_6_bss_D == 18)
    {
        if (lbl_6_bss_F5D4->unk0[0].stickX == 0 && lbl_6_bss_F5D4->unk0[0].stickY == 0)
        {
            if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_LEFT)
                lbl_6_bss_74 -= 0.025f;
            else if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_RIGHT)
                lbl_6_bss_74 += 0.025f;
            if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_UP)
                lbl_6_bss_78 += 0.025f;
            else if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_DOWN)
                lbl_6_bss_78 -= 0.025f;
            lbl_6_bss_74 *= 0.9f;
            lbl_6_bss_78 *= 0.9f;
        }
        else
        {
            lbl_6_bss_74 = 0.016666668f * lbl_6_bss_F5D4->unk0[0].stickX;
            lbl_6_bss_78 = 0.016666668f * lbl_6_bss_F5D4->unk0[0].stickY;
        }
        d = lbl_6_bss_74 * lbl_6_bss_74 + (lbl_6_bss_78 - 0.03f) * (lbl_6_bss_78 - 0.03f);
        if (d > 0.037994277f)
        {
            d = 0.19492121f / math_sqrt(d);
            lbl_6_bss_74 *= d;
            lbl_6_bss_78 = 0.03f + (lbl_6_bss_78 - 0.03f) * d;
        }
    }

    if (lbl_6_bss_D == 20 && lbl_6_bss_30 >= 35)
    {
        /* the stroke: power curve, cue ball speed and spin */
        if (lbl_6_bss_4C > 1.0f)
            lbl_6_bss_4C = 1.0f;
        if (lbl_6_bss_4C < 0.6f)
            lbl_6_bss_4C = math_sqrt(0.086119f * lbl_6_bss_4C);
        else if (lbl_6_bss_5C != 0)
            lbl_6_bss_4C = -0.207322f + 1.207322f * (lbl_6_bss_4C * lbl_6_bss_4C);
        else
            lbl_6_bss_4C = 0.095186f + 0.367022f * (lbl_6_bss_4C * lbl_6_bss_4C);
        spin = math_sqrt(lbl_6_bss_74 * lbl_6_bss_74 + lbl_6_bss_78 * lbl_6_bss_78);
        lbl_6_bss_4C = math_sqrt(0.25 * lbl_6_bss_4C * lbl_6_bss_4C / (0.25 + 0.5 * (0.5 * (25.0 * spin * spin))));
        vec_normalize_len(&lbl_6_bss_EF10[0].unk38);
        lbl_6_bss_EF10[0].unk38.x *= lbl_6_bss_4C;
        lbl_6_bss_EF10[0].unk38.z *= lbl_6_bss_4C;
        spin = 2.0 * (5.0 * spin * lbl_6_bss_4C);
        if (spin > 3.1415896f)
            spin = 3.1415896f;
        if (fabs(lbl_6_bss_74) < 1.1920928955078125e-07 && fabs(lbl_6_bss_78) < 1.1920928955078125e-07)
        {
            lbl_6_bss_EF10[0].rot.x = lbl_6_bss_EF10[0].rot.y = lbl_6_bss_EF10[0].rot.z = 0.0f;
            lbl_6_bss_EF10[0].rot.w = 1.0f;
        }
        else
        {
            t = lbl_6_bss_EF10[0].unk38.x * lbl_6_bss_EF10[0].unk38.x
              + lbl_6_bss_EF10[0].unk38.z * lbl_6_bss_EF10[0].unk38.z;
            if (t < 0.001)
                t = 0.001f;
            inv = 1.0 / math_sqrt(t);
            mtxa_from_identity();
            mtxa_rotate_y_sin_cos(lbl_6_bss_EF10[0].unk38.x * inv, lbl_6_bss_EF10[0].unk38.z * inv);
            from.x = 0.0f;
            from.y = 0.0f;
            from.z = -1.0f;
            to.x = -lbl_6_bss_74;
            to.y = lbl_6_bss_78;
            to.z = 0.0f;
            mathutil_vec_cross_prod(&from, &to, &dir);
            mtxa_tf_vec(&dir, &dir);
            g_math_unk9_smth_w_quats(&lbl_6_bss_EF10[0].rot, &dir, spin);
            quat_normalize(&lbl_6_bss_EF10[0].rot);
        }
        lbl_6_bss_11 = 0;
        lbl_6_bss_12 = 0;
        fn_6_854();
        lbl_6_bss_EF10[0].unk2 = 1;
        if (lbl_6_bss_4C < math_sqrt(0.0430595f))
            call_SoundReqID_arg_0(0x84);
        else if (lbl_6_bss_4C < 0.27502677f)
            call_SoundReqID_arg_0(0x85);
        else
            call_SoundReqID_arg_0(0x82);
        g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
        g_player_id_for_sound = lbl_1_bss_176A;
        if (lbl_6_bss_5C != 0)
            fn_6_F12C(2, 0x20);
        else
            fn_6_F12C(2, 0x1F);
        lbl_6_bss_30 = 0;
        lbl_6_bss_E = lbl_6_bss_D;
        lbl_6_bss_D = 21;
    }
    else if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_A) && lbl_6_bss_F == 0 && lbl_6_bss_D != 20)
    {
        lbl_6_bss_F = 1;
        if (lbl_6_bss_D == 18)
        {
            /* start the stroke: camera behind the cue ball, on the table outline */
            Vec zero = { 0.0f, 0.0f, 0.0f };

            dir.x = -lbl_6_bss_EF10[0].unk38.x;
            dir.y = 0.0f;
            dir.z = -lbl_6_bss_EF10[0].unk38.z;
            vec_normalize_len(&dir);
            from.x = lbl_6_bss_EF10[0].pos.x;
            from.y = 0.0f;
            from.z = lbl_6_bss_EF10[0].pos.z;
            to.x = from.x + 10.0f * (22.24168f * dir.x);
            to.y = 0.0f;
            to.z = from.z + 10.0f * (22.24168f * dir.z);
            if (SWEEP_CIRCLE_POINT_8554(37.30043f, &from, &to, &zero, &dir, -1, &t) != 0)
            {
                cameras[0].eye.x = dir.x;
                cameras[0].eye.z = dir.z;
            }
            else
            {
                cameras[0].eye.x = 33.36252f;
                cameras[0].eye.z = 16.68126f;
            }
            cameras[0].eye.y = 5.0f;
            lbl_6_bss_64 = -0x4000;
            lbl_6_bss_66 = 0;
            lbl_6_bss_68 = 0;
            lbl_6_bss_6C = modeCtrl.wideMode ? 79.0f : 94.0f;
            lbl_6_data_170.x = 0.0f;
            lbl_6_data_170.y = 0.0f;
            lbl_6_data_170.z = 0.0f;
            lbl_6_bss_EF10[0].unkC = 1.0f;
            lbl_6_bss_EF10[0].unk10 = 0.0f;
            lbl_6_bss_EF10[lbl_6_bss_5D].unkC = 1.0f;
            lbl_6_bss_EF10[lbl_6_bss_5D].unk10 = 0.0f;
            if ((s8)lbl_6_bss_5E > 0 && (s8)lbl_6_bss_5E < lbl_6_bss_20
                && lbl_6_bss_EF10[(s8)lbl_6_bss_5E].flags != 0 && lbl_6_bss_C == 3
                && fn_6_12C10(lbl_6_bss_5E, lbl_1_bss_176A) != 0)
                lbl_6_bss_5D = lbl_6_bss_5E;
            lbl_6_bss_30 = 0;
            lbl_6_bss_E = lbl_6_bss_D;
            lbl_6_bss_D = 20;
            g_smth_with_sound = 0;
            g_player_id_for_sound = 0;
            call_SoundReqID_arg_0(0x38A);
            fn_6_1145C(13, 1);
        }
        else
        {
            lbl_6_bss_30 = 0;
            lbl_6_bss_E = lbl_6_bss_D;
            if (lbl_6_bss_C == 3
                && ((lbl_6_bss_2B == 0 && lbl_6_bss_F5D0[lbl_1_bss_176A] != 0)
                    || (lbl_6_bss_2B == 1 && lbl_6_bss_EF10[1].flags == 0 && lbl_6_bss_EF10[2].flags == 0
                        && lbl_6_bss_EF10[3].flags == 0 && lbl_6_bss_EF10[4].flags == 0
                        && lbl_6_bss_EF10[5].flags == 0 && lbl_6_bss_EF10[6].flags == 0
                        && lbl_6_bss_EF10[7].flags == 0 && lbl_6_bss_EF10[9].flags == 0
                        && lbl_6_bss_EF10[10].flags == 0 && lbl_6_bss_EF10[11].flags == 0
                        && lbl_6_bss_EF10[12].flags == 0 && lbl_6_bss_EF10[13].flags == 0
                        && lbl_6_bss_EF10[14].flags == 0 && lbl_6_bss_EF10[15].flags == 0)))
            {
                /* the 8 ball is next: preselect the pocket it is aimed at */
                Vec toPocket;
                Vec dir8;

                bestPocket = 0;
                best = -1.0f;
                dir8.x = lbl_6_bss_EF10[8].pos.x - lbl_6_bss_F604.ballTarget.x;
                dir8.y = 0.0f;
                dir8.z = lbl_6_bss_EF10[8].pos.z - lbl_6_bss_F604.ballTarget.z;
                vec_normalize_len(&dir8);
                toPocket.y = 0.0f;
                for (pocket = 0; pocket < 6; pocket++)
                {
                    toPocket.x = lbl_6_rodata_820[pocket].pos.x - lbl_6_bss_EF10[8].pos.x;
                    toPocket.z = lbl_6_rodata_820[pocket].pos.z - lbl_6_bss_EF10[8].pos.z;
                    vec_normalize_len(&toPocket);
                    dot = dir8.x * toPocket.x + dir8.z * toPocket.z;
                    if (dot > best)
                    {
                        best = dot;
                        bestPocket = pocket;
                    }
                }
                lbl_6_bss_5F = bestPocket;
                fn_6_7300(1);
                lbl_6_bss_D = 19;
                g_smth_with_sound = 0;
                g_player_id_for_sound = 0;
                call_SoundReqID_arg_0(0x385);
            }
            else
                lbl_6_bss_D = 18;
        }
    }
    else if (lbl_6_bss_D == 18 && (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_B))
    {
        lbl_6_bss_30 = 0;
        {
            s8 prev = lbl_6_bss_E;

            lbl_6_bss_E = lbl_6_bss_D;
            lbl_6_bss_D = prev;
        }
        lbl_6_bss_4C = 0.0f;
        if (lbl_6_bss_26 == 0)
            lbl_6_bss_5C = 1;
        else
            lbl_6_bss_5C = 0;
        call_SoundReqID_arg_0(0x119);
    }
}

/* State 28: rack the balls again and go back to aiming (state 15). */
void fn_6_A0BC(void)
{
    fn_6_CB4();
    lbl_6_bss_30 = 0;
    lbl_6_bss_E = lbl_6_bss_D;
    fn_6_8060();
    lbl_6_bss_D = 15;
    lbl_6_bss_40 = 0;
}

/* fn_6_A110: mode 3, the 8 ball went down before the end (inlined) */
static inline int fn_6_A110_8ball_lost(void)
{
    int lost = 0;

    if (lbl_6_bss_C == 3 && lbl_6_bss_EF10[8].flags != 1 && lbl_6_bss_26 > 1)
        lost = 1;
    return lost;
}

/* fn_6_A110: whether the game ended with this shot (inlined) */
static inline int fn_6_A110_game_over(s8 cueLost)
{
    int over = 0;

    if ((lbl_6_bss_C == 0 && lbl_6_bss_EF10[9].flags != 1)
        || (lbl_6_bss_C == 1 && lbl_6_bss_EF10[1].flags != 1 && lbl_6_bss_EF10[2].flags != 1
            && lbl_6_bss_EF10[3].flags != 1 && lbl_6_bss_EF10[4].flags != 1
            && lbl_6_bss_EF10[5].flags != 1 && lbl_6_bss_EF10[6].flags != 1
            && lbl_6_bss_EF10[7].flags != 1 && lbl_6_bss_EF10[8].flags != 1
            && lbl_6_bss_EF10[9].flags != 1)
        || (lbl_6_bss_C == 2
            && (lbl_6_bss_A80[0].unk5 > 60 || lbl_6_bss_A80[1].unk5 > 60
                || lbl_6_bss_A80[0].unk5 + lbl_6_bss_A80[1].unk5 == 120))
        || cueLost != 0)
        over = 1;
    return over;
}

/* State 22 (shot over, no foul): decide whether the game is over, call the claimed group in
 * mode 3 on the first legal pocket, put back the balls the rules respot, then either end the
 * game (result screen, state 24) or give the next shot to the same or the other player
 * (state 15). */
void fn_6_A110(void)
{
    s8 cueLost;
    s8 gameOver;
    s8 lowPocketed;
    s8 highPocketed;
    int i;
    int j;
    int start;
    s8 winner;
    s8 savedPlayer;
    float dx;
    float dz;

    cueLost = fn_6_A110_8ball_lost();
    gameOver = fn_6_A110_game_over(cueLost);

    /* mode 3: the first pocketed balls decide the groups */
    if (lbl_6_bss_30 == 1 && lbl_6_bss_C == 3 && lbl_6_bss_2B == 1 && lbl_6_bss_26 > 1
        && lbl_6_bss_11 != 8 && lbl_6_bss_EF10[8].flags == 1)
    {
        lowPocketed = highPocketed = 0;
        for (i = 1; i < 8; i++)
        {
            if (lbl_6_bss_EF10[i].pocketed != 0)
                lowPocketed = 1;
        }
        for (i = 9; i < 16; i++)
        {
            if (lbl_6_bss_EF10[i].pocketed != 0)
                highPocketed = 1;
        }
        if (lowPocketed == 1 && highPocketed == 0)
        {
            lbl_6_bss_2B = 0;
            lbl_6_bss_2A = lbl_1_bss_176A;
            g_smth_with_sound = 0;
            g_player_id_for_sound = 0;
            if (locale == 5)
                call_SoundReqID_arg_0(0x381);
            else
                call_SoundReqID_arg_0(0x37F);
        }
        else if (lowPocketed == 0 && highPocketed == 1)
        {
            lbl_6_bss_2B = 0;
            lbl_6_bss_2A = 1 - lbl_1_bss_176A;
            g_smth_with_sound = 0;
            g_player_id_for_sound = 0;
            if (locale == 5)
                call_SoundReqID_arg_0(0x382);
            else
                call_SoundReqID_arg_0(0x380);
        }
    }
    if (SoundCheckStateID(0x3A5) != 0)
        lbl_6_bss_30 = 29;
    if (gameOver != 0)
    {
        if (lbl_6_bss_30 == 30)
            lbl_6_bss_18 = 30;
        else if (lbl_6_bss_30 == 50)
            fade_screen_to_color(0x101, 0xFFFFFF, 10);
    }
    if (lbl_6_bss_30 <= 60)
        return;

    fn_6_11EB0();
    fn_6_1435C();
    fn_6_F0E4();
    lbl_6_bss_E = lbl_6_bss_D;
    lbl_6_bss_30 = 0;
    lbl_6_bss_19 = 0;
    lbl_6_bss_1A = 0;
    /* respot the pocketed balls of the foot spot row */
    if (lbl_6_bss_C == 1 || (lbl_6_bss_C == 3 && lbl_6_bss_26 == 1))
    {
        if (lbl_6_bss_C == 3)
            start = 8;
        else
        {
            for (start = 1; start < 9; start++)
            {
                if (lbl_6_bss_EF10[start].flags == 1)
                    break;
            }
            if ((start & 1) == 0)
                start += 1;
            else
                start += 2;
        }
        for (j = start; j <= 9; j += 2)
        {
            if (lbl_6_bss_EF10[j].flags == 1)
                continue;
            lbl_6_bss_EF10[j].flags = 1;
            lbl_6_bss_EF10[j].pocketed = 0;
            lbl_6_bss_EF10[j].pos.x = lbl_6_bss_EF10[j].unk20.x = 11.1209f;
            lbl_6_bss_EF10[j].pos.y = lbl_6_bss_EF10[j].unk20.y = 0.5f;
            lbl_6_bss_EF10[j].pos.z = lbl_6_bss_EF10[j].unk20.z = 0.0f;
            do
            {
                for (i = 0; i <= lbl_6_bss_20; i++)
                {
#ifndef __MWERKS__
                    /* the original also reads lbl_6_bss_EF10[16] (past the array) */
                    if (i >= 16)
                        break;
#endif
                    if (i == j || lbl_6_bss_EF10[i].flags != 1)
                        continue;
                    dx = lbl_6_bss_EF10[i].pos.x - lbl_6_bss_EF10[j].pos.x;
                    dz = lbl_6_bss_EF10[i].pos.z - lbl_6_bss_EF10[j].pos.z;
                    dx = dx * dx;
                    dx = __fmadds(dz, dz, dx);
                    if (dx < 1.0f)
                    {
                        lbl_6_bss_EF10[j].pos.x = lbl_6_bss_EF10[j].unk20.x =
                            lbl_6_bss_EF10[i].pos.x + math_sqrt(1.010025f - dz * dz);
                        if (lbl_6_bss_EF10[j].pos.x < 0.000003f + lbl_6_bss_EF10[i].pos.x)
                            lbl_6_bss_EF10[j].pos.x = 0.01f + lbl_6_bss_EF10[i].pos.x;
                        break;
                    }
                }
            } while (i <= 9);
        }
    }

    if (gameOver != 0)
    {
        fade_screen_to_color(0x100, 0xFFFFFF, 4);
        lbl_6_bss_13 = 0;
        lbl_6_bss_D = 24;
        /* lbl_6_bss_16: no object ball left after the break */
        if (lbl_6_bss_24 == 0)
        {
            lbl_6_bss_16 = 1;
            for (i = 1; i < lbl_6_bss_20; i++)
            {
                if (lbl_6_bss_EF10[i].flags == 1)
                {
                    lbl_6_bss_16 = 0;
                    break;
                }
            }
        }
        else
            lbl_6_bss_16 = 0;
        if (lbl_6_bss_26 == 1)
        {
            fn_6_1145C(0, 1);
            g_smth_with_sound = 0;
            g_player_id_for_sound = 0;
            call_SoundReqID_arg_0(0x174);
        }
        else if ((s8)lbl_6_bss_16 != 0)
        {
            fn_6_1145C(1, 1);
            g_smth_with_sound = 0;
            g_player_id_for_sound = 0;
            call_SoundReqID_arg_0(0x384);
        }
        g_fade_track_volume(0, 8);
        cameras[0].eye.x = 0.0f;
        cameras[0].eye.y = 25.0f;
        cameras[0].eye.z = 33.36252f;
        if (lbl_6_bss_C == 0 || lbl_6_bss_C == 2 || lbl_6_bss_C == 3)
        {
            if (lbl_6_bss_C == 3 && lbl_6_bss_5F != -1 && lbl_6_bss_EF10[0].flags == 1
                && mathutil_sum_of_sq_2(lbl_6_bss_EF10[8].pos.x - lbl_6_rodata_820[lbl_6_bss_5F].pos.x,
                                        lbl_6_bss_EF10[8].pos.z - lbl_6_rodata_820[lbl_6_bss_5F].pos.z) < 9.0f)
                lbl_6_bss_60 = 1;
            else
                lbl_6_bss_60 = 0;
            if (lbl_6_bss_C == 3 && lbl_6_bss_EF10[8].flags != 1
                && (lbl_6_bss_F5D0[lbl_1_bss_176A] != 1 || (s8)lbl_6_bss_60 == 0 || lbl_6_bss_EF10[0].flags != 1))
                winner = 1 - lbl_1_bss_176A;
            else
                winner = lbl_1_bss_176A;
            lbl_6_bss_A80[winner].unk6++;
            lbl_6_bss_61 = winner;
            savedPlayer = lbl_1_bss_176A;
            lbl_1_bss_176A = winner;
            fn_6_1145C(14, 1);
            lbl_1_bss_176A = savedPlayer;
            if (lbl_6_bss_A80[winner].unk3 != 0)
                fn_1_3061C(0x152, 0x153);
            else
                fn_1_3061C(0x156, 0x157);
        }
        else
        {
            if (lbl_6_bss_A80[lbl_1_bss_176A].unk3 != 0)
                fn_1_3061C(0x152, 0x153);
            else
                fn_1_3061C(0x156, 0x157);
            if (lbl_6_bss_15 + 1 >= lbl_6_bss_14)
                fn_6_1145C(17, (s8)lbl_6_bss_A80[0].unk6);
        }
        lbl_6_bss_2 = 0;
        fn_6_2AEA0();
        return;
    }

    if ((s8)lbl_6_bss_12 == 0 || (lbl_6_bss_C == 3 && lbl_6_bss_11 == 8))
    {
        fn_6_1145C(3, 1);
        lbl_1_bss_176A = (lbl_1_bss_176A + 1) % lbl_6_bss_7F;
        lbl_6_bss_24++;
        g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
        g_player_id_for_sound = lbl_1_bss_176A;
        call_SoundReqID_arg_0(0x1E);
    }
    fn_6_8060();
    lbl_6_bss_D = 15;
    fn_6_14C00(2);
    lbl_6_bss_40 = 0;
}

/* State 23 (foul): after 2 s put the pocketed balls that must come back on the foot spot
 * (moved along the long axis past any ball in the way), choose the next object ball, pass the
 * turn to the next player and go to ball in hand (state 14). */
void fn_6_ACD0(void)
{
    int j;
    int i;
    int start;
    int end;
    float dx;
    float dz;
    float d;

    lbl_6_bss_EF10[0].unk68->flags |= 0x200000;
    if (lbl_6_bss_EF10[0].flags != 1 && lbl_6_bss_EF10[0].pos.y < 1.25f)
    {
        lbl_6_bss_EF10[0].pos.y = 0.125f + 0.9f * lbl_6_bss_EF10[0].pos.y;
        lbl_6_bss_EF10[0].flags = -2;
    }
    if (lbl_6_bss_30 > 120)
    {
        if ((s8)lbl_6_bss_1E == 1)
        {
            start = 1;
            end = lbl_6_bss_20;
        }
        else if (lbl_6_bss_C != 3)
        {
            start = lbl_6_bss_20 - 1;
            end = lbl_6_bss_20;
        }
        else
        {
            start = 8;
            end = 9;
        }
        for (i = start; i < end; i++)
        {
            if (lbl_6_bss_EF10[i].flags == 1)
                continue;
            if (!(((lbl_6_bss_C == 1 || lbl_6_bss_C == 0) && i == 9) || lbl_6_bss_EF10[i].pocketed == 1))
                continue;
            lbl_6_bss_EF10[i].flags = 1;
            lbl_6_bss_EF10[i].pos.x = 11.1209f;
            lbl_6_bss_EF10[i].pos.y = 0.5f;
            lbl_6_bss_EF10[i].pos.z = 0.02f * ((float)rand() / 32767.0f) - 0.01f;
            lbl_6_bss_EF10[i].unk38.x = 0.0f;
            lbl_6_bss_EF10[i].unk38.y = 0.0f;
            lbl_6_bss_EF10[i].unk38.z = 0.0f;
            do
            {
                for (j = 0; j < lbl_6_bss_20; j++)
                {
                    if (j == i || lbl_6_bss_EF10[j].flags != 1)
                        continue;
                    dx = lbl_6_bss_EF10[j].pos.x - lbl_6_bss_EF10[i].pos.x;
                    dz = lbl_6_bss_EF10[j].pos.z - lbl_6_bss_EF10[i].pos.z;
                    /* squared distance, dz kept for the respot offset */
                    dx = dx * dx;
                    dx = __fmadds(dz, dz, dx);
                    if (dx < 1.0f)
                    {
                        d = math_sqrt(1.010025f - dz * dz);
                        if (lbl_6_bss_EF10[i].pos.x > 0.0f)
                        {
                            lbl_6_bss_EF10[i].pos.x = d + lbl_6_bss_EF10[j].pos.x;
                            if (lbl_6_bss_EF10[i].pos.x > 21.181581f)
                                lbl_6_bss_EF10[i].pos.x = -11.1209f;
                            else if (lbl_6_bss_EF10[i].pos.x < 0.000003f + lbl_6_bss_EF10[j].pos.x)
                                lbl_6_bss_EF10[i].pos.x = 0.01f + lbl_6_bss_EF10[j].pos.x;
                        }
                        else
                        {
                            lbl_6_bss_EF10[i].pos.x = lbl_6_bss_EF10[j].pos.x - d;
                            if (lbl_6_bss_EF10[i].pos.x < -21.181581f)
                                lbl_6_bss_EF10[i].pos.x = -0.01f;
                            else if (lbl_6_bss_EF10[i].pos.x > lbl_6_bss_EF10[j].pos.x - 0.000003f)
                                lbl_6_bss_EF10[i].pos.x = lbl_6_bss_EF10[j].pos.x - 0.01f;
                        }
                        break;
                    }
                }
            } while (j < lbl_6_bss_20);
        }
        if (lbl_6_bss_C != 3)
        {
            for (j = 1; j < lbl_6_bss_20; j++)
            {
                if (lbl_6_bss_EF10[j].flags == 1)
                {
                    lbl_6_bss_5D = j;
                    break;
                }
            }
        }
        else
            lbl_6_bss_5D = fn_6_12D40(1 - lbl_1_bss_176A);
        for (j = 0; j < lbl_6_bss_20; j++)
        {
            lbl_6_bss_EF10[j].unk20 = lbl_6_bss_EF10[j].pos;
            lbl_6_bss_EF10[j].rot.x = 0.0f;
            lbl_6_bss_EF10[j].rot.y = 0.0f;
            lbl_6_bss_EF10[j].rot.z = 0.0f;
            lbl_6_bss_EF10[j].rot.w = 1.0f;
            lbl_6_bss_EF10[j].pocketed = 0;
        }
        lbl_6_bss_13 = 0;
        lbl_1_bss_176A = (lbl_1_bss_176A + 1) % lbl_6_bss_7F;
        lbl_6_bss_24++;
        g_smth_with_sound = 0;
        g_player_id_for_sound = 0;
        call_SoundReqID_arg_0(0x17B);
        lbl_6_bss_6C = 20.0f;
        lbl_6_bss_E = lbl_6_bss_D;
        lbl_6_bss_30 = 0;
        lbl_6_bss_D = 14;
        fn_6_14C00(3);
        fn_6_305E8();
        fn_6_7910();
        g_fade_track_volume(100, 8);
    }
}

/* fn_6_B498: neither player has won more than half of the games yet (inlined) */
static inline int fn_6_B498_match_open(void)
{
    int open = 0;

    if (lbl_6_bss_A80[0].unk6 < lbl_6_bss_14 / 2 + 1 && lbl_6_bss_A80[1].unk6 < lbl_6_bss_14 / 2 + 1)
        open = 1;
    return open;
}

#define RAND_UNIT() ((float)rand() / 32767.0f)
#define RAND_S16() ((s16)(rand() & 0x7FFF))

/* State 25 (game over): the last ball drops, then the pieces burst out of it (more after a
 * break-and-run or a match win), fall and settle on the table; at 2 s the cue ball's monkey
 * gets a free spot for the camera, after 3 s (or on A, fn_6_11C94) the result event starts.
 * Scatter/camera search use rand(): the same calls in the same order as the original. */
void fn_6_B498(void)
{
    s8 ball;
    s8 done;
    s8 burst;  /* also the try counter of the camera spot search */
    s8 open;
    int i;
    int j;
    int n;
    float r;
    float spread;  /* grows with the tries: radius around the cue ball */
    float dx;
    float dz;
    float limX;
    float limZ;
    float scale;

    if (lbl_6_bss_C == 2)
        ball = 15;
    else
        ball = fn_6_2C620();
    done = 0;
    if (lbl_6_bss_EF10[0].pos.y < 0.5f)
    {
        lbl_6_bss_EF10[0].flags = 1;
        lbl_6_bss_EF10[0].pos.y += 0.05f;
        if (lbl_6_bss_EF10[0].pos.y > 0.5f)
            lbl_6_bss_EF10[0].pos.y = 0.5f;
    }
    if (lbl_6_bss_C != 3 || (lbl_6_bss_F5D0[lbl_1_bss_176A] == 1 && (s8)lbl_6_bss_60 != 0))
        lbl_6_bss_EF10[0].unk68->flags |= 0x80000;
    else
        lbl_6_bss_EF10[0].unk68->flags |= 0x200000;
    for (i = 1; i < lbl_6_bss_20; i++)
    {
        if (lbl_6_bss_EF10[i].flags == 1 && (s8)fn_6_12CE0(i) != 0)
            lbl_6_bss_EF10[i].unk68->flags |= 0x80000;
    }

    if (lbl_6_bss_EF10[ball].flags != 0)
    {
        /* the last ball jumps up and falls back */
        lbl_6_bss_EF10[ball].pos.y += lbl_6_bss_EF10[ball].unk38.y;
        lbl_6_bss_EF10[ball].unk38.y -= 0.0063566193f;
        if (lbl_6_bss_EF10[ball].unk38.y < 0.0f)
        {
            /* break and run: no other ball left on the table */
            burst = 1;
            for (i = 2; i < lbl_6_bss_20 - 1; i++)
            {
                if (lbl_6_bss_EF10[i].flags == 1)
                {
                    burst = 0;
                    break;
                }
            }
            if (lbl_6_bss_EF10[1].flags != 1)
                burst = 0;
            lbl_6_bss_EF10[ball].flags = 0;
            for (i = 0; i < 0x40; i++)
            {
                if (burst != 0)
                {
                    lbl_6_bss_F628[i].active = 1;
                    lbl_6_bss_F628[i].pos.x = lbl_6_bss_EF10[ball].pos.x;
                    lbl_6_bss_F628[i].pos.y = lbl_6_bss_EF10[ball].pos.y;
                    lbl_6_bss_F628[i].pos.z = lbl_6_bss_EF10[ball].pos.z;
                    mtxa_from_identity();
                    switch ((rand() & 0x7FFF) % 5)
                    {
                    case 0:
                        mtxa_rotate_z_sin_cos(0.58778524f, 0.809017f);
                        break;
                    case 1:
                        mtxa_rotate_z_sin_cos(0.95105654f, -0.309017f);
                        break;
                    case 2:
                        mtxa_rotate_z_sin_cos(0.0f, -1.0f);
                        break;
                    case 3:
                        mtxa_rotate_z_sin_cos(-0.95105654f, -0.309017f);
                        break;
                    default:
                        mtxa_rotate_z_sin_cos(-0.58778524f, 0.809017f);
                        break;
                    }
                    mtxa_translate_xyz(0.018163564f, 0.0f, 0.0f);
                    lbl_6_bss_F628[i].vel.x = 0.0f;
                    lbl_6_bss_F628[i].vel.y = 0.1f * (RAND_UNIT() - 0.5f);
                    lbl_6_bss_F628[i].vel.z = 0.0f;
                    mtxa_tf_point(&lbl_6_bss_F628[i].vel, &lbl_6_bss_F628[i].vel);
                }
                else if ((s8)lbl_6_bss_16 != 0)
                {
                    lbl_6_bss_F628[i].active = 1;
                    lbl_6_bss_F628[i].pos.x = lbl_6_bss_EF10[ball].pos.x;
                    lbl_6_bss_F628[i].pos.y = lbl_6_bss_EF10[ball].pos.y;
                    lbl_6_bss_F628[i].pos.z = lbl_6_bss_EF10[ball].pos.z;
                    lbl_6_bss_F628[i].vel.x = RAND_UNIT() - 0.5f;
                    lbl_6_bss_F628[i].vel.y = RAND_UNIT() - 0.5f;
                    lbl_6_bss_F628[i].vel.z = 0.0f;
                    vec_normalize_len(&lbl_6_bss_F628[i].vel);
                    lbl_6_bss_F628[i].vel.x *= 0.04f;
                    lbl_6_bss_F628[i].vel.y *= 0.04f;
                    lbl_6_bss_F628[i].vel.z *= 0.04f;
                    lbl_6_bss_F628[i].vel.y -= 0.5 * (0.05000000074505806 - fabs(lbl_6_bss_F628[i].vel.x));
                }
                else if (lbl_6_bss_26 == 1)
                {
                    lbl_6_bss_F628[i].active = 1;
                    lbl_6_bss_F628[i].pos.x = lbl_6_bss_EF10[ball].pos.x;
                    lbl_6_bss_F628[i].pos.y = lbl_6_bss_EF10[ball].pos.y;
                    lbl_6_bss_F628[i].pos.z = lbl_6_bss_EF10[ball].pos.z;
                    lbl_6_bss_F628[i].vel.x = RAND_UNIT() - 0.5f;
                    lbl_6_bss_F628[i].vel.y = RAND_UNIT() - 0.5f;
                    lbl_6_bss_F628[i].vel.z = 0.0f;
                    vec_normalize_len(&lbl_6_bss_F628[i].vel);
                    lbl_6_bss_F628[i].vel.x *= 0.05f;
                    lbl_6_bss_F628[i].vel.y *= 0.05f;
                    lbl_6_bss_F628[i].vel.z *= 0.05f;
                }
                else
                {
                    open = fn_6_B498_match_open();
                    if (open != 0 && i > 9)
                    {
                        lbl_6_bss_F628[i].active = 0;
                        continue;
                    }
                    lbl_6_bss_F628[i].active = 1;
                    lbl_6_bss_F628[i].pos.x = lbl_6_bss_EF10[ball].pos.x;
                    lbl_6_bss_F628[i].pos.y = lbl_6_bss_EF10[ball].pos.y;
                    lbl_6_bss_F628[i].pos.z = lbl_6_bss_EF10[ball].pos.z;
                    lbl_6_bss_F628[i].vel.x = RAND_UNIT() - 0.5f;
                    lbl_6_bss_F628[i].vel.y = RAND_UNIT() - 0.5f;
                    lbl_6_bss_F628[i].vel.z = RAND_UNIT() - 0.5f;
                    vec_normalize_len(&lbl_6_bss_F628[i].vel);
                    scale = open != 0 ? 0.025f : 0.05f;
                    lbl_6_bss_F628[i].vel.x *= scale;
                    lbl_6_bss_F628[i].vel.y *= scale;
                    lbl_6_bss_F628[i].vel.z *= scale;
                }
                lbl_6_bss_F628[i].rotX = RAND_S16();
                lbl_6_bss_F628[i].rotY = RAND_S16();
                lbl_6_bss_F628[i].rotSpeedX = (RAND_S16() & 0x7FF) + 0x800;
                lbl_6_bss_F628[i].rotSpeedY = (RAND_S16() & 0x7FF) + 0x800;
                if (rand() & 1)
                    lbl_6_bss_F628[i].rotSpeedX = -lbl_6_bss_F628[i].rotSpeedX;
                if (rand() & 1)
                    lbl_6_bss_F628[i].rotSpeedY = -lbl_6_bss_F628[i].rotSpeedY;
            }
            g_smth_with_sound = 0;
            g_player_id_for_sound = 0;
            call_SoundReqID_arg_0(0x14D);
            lbl_6_bss_30 = 0;
        }
        else
        {
            for (i = 0; i < 0x40; i++)
                lbl_6_bss_F628[i].active = 0;
        }
    }
    else if (lbl_6_bss_EF10[ball].unkC > 0.9999999f)
    {
        /* the pieces fly */
        for (i = 0; i < 0x40; i++)
        {
            if (lbl_6_bss_F628[i].active == 0)
                continue;
            lbl_6_bss_F628[i].pos.x += lbl_6_bss_F628[i].vel.x;
            lbl_6_bss_F628[i].pos.y += lbl_6_bss_F628[i].vel.y;
            lbl_6_bss_F628[i].pos.z += lbl_6_bss_F628[i].vel.z;
            lbl_6_bss_F628[i].vel.y -= 0.00019864435f;
            lbl_6_bss_F628[i].rotX += lbl_6_bss_F628[i].rotSpeedX;
            lbl_6_bss_F628[i].rotY += lbl_6_bss_F628[i].rotSpeedY;
            if (lbl_6_bss_F628[i].pos.y < 0.0f)
                lbl_6_bss_F628[i].active = 0;
        }
        if (lbl_6_bss_30 == 120)
        {
            /* scatter them over the table, around the cue ball, away from each other and the balls */
            for (i = 0; i < 0x40; i++)
            {
                n = 0;
                do
                {
                    lbl_6_bss_F628[i].pos.x = 2.0f * (20.994953f * RAND_UNIT()) - 21.181581f - 0.186628f;
                    lbl_6_bss_F628[i].pos.z = 2.0f * (9.872791f * RAND_UNIT()) - 10.05942f - 0.186628f;
                    n++;
                    spread = 0.1f * n;
                } while (mathutil_sum_of_sq_2(lbl_6_bss_F628[i].pos.x - lbl_6_bss_EF10[0].pos.x,
                                              lbl_6_bss_F628[i].pos.z - lbl_6_bss_EF10[0].pos.z)
                         > (0.5f * spread) * (0.5f * spread));
                for (j = 0; j < i; j++)
                {
                    if (mathutil_sum_of_sq_2(lbl_6_bss_F628[i].pos.x - lbl_6_bss_F628[j].pos.x,
                                             lbl_6_bss_F628[i].pos.z - lbl_6_bss_F628[j].pos.z) < 0.13932005f)
                        break;
                }
                if (j != i)
                {
                    i--;
                    continue;
                }
                for (j = 0; j < lbl_6_bss_20; j++)
                {
                    if (lbl_6_bss_EF10[j].flags == 1
                        && mathutil_sum_of_sq_2(lbl_6_bss_EF10[j].pos.x - lbl_6_bss_F628[i].pos.x,
                                                lbl_6_bss_EF10[j].pos.z - lbl_6_bss_F628[i].pos.z) < 0.471458f)
                        break;
                }
                if (j != lbl_6_bss_20)
                    i--;
                else if (lbl_6_bss_F628[i].pos.y > 5.0f)
                    lbl_6_bss_F628[i].pos.y = 5.0f;
            }
            lbl_6_bss_EF10[ball].unkC = 0.0f;
            lbl_6_bss_EF10[ball].unk10 = 0.0f;
            lbl_6_bss_EF10[0].unkC = 1.0f;
            lbl_6_bss_EF10[0].unk10 = 0.0f;

            /* camera spot: 5 units from the cue ball, on the table, with a clear line to it */
            burst = 0;
            do
            {
                burst++;
                dx = RAND_UNIT() - 0.5f;
                dz = RAND_UNIT() - 0.5f;
                r = dx * dx + dz * dz;
                if (!(r > 0.000003f))
                    continue;
                if (lbl_6_bss_EF10[0].pos.x > 21.181581f || lbl_6_bss_EF10[0].pos.x < -21.181581f
                    || lbl_6_bss_EF10[0].pos.z > 10.05942f || lbl_6_bss_EF10[0].pos.z < -10.05942f)
                {
                    limX = 18.181581f;
                    limZ = 7.0594196f;
                }
                else
                {
                    limX = 21.181581f;
                    limZ = 10.05942f;
                }
                r = 5.0f * math_rsqrt(r);
                dx *= r;
                dz *= r;
                if (!(dx + lbl_6_bss_EF10[0].pos.x < limX && dx + lbl_6_bss_EF10[0].pos.x > -limX
                      && dz + lbl_6_bss_EF10[0].pos.z < limZ && dz + lbl_6_bss_EF10[0].pos.z > -limZ))
                    continue;
                for (i = 1; i < lbl_6_bss_20; i++)
                {
                    if (((lbl_6_bss_C == 0 || lbl_6_bss_C == 1) && i == 9) || (lbl_6_bss_C == 2 && i == 15)
                        || (lbl_6_bss_C == 3 && i == 8) || lbl_6_bss_EF10[i].flags != 1)
                        continue;
                    if (mathutil_sum_of_sq_2(lbl_6_bss_EF10[0].pos.x + dx - lbl_6_bss_EF10[i].pos.x,
                                             lbl_6_bss_EF10[0].pos.z + dz - lbl_6_bss_EF10[i].pos.z) < 4.84f)
                        break;
                    if (fn_1_10E394(lbl_6_bss_EF10[0].pos.x, lbl_6_bss_EF10[0].pos.z,
                                    lbl_6_bss_EF10[0].pos.x + dx, lbl_6_bss_EF10[0].pos.z + dz,
                                    lbl_6_bss_EF10[i].pos.x, lbl_6_bss_EF10[i].pos.z) < 0.5f)
                        break;
                }
                if (i == lbl_6_bss_20)
                    burst = -1;
            } while (burst > -1 && burst < 100);
            cameras[0].eye.x = lbl_6_bss_EF10[0].pos.x + dx;
            cameras[0].eye.z = lbl_6_bss_EF10[0].pos.z + dz;
            if (burst < 100)
                cameras[0].eye.y = 0.5f;
            else
                cameras[0].eye.y = 15.0f;
            lbl_6_bss_30 = 0;
            lbl_1_bss_1768 = 0x1800;
        }
    }
    else
    {
        /* the pieces settle on the cloth */
        for (i = 0; i < 0x40; i++)
        {
            if (fabs(lbl_6_bss_F628[i].pos.y - 0.373256f) > 1.1920928955078125e-07)
            {
                lbl_6_bss_F628[i].pos.y += lbl_6_bss_F628[i].vel.y;
                lbl_6_bss_F628[i].vel.y -= 0.00019864435f;
                if (lbl_6_bss_F628[i].pos.y < 0.373256f)
                    lbl_6_bss_F628[i].pos.y = 0.373256f;
            }
            lbl_6_bss_F628[i].rotX = 0;
            lbl_6_bss_F628[i].rotY += lbl_6_bss_F628[i].rotSpeedY;
        }
        if (lbl_6_bss_30 > 180)
            done = 1;
    }

    if (fn_6_11C94(1) != 0)
        done = 2;
    if (done != 0)
    {
        event_dest(0x13);
        event_init(0x13);
        g_fade_track_volume(100, 8);
        fn_6_2C21C();
        if (lbl_6_bss_6 != 0 && pad_status_groups[player_pad_map[0]].unk0[0].button != PAD_BUTTON_B)
            lbl_6_bss_6 = 0;
    }
}

