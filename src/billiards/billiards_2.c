/* Monkey Billiards: the minigame camera callback (aiming view, shot follow camera that keeps
 * the moving balls in frame, the overhead view presets, the debug flyover) (.text
 * 0x19C50-0x1CC80). Original file name (OSPanic): mini_billiards.c */
#include "billiards.h"

/* ---- DOL / main_loop ---- */
void debug_textdraw_set_pos(int x, int y);
void debug_textdraw_vsprintf_buf_1(char *fmt, ...);
void call_SoundReqID_arg_0(int soundId);
void mtxa_rotate_x_sin_cos(float sin, float cos);
void mtxa_rotate_y_sin_cos(float sin, float cos);
float math_sqrt_rsqrt(float x, float *sqrtOut);  /* returns 1/sqrt(x) */
void g_math_sin_cos_wrapper(s16 angle, float *sin, float *cos);
extern float lbl_1_data_6DC4;  /* camera.c: near plane for billiards' main sub-mode */

#ifndef __MWERKS__
/* PC: this DOL entry point is a label inside Sega's asm math library, which the port does not
   export; same results. */
#define g_math_sin_cos_wrapper billiards2_g_math_sin_cos_wrapper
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

/* ---- billiards_4.c ---- */
s8 fn_6_2C620(void);  /* the ball the player has to hit */

/* ---- this TU ---- */
void fn_6_1B400(struct Camera *camera, struct Ball *ball);
int fn_6_1C344(Vec *dirs, float *radii, int count, Vec *outDir, float *outFov, float aspect,
               float tanScale, float yShift);
void fn_6_1C70C(struct Camera *camera, struct Ball *ball);

/* ---- .bss 0x10878-0x108A4: camera state (one pool, so only its first object has a symbol in
   the target; the others are named by address). 0x108A4 and 0x108A8 are fn_6_1C70C's
   statics. The "= 0" initializers place the objects in definition order; tentative ones would
   be laid out in first-use order. ---- */
s8 lbl_6_bss_10878 = 0;     /* 0x10878 debug: benchmark flyover camera on (debug dip, Z on pad 2 + B on pad 1) */
float lbl_6_bss_1087C = 0;  /* 0x1087C 0.975 x the viewport width */
float lbl_6_bss_10880 = 0;  /* 0x10880 half of that */
s8 lbl_6_bss_10884 = 0;     /* 0x10884 overhead view: stick pushed sideways (wait for release) */
s8 lbl_6_bss_10885 = 0;     /* 0x10885 overhead view: stick pushed up/down */
s8 lbl_6_bss_10886 = 0;     /* 0x10886 overhead view: 0 whole table, 1-9 the 3x3 table sections */
s8 lbl_6_bss_10887 = 0;     /* 0x10887 follow camera: turning towards the wanted direction */
s8 lbl_6_bss_10888 = 0;     /* 0x10888 follow camera: FOV narrowing slowly */
Vec lbl_6_bss_1088C;        /* 0x1088C previous eye */
Vec lbl_6_bss_10898;        /* 0x10898 previous wanted view direction */

/* .data 0x660-0x6A8: fn_6_1AD14's jump table, then fn_6_1C70C's static lbl_6_data_688 and its
   string */

/* Minigame camera callback: aiming view, shot follow camera, overhead view, end zoom. */
void fn_6_19C50(struct Camera *camera, struct Ball *ball)
{
    Vec pts[16];
    float radii[16];
    Vec d;
    Vec eye;
    Vec look;
    Vec dir;
    Vec sum;
    Vec p;
    float sinA;
    float cosA;
    float cosB;
    float horiz;
    float dx, dy, dz;
    float sq, rsH, rsV;
    float scale;
    s16 yaw;
    s16 pitch;
    int i;
    s8 count;

    if (g_some_other_flags & 0xA)
        return;
    if (camera == &cameras[1])
        return;
    if (camera == &cameras[2])
    {
        /* copy of the main camera (mirrored when 16 balls are on the table) */
        struct Camera *main = &cameras[0];
        s8 farPlane = 0;

        camera->rotX = main->rotX;
        camera->rotZ = 0;
        if (lbl_6_bss_20 == 16)
        {
            camera->rotY = main->rotY + 0x8000;
            camera->eye.x = -main->eye.x;
            camera->eye.z = -main->eye.z;
            camera->lookAt.x = -main->lookAt.x;
            camera->lookAt.z = -main->lookAt.z;
        }
        else
        {
            camera->rotY = main->rotY;
            camera->eye.x = main->eye.x;
            camera->eye.z = main->eye.z;
            camera->lookAt.x = main->lookAt.x;
            camera->lookAt.z = main->lookAt.z;
        }
        camera->eye.y = main->eye.y;
        camera->lookAt.y = main->lookAt.y;
        if ((u16)main->rotY != 0 || (u16)main->rotX != 0xC000)
        {
            look.x = camera->lookAt.x - camera->eye.x;
            look.y = camera->lookAt.y - camera->eye.y;
            look.z = camera->lookAt.z - camera->eye.z;
            if (vec_dot_normalized_safe(&look, &camera->eye) < -0.5f)
            {
                float len = mathutil_vec_len(&camera->eye);

                if (len > 30.0f)
                {
                    lbl_1_data_6DC4 = len - 29.0f;
                    farPlane = 1;
                }
            }
        }
        if (farPlane == 0)
            lbl_1_data_6DC4 = 0.17320509f / lbl_6_bss_70;
        return;
    }

    lbl_6_bss_1087C = 0.975f * lbl_1_bss_2434;
    lbl_6_bss_10880 = 0.5f * lbl_6_bss_1087C;
    if ((dip_switches & DIP_DEBUG) && (pad_status_groups[1].unk0[0].button & PAD_TRIGGER_Z)
        && (pad_status_groups[0].unk0[2].button & PAD_BUTTON_B))
        lbl_6_bss_10878 = 1 - lbl_6_bss_10878;
    if (lbl_6_bss_10878 != 0 && camera == &cameras[0])
    {
        fn_6_1C70C(camera, ball);
        return;
    }
    if (lbl_6_bss_D == 18 || lbl_6_bss_D == 19)
        return;
    if ((u8)(lbl_6_bss_D - 10) <= 2 || (u8)(lbl_6_bss_D - 20) <= 1 || (lbl_6_bss_D == 24 && (s8)lbl_6_bss_2 < 2)
        || (u8)(lbl_6_bss_D - 22) <= 1 || (u8)(lbl_6_bss_D - 25) <= 1 || lbl_6_bss_D == 8)
    {
        fn_6_1B400(camera, ball);
        return;
    }
    if (lbl_6_bss_D == 27)
    {
        /* zoom in and tilt up */
        if (lbl_1_bss_1768 > 0x1000)
            lbl_1_bss_1768 -= 0x100;
        if (camera->lookAt.y < 2.322f)
            camera->lookAt.y += 0.01f;
        lbl_6_bss_70 = math_tan(lbl_1_bss_1768 >> 1);
        d.x = camera->lookAt.x - camera->eye.x;
        d.y = camera->lookAt.y - camera->eye.y;
        d.z = camera->lookAt.z - camera->eye.z;
        camera->rotY = math_atan2(d.x, d.z) - 0x8000;
        camera->rotX = math_atan2(d.y, math_sqrt(mathutil_sum_of_sq_2(d.x, d.z)));
        return;
    }
    if (lbl_6_bss_D == 24 && (s8)lbl_6_bss_2 == 2)
    {
        /* look at the ball to hit */
        if (lbl_6_bss_8 <= lbl_6_bss_A)
        {
            s8 target;

            lbl_1_bss_1768 = 0x2000;
            lbl_6_bss_70 = math_tan(lbl_1_bss_1768 >> 1);
            target = fn_6_2C620();
            camera->lookAt.x = lbl_6_bss_EF10[target].pos.x;
            camera->lookAt.y = 0.75f;
            camera->lookAt.z = lbl_6_bss_EF10[target].pos.z;
            d.x = camera->lookAt.x - camera->eye.x;
            d.y = camera->lookAt.y - camera->eye.y;
            d.z = camera->lookAt.z - camera->eye.z;
            camera->rotY = math_atan2(d.x, d.z) - 0x8000;
            camera->rotX = math_atan2(d.y, math_sqrt(mathutil_sum_of_sq_2(d.x, d.z)));
        }
    }
    else
    {
        /* aiming: orbit around lbl_6_data_170 at distance lbl_6_bss_6C */
        lbl_1_bss_1768 = 0x1000;
        lbl_6_bss_70 = math_tan(lbl_1_bss_1768 >> 1);
        if (lbl_6_bss_6C < 10.0f)
            lbl_6_bss_6C = 10.0f;
        if (lbl_6_bss_6C > 111.208405f)
            lbl_6_bss_6C = 111.208405f;
        yaw = lbl_6_bss_66 + lbl_6_bss_68;
        pitch = lbl_6_bss_64;
        if (pitch != -0x4000)
        {
            pitch = -(s16)(8192.0f * (lbl_6_bss_6C / 100.0f));
            if (pitch < -0xB00)
                pitch = -0xB00;
        }
        g_math_sin_cos_wrapper(-pitch, &sinA, &cosA);
        eye.y = lbl_6_data_170.y + sinA * lbl_6_bss_6C;
        cosA = cosA * lbl_6_bss_6C;
        g_math_sin_cos_wrapper(-yaw, &sinA, &cosB);
        eye.x = lbl_6_data_170.x - cosA * sinA;
        eye.z = lbl_6_data_170.z + cosA * cosB;
        d.x = eye.x - lbl_6_data_170.x;
        d.y = eye.y - lbl_6_data_170.y;
        d.z = eye.z - lbl_6_data_170.z;
        vec_normalize_len(&d);
        if (lbl_6_bss_D == 15)
        {
            /* keep the cue ball and ball lbl_6_bss_5D in the picture: look between them */
            pts[0].x = lbl_6_bss_EF10[0].pos.x;
            pts[0].y = lbl_6_bss_EF10[0].pos.y;
            pts[0].z = lbl_6_bss_EF10[0].pos.z;
            radii[0] = 0.5f;
            pts[1].x = lbl_6_bss_EF10[lbl_6_bss_5D].pos.x;
            pts[1].y = lbl_6_bss_EF10[lbl_6_bss_5D].pos.y;
            pts[1].z = lbl_6_bss_EF10[lbl_6_bss_5D].pos.z;
            radii[1] = 0.5f;
            count = 2;
            for (i = 0; i < count; i++)
            {
                dx = pts[i].x - eye.x;
                dy = pts[i].y - eye.y;
                dz = pts[i].z - eye.z;
                scale = math_rsqrt(dx * dx + dy * dy + dz * dz);
                radii[i] *= scale;
                pts[i].x = dx * scale;
                pts[i].y = dy * scale;
                pts[i].z = dz * scale;
            }
            sum.x = 0.0f;
            sum.y = 0.0f;
            sum.z = 0.0f;
            for (i = 0; i < count; i++)
            {
                sum.x += pts[i].x;
                sum.y += pts[i].y;
                sum.z += pts[i].z;
            }
            scale = 1.0f / count;
            sum.x *= scale;
            sum.y *= scale;
            sum.z *= scale;
            dir = sum;
            vec_normalize_len(&dir);
            mtxa_from_identity();
            sq = dir.x * dir.x + dir.z * dir.z;
            if (sq < 0.0001f)
                sq = 0.0001f;
            rsH = math_sqrt_rsqrt(sq, &horiz);
            rsV = math_rsqrt(sq + dir.y * dir.y);
            mtxa_rotate_y_sin_cos(dir.x * rsH, dir.z * rsH);
            mtxa_rotate_x_sin_cos(dir.y * rsV, -rsV * horiz);
            for (i = 0; i < count; i++)
            {
                mtxa_rigid_inv_tf_point(&pts[i], &p);
                scale = 1.0f / p.z;
                p.x *= scale;
                p.y *= scale;
                p.z *= scale;
                if (radii[i] + fabs(p.y) > 0.8333333f * lbl_6_bss_70)
                    break;
                if (radii[i] + fabs(p.x) > 1.3333334f * lbl_6_bss_70 * (lbl_6_bss_1087C / 640.0f))
                    break;
            }
            if (i != count)
            {
                /* they do not fit: back off and try again */
                lbl_6_bss_6C += 0.2f;
                lbl_6_bss_7E++;
                if ((s8)lbl_6_bss_7E < 20)
                    fn_6_19C50(camera, ball);
                return;
            }
            lbl_6_data_170.x = dir.x + eye.x;
            lbl_6_data_170.y = dir.y + eye.y;
            lbl_6_data_170.z = dir.z + eye.z;
            d.x = lbl_6_data_170.x - eye.x;
            d.y = lbl_6_data_170.y - eye.y;
            d.z = lbl_6_data_170.z - eye.z;
            yaw = math_atan2(d.x, d.z) - 0x8000;
            pitch = math_atan2(d.y, math_sqrt(mathutil_sum_of_sq_2(d.x, d.z)));
        }
        camera->rotX = pitch;
        camera->rotY = yaw;
        camera->rotZ = 0;
        camera->lookAt.x = lbl_6_data_170.x;
        camera->lookAt.y = lbl_6_data_170.y;
        camera->lookAt.z = lbl_6_data_170.z;
        camera->eye = eye;
    }
}

/* Aiming view input: orbit with the C stick, zoom with C up/down; Y switches to the overhead
 * view (returns 1 then). */
s8 fn_6_1A9B8(void)
{
    s16 stick;

    lbl_6_data_170.x = lbl_6_bss_EF10[0].pos.x;
    lbl_6_data_170.y = 1.0f + lbl_6_bss_EF10[0].pos.y;
    lbl_6_data_170.z = lbl_6_bss_EF10[0].pos.z;
    if (lbl_6_bss_68 == 0)
        lbl_6_bss_66 = math_atan2(-lbl_6_bss_EF10[0].unk38.x, -lbl_6_bss_EF10[0].unk38.z);
    lbl_6_bss_64 = -0x800;
    stick = lbl_6_bss_F5D4->unk0[0].substickX;
    if (stick <= 15 && stick >= -15)
    {
        if (stick > 0)
            stick = 1;
        else if (stick < 0)
            stick = -1;
        else
            stick = 0;
    }
    else if (stick == 60 || stick == -60)
        stick = 4.266667f * stick;
    else
        stick = 2.511111f * (s16)(stick - 15.0f);
    lbl_6_bss_68 += stick;
    if (lbl_6_bss_F5D4->unk0[0].substickY >= 15)
        lbl_6_bss_6C -= 1.0f;
    else if (lbl_6_bss_F5D4->unk0[0].substickY <= -15)
        lbl_6_bss_6C += 1.0f;
    if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_Y) && (s8)lbl_6_bss_10 == 0)
    {
        lbl_6_bss_10 = 1;
        call_SoundReqID_arg_0(0x10C);
        lbl_6_data_170.x = 0.0f;
        lbl_6_data_170.y = 0.0f;
        lbl_6_data_170.z = 0.0f;
        lbl_6_bss_64 = -0x4000;
        lbl_6_bss_66 = 0;
        lbl_6_bss_68 = 0;
        lbl_6_bss_6C = modeCtrl.wideMode ? 79.0f : 94.0f;
        return 1;
    }
    return 0;
}

/* Overhead view input: the C stick picks one of the 3x3 table sections, B goes back to the
 * whole table; Y (or B on the whole table) returns to the aiming view (returns 1 then). */
s8 fn_6_1AD14(void)
{
    float x;
    float z;
    float dist;

    if (lbl_6_bss_30 < 2)
    {
        lbl_6_bss_10886 = 0;
        lbl_6_bss_10884 = 0;
        lbl_6_bss_10885 = 0;
    }
    if (lbl_6_bss_10886 == 0
        && ((lbl_6_bss_10884 == 0 && abs(lbl_6_bss_F5D4->unk0[0].substickX) > 20)
            || (lbl_6_bss_10885 == 0 && abs(lbl_6_bss_F5D4->unk0[0].substickY) > 20)))
        lbl_6_bss_10886 = 5;
    if (lbl_6_bss_10884 == 0)
    {
        if (lbl_6_bss_F5D4->unk0[0].substickX <= -20)
        {
            if (lbl_6_bss_10886 % 3 != 1)
                lbl_6_bss_10886 -= 1;
            lbl_6_bss_10884 = 1;
        }
        else if (lbl_6_bss_F5D4->unk0[0].substickX >= 20)
        {
            if (lbl_6_bss_10886 % 3 != 0)
                lbl_6_bss_10886++;
            lbl_6_bss_10884 = 1;
        }
    }
    else if (abs(lbl_6_bss_F5D4->unk0[0].substickX) <= 20)
        lbl_6_bss_10884 = 0;
    if (lbl_6_bss_10885 == 0)
    {
        if (lbl_6_bss_F5D4->unk0[0].substickY >= 20)
        {
            if (lbl_6_bss_10886 > 3)
                lbl_6_bss_10886 -= 3;
            lbl_6_bss_10885 = 1;
        }
        else if (lbl_6_bss_F5D4->unk0[0].substickY <= -20)
        {
            if (lbl_6_bss_10886 < 7)
                lbl_6_bss_10886 += 3;
            lbl_6_bss_10885 = 1;
        }
    }
    else if (abs(lbl_6_bss_F5D4->unk0[0].substickY) <= 20)
        lbl_6_bss_10885 = 0;
    if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_B) && lbl_6_bss_30 > 30 && lbl_6_bss_10886 != 0)
    {
        lbl_6_bss_30 = 0;
        lbl_6_bss_10886 = 0;
        call_SoundReqID_arg_0(0x10D);
    }
    switch (lbl_6_bss_10886)
    {
    case 0:
        x = 0.0f;
        z = 0.0f;
        if (modeCtrl.wideMode)
            dist = 79.0f;
        else
            dist = 94.0f;
        break;
    case 1:
        x = -14.457091f;
        z = -5.56042f;
        if (modeCtrl.wideMode)
            dist = 31.6f;
        else
            dist = 37.600002f;
        break;
    case 2:
        x = 0.0f;
        z = -5.56042f;
        if (modeCtrl.wideMode)
            dist = 31.6f;
        else
            dist = 37.600002f;
        break;
    case 3:
        x = 14.457091f;
        z = -5.56042f;
        if (modeCtrl.wideMode)
            dist = 31.6f;
        else
            dist = 37.600002f;
        break;
    case 4:
        x = -14.457091f;
        z = 0.0f;
        if (modeCtrl.wideMode)
            dist = 31.6f;
        else
            dist = 37.600002f;
        break;
    case 5:
        x = 0.0f;
        z = 0.0f;
        if (modeCtrl.wideMode)
            dist = 31.6f;
        else
            dist = 37.600002f;
        break;
    case 6:
        x = 14.457091f;
        z = 0.0f;
        if (modeCtrl.wideMode)
            dist = 31.6f;
        else
            dist = 37.600002f;
        break;
    case 7:
        x = -14.457091f;
        z = 5.56042f;
        if (modeCtrl.wideMode)
            dist = 31.6f;
        else
            dist = 37.600002f;
        break;
    case 8:
        x = 0.0f;
        z = 5.56042f;
        if (modeCtrl.wideMode)
            dist = 31.6f;
        else
            dist = 37.600002f;
        break;
    case 9:
        x = 14.457091f;
        z = 5.56042f;
        if (modeCtrl.wideMode)
            dist = 31.6f;
        else
            dist = 37.600002f;
        break;
    }
    lbl_6_data_170.x = 0.9f * lbl_6_data_170.x + 0.1f * x;
    lbl_6_data_170.z = 0.9f * lbl_6_data_170.z + 0.1f * z;
    lbl_6_bss_6C = 0.9f * lbl_6_bss_6C + 0.1f * dist;
    if (((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_Y)
         || (lbl_6_bss_6C > 90.0f && (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_B)))
        && (s8)lbl_6_bss_10 == 0)
    {
        lbl_6_bss_10 = 1;
        lbl_6_data_170.x = lbl_6_bss_EF10[0].pos.x;
        lbl_6_data_170.y = 1.0f + lbl_6_bss_EF10[0].pos.y;
        lbl_6_data_170.z = lbl_6_bss_EF10[0].pos.z;
        lbl_6_bss_66 = math_atan2(-lbl_6_bss_EF10[0].unk38.x, -lbl_6_bss_EF10[0].unk38.z);
        lbl_6_bss_68 = 0;
        lbl_6_bss_64 = -0x800;
        lbl_6_bss_6C = 20.0f;
        call_SoundReqID_arg_0(0x10C);
        return 1;
    }
    return 0;
}

/* Shot / placement camera: keeps every ball on the table in the picture (the eye stays put;
 * direction and FOV follow the balls smoothly). */
void fn_6_1B400(struct Camera *camera, struct Ball *ball)
{
    float aspect;
    float tanScale;
    float yShift;
    float dx, dy, dz;
    float ux, uy, uz;
    float scale;
    float marginX;
    float marginY;
    float dist;
    float t;
    float k;
    int count;
    int i;
    s8 smooth;
    s16 dFov;
    Vec pts[16];
    float radii[16];
    Vec rel;
    Vec dir;
    Vec d;
    float fov;

    if ((u8)(lbl_6_bss_D - 10) <= 2 || lbl_6_bss_D == 23 || lbl_6_bss_D == 25 || lbl_6_bss_D == 8)
    {
        smooth = 0;
        marginX = 0.0f;
        marginY = 0.0f;
    }
    else
    {
        smooth = 1;
        marginX = 48.0f;
        marginY = 48.0f;
    }
    if ((u8)(lbl_6_bss_D - 9) <= 2 || lbl_6_bss_D == 12)
    {
        if (cameras[0].eye.y > 10.0f)
        {
            aspect = ((400.0f - marginY) - 64.0f) / (((lbl_6_bss_1087C - 96.0f) - 64.0f) - marginX);
            tanScale = 480.0f / ((400.0f - marginY) - 64.0f);
            yShift = 0.0f;
        }
        else
        {
            aspect = (400.0f - marginY) / ((lbl_6_bss_1087C - 96.0f) - marginX);
            tanScale = 480.0f / (400.0f - marginY);
            yShift = 0.0f;
        }
    }
    else if ((u8)(lbl_6_bss_D - 20) <= 2 || lbl_6_bss_D == 8)
    {
        aspect = (272.0f - marginY) / (lbl_6_bss_1087C - marginX);
        tanScale = 480.0f / (272.0f - marginY);
        yShift = -0.32f;
    }
    else if (lbl_6_bss_D == 23)
    {
        aspect = (120.0f - marginY) / ((lbl_6_bss_1087C - 280.0f) - marginX);
        tanScale = 480.0f / (120.0f - marginY);
        yShift = 0.32f;
    }
    else
    {
        aspect = (400.0f - marginY) / (lbl_6_bss_1087C - marginX);
        tanScale = 480.0f / (400.0f - marginY);
        yShift = 0.0f;
    }
    if (lbl_6_bss_30 <= 1)
    {
        lbl_6_bss_1088C = cameras[0].eye;
        lbl_6_bss_10887 = 0;
        lbl_6_bss_10888 = 0;
        lbl_6_bss_10898.x = camera->lookAt.x - camera->eye.x;
        lbl_6_bss_10898.y = camera->lookAt.y - camera->eye.y;
        lbl_6_bss_10898.z = camera->lookAt.z - camera->eye.z;
    }
    if (lbl_6_bss_D == 21 && camera->eye.y < 15.0f)
        camera->eye.y += 0.2f;

    /* fade the balls' weights in (all at once), then out */
    count = 0;
    for (i = 0; i < lbl_6_bss_20; i++)
    {
        if (lbl_6_bss_EF10[i].unkC > 0.0f && lbl_6_bss_EF10[i].unk10 > 0.0f)
        {
            lbl_6_bss_EF10[i].unkC += lbl_6_bss_EF10[i].unk10;
            if (lbl_6_bss_EF10[i].unkC > 1.0f)
                lbl_6_bss_EF10[i].unkC = 1.0f;
            else
                count++;
        }
    }
    if (count == 0)
    {
        for (i = 0; i < lbl_6_bss_20; i++)
        {
            if (lbl_6_bss_EF10[i].unkC > 0.0f && lbl_6_bss_EF10[i].unk10 < 0.0f)
            {
                lbl_6_bss_EF10[i].unkC += lbl_6_bss_EF10[i].unk10;
                if (lbl_6_bss_EF10[i].unkC < 0.0f)
                    lbl_6_bss_EF10[i].unkC = 0.0f;
            }
        }
    }

    /* the fully weighted balls give the direction */
    for (count = 0, i = 0; i < lbl_6_bss_20; i++)
    {
        if (lbl_6_bss_EF10[i].unkC > 0.9999999f)
        {
            pts[count].x = lbl_6_bss_EF10[i].pos.x;
            pts[count].y = lbl_6_bss_EF10[i].pos.y;
            if (pts[count].y < 0.5f)
                pts[count].y = 0.5f;
            pts[count].z = lbl_6_bss_EF10[i].pos.z;
            radii[count] = 0.5f;
            dx = pts[count].x - camera->eye.x;
            dy = pts[count].y - camera->eye.y;
            dz = pts[count].z - camera->eye.z;
            scale = math_rsqrt(dx * dx + dy * dy + dz * dz);
            radii[count] *= scale;
            pts[count].x = dx * scale;
            pts[count].y = dy * scale;
            pts[count].z = dz * scale;
            count++;
        }
    }
    fn_6_1C344(pts, radii, count, &dir, &fov, aspect, tanScale, yShift);
    /* then all of them, pulled towards it by their weight */
    for (count = 0, i = 0; i < lbl_6_bss_20; i++)
    {
        if (lbl_6_bss_EF10[i].unkC > 0.0f)
        {
            pts[count].x = lbl_6_bss_EF10[i].pos.x;
            pts[count].y = lbl_6_bss_EF10[i].pos.y;
            if (pts[count].y < 0.5f)
                pts[count].y = 0.5f;
            pts[count].z = lbl_6_bss_EF10[i].pos.z;
            radii[count] = 0.5f;
            ux = pts[count].x - camera->eye.x;
            uy = pts[count].y - camera->eye.y;
            uz = pts[count].z - camera->eye.z;
            scale = math_rsqrt(ux * ux + uy * uy + uz * uz);
            radii[count] *= scale;
            pts[count].x = ux * scale;
            pts[count].y = uy * scale;
            pts[count].z = uz * scale;
            pts[count].x = dir.x + (pts[count].x - dir.x) * lbl_6_bss_EF10[i].unkC;
            pts[count].y = dir.y + (pts[count].y - dir.y) * lbl_6_bss_EF10[i].unkC;
            pts[count].z = dir.z + (pts[count].z - dir.z) * lbl_6_bss_EF10[i].unkC;
            radii[count] *= lbl_6_bss_EF10[i].unkC;
            count++;
        }
    }
    fn_6_1C344(pts, radii, count, &dir, &fov, aspect, tanScale, yShift);

    /* FOV: widen at once, narrow slowly */
    dFov = (int)fov - lbl_1_bss_1768;
    if (lbl_6_bss_30 <= 1 && lbl_6_bss_D != 12 && lbl_6_bss_D != 22
        && (lbl_6_bss_D != 25 || lbl_6_bss_EF10[9].flags == 1))
        lbl_1_bss_1768 = fov;
    else if (fov > lbl_1_bss_1768)
    {
        lbl_1_bss_1768 = fov;
        lbl_6_bss_10888 = 0;
    }
    else if (lbl_6_bss_10888 != 0)
    {
        if (dFov == 0)
            lbl_6_bss_10888 = 0;
        else
        {
            if (dFov < -0x20)
                dFov = -0x20;
            lbl_1_bss_1768 += dFov;
        }
    }
    else if (dFov < -0x100)
    {
        lbl_6_bss_10888 = 1;
        if (dFov < -0x20)
            dFov = -0x20;
        lbl_1_bss_1768 += dFov;
    }
    if (lbl_1_bss_1768 > 0x6000)
        lbl_1_bss_1768 = 0x6000;
    lbl_6_bss_70 = math_tan(lbl_1_bss_1768 >> 1);

    /* direction: move the look-at with the eye, then turn towards the wanted direction */
    vec_normalize_len(&dir);
    rel.x = camera->lookAt.x - lbl_6_bss_1088C.x;
    rel.y = camera->lookAt.y - lbl_6_bss_1088C.y;
    rel.z = camera->lookAt.z - lbl_6_bss_1088C.z;
    vec_normalize_len(&rel);
    camera->lookAt.x = rel.x + camera->eye.x;
    camera->lookAt.y = rel.y + camera->eye.y;
    camera->lookAt.z = rel.z + camera->eye.z;
    rel.x = dir.x - (camera->lookAt.x - camera->eye.x);
    rel.y = dir.y - (camera->lookAt.y - camera->eye.y);
    rel.z = dir.z - (camera->lookAt.z - camera->eye.z);
    dist = math_sqrt(rel.x * rel.x + rel.y * rel.y + rel.z * rel.z);
    if (smooth == 0 || (lbl_6_bss_30 <= 1 && lbl_6_bss_D != 12 && lbl_6_bss_D != 22))
    {
        camera->lookAt.x = dir.x + camera->eye.x;
        camera->lookAt.y = dir.y + camera->eye.y;
        camera->lookAt.z = dir.z + camera->eye.z;
    }
    else
    {
        if (lbl_6_bss_10887 == 0)
        {
            if (!(dist > 0.1f * lbl_6_bss_70))
                goto done;
            lbl_6_bss_10887 = 1;
        }
        {
            if (dist > 0.1f * lbl_6_bss_70)
            {
                /* too far off: drag the direction along to within the tolerance */
                if (0)  /* never runs; taking &d keeps d in memory, as in the target */
                    vec_normalize_len(&d);
                t = 1.0f - (0.1f * lbl_6_bss_70) / dist;
                d.x = (camera->lookAt.x + rel.x * t) - camera->eye.x;
                d.y = (camera->lookAt.y + rel.y * t) - camera->eye.y;
                d.z = (camera->lookAt.z + rel.z * t) - camera->eye.z;
                rel.x = d.x - lbl_6_bss_10898.x;
                rel.y = d.y - lbl_6_bss_10898.y;
                rel.z = d.z - lbl_6_bss_10898.z;
                camera->lookAt.x = camera->eye.x + d.x;
                camera->lookAt.y = camera->eye.y + d.y;
                camera->lookAt.z = camera->eye.z + d.z;
            }
            else if (dist < 0.025f * lbl_6_bss_70)
                lbl_6_bss_10887 = 0;
            else
            {
                t = 0.25f * (dist / lbl_6_bss_70);
                if (t > 0.3f)
                    t = 0.3f;
                k = 1.0f - t;
                rel.x = dir.x + camera->eye.x;
                rel.y = dir.y + camera->eye.y;
                rel.z = dir.z + camera->eye.z;
                camera->lookAt.x = rel.x * t + camera->lookAt.x * k;
                camera->lookAt.y = rel.y * t + camera->lookAt.y * k;
                camera->lookAt.z = rel.z * t + camera->lookAt.z * k;
            }
        }
    }
done:
    lbl_6_bss_10898 = dir;
    rel.x = camera->lookAt.x - camera->eye.x;
    rel.y = camera->lookAt.y - camera->eye.y;
    rel.z = camera->lookAt.z - camera->eye.z;
    camera->rotY = math_atan2(rel.x, rel.z) - 0x8000;
    camera->rotX = math_atan2(rel.y, math_sqrt(mathutil_sum_of_sq_2(rel.x, rel.z)));
    camera->rotZ = 0;
    lbl_6_bss_1088C = camera->eye;
}

/* Finds the view direction (outDir) that centres the balls given as unit view directions and
 * angular radii, and the FOV (outFov, s16 angle units) that fits them for the given aspect
 * (height/width of the usable screen area) and scale; yShift moves them up or down the
 * screen. Returns the iterations used. */
int fn_6_1C344(Vec *dirs, float *radii, int count, Vec *outDir, float *outFov, float aspect,
               float tanScale, float yShift)
{
    Vec p;
    Vec center;
    float horiz;
    float sq;
    float rsH;
    float rsV;
    float v;
    float maxX, maxY, minX, minY;
    float half;
    int i;
    int iter;

    outDir->x = 0.0f;
    outDir->y = 0.0f;
    outDir->z = 0.0f;
    for (i = 0; i < count; i++)
    {
        outDir->x += dirs[i].x;
        outDir->y += dirs[i].y;
        outDir->z += dirs[i].z;
    }
    v = 1.0f / count;
    outDir->x *= v;
    outDir->y *= v;
    outDir->z *= v;
    vec_normalize_len(outDir);
    iter = 0;
    do
    {
        /* project onto the plane z = -1 of a view along outDir, recentre on the bounding box */
        mtxa_from_identity();
        sq = outDir->x * outDir->x + outDir->z * outDir->z;
        if (sq < 0.0001f)
            sq = 0.0001f;
        rsH = math_sqrt_rsqrt(sq, &horiz);
        rsV = math_rsqrt(sq + outDir->y * outDir->y);
        mtxa_rotate_y_sin_cos(outDir->x * rsH, outDir->z * rsH);
        mtxa_rotate_x_sin_cos(outDir->y * rsV, -rsV * horiz);
        maxX = maxY = minX = minY = 0.0f;
        for (i = 0; i < count; i++)
        {
            mtxa_rigid_inv_tf_vec(&dirs[i], &p);
            v = -1.0f / p.z;
            p.x *= v;
            p.y *= v;
            v = p.x + radii[i];
            if (v > maxX)
                maxX = v;
            v = p.x - radii[i];
            if (v < minX)
                minX = v;
            v = p.y + radii[i];
            if (v > maxY)
                maxY = v;
            v = p.y - radii[i];
            if (v < minY)
                minY = v;
        }
        center.x = 0.5f * (maxX + minX);
        center.y = 0.5f * (maxY + minY);
        center.z = -1.0f;
        mtxa_tf_vec(&center, outDir);
        vec_normalize_len(outDir);
        iter++;
    } while ((fabs(center.x) > 3e-6f || fabs(center.y) > 3e-6f) && iter < 1000);
    maxX *= aspect;
    if (maxX > maxY)
        half = maxX;
    else
        half = maxY;
    *outFov = math_atan(half * tanScale) * 2;
    if (fabs(yShift) > 0.0)
    {
        mtxa_tf_vec_xyz(center.x, center.y + tanScale * (yShift * half), center.z, outDir);
        vec_normalize_len(outDir);
    }
    return iter;
}

/* Debug flyover (benchmark): sweeps the eye over a 50x50 grid around the table, looking in four
 * directions per row pass, and prints the time run and the total time. */
void fn_6_1C70C(struct Camera *camera, struct Ball *ball)
{
    static s32 lbl_6_bss_108A4;  /* 0x108A4 frames run */
    static s8 lbl_6_bss_108A8;   /* 0x108A8 look direction 0-3 */
    static Vec lbl_6_data_688 = { -50.0f, 0.0f, -50.0f };  /* 0x688 eye */
    s32 total = 250000;
    float lookX;
    float lookY;
    float lookZ;
    float dx, dy, dz;

    lbl_6_bss_108A4++;
    lbl_6_data_688.x += 2.0f;
    if (lbl_6_data_688.x > 50.0f)
    {
        lbl_6_data_688.x = -50.0f;
        lbl_6_data_688.z += 2.0f;
        if (lbl_6_data_688.z > 50.0f)
        {
            lbl_6_data_688.z = -50.0f;
            lbl_6_bss_108A8++;
            if (lbl_6_bss_108A8 > 3)
            {
                lbl_6_bss_108A8 = 0;
                lbl_6_data_688.y += 2.0f;
            }
        }
    }
    switch (lbl_6_bss_108A8)
    {
    case 0:
        lookX = 1.0f + lbl_6_data_688.x;
        lookY = lbl_6_data_688.y;
        lookZ = lbl_6_data_688.z;
        break;
    case 1:
        lookX = lbl_6_data_688.x - 1.0f;
        lookY = 2.0f + lbl_6_data_688.y;
        lookZ = lbl_6_data_688.z;
        break;
    case 2:
        lookX = lbl_6_data_688.x - 1.0f;
        lookY = lbl_6_data_688.y - 1.0f;
        lookZ = lbl_6_data_688.z - 1.7320508f;
        break;
    case 3:
    default:
        lookX = lbl_6_data_688.x - 1.0f;
        lookY = lbl_6_data_688.y - 1.0f;
        lookZ = 1.7320508f + lbl_6_data_688.z;
        break;
    }
    lbl_1_bss_1768 = 0x5555;
    lbl_6_bss_70 = math_tan(lbl_1_bss_1768 >> 1);
    camera->eye.x = lbl_6_data_688.x;
    camera->eye.y = lbl_6_data_688.y;
    camera->eye.z = lbl_6_data_688.z;
    camera->lookAt.x = lookX;
    camera->lookAt.y = lookY;
    camera->lookAt.z = lookZ;
    dx = camera->lookAt.x - camera->eye.x;
    dy = camera->lookAt.y - camera->eye.y;
    dz = camera->lookAt.z - camera->eye.z;
    camera->rotY = math_atan2(dx, dz) - 0x8000;
    dx = dx * dx;  /* squared horizontal distance */
    dx = __fmadds(dz, dz, dx);
    camera->rotX = math_atan2(dy, math_sqrt(dx));
    debug_textdraw_set_pos(1, 35);
    debug_textdraw_vsprintf_buf_1("%dh%dm%ds %dh%dm%ds",
                                  lbl_6_bss_108A4 / 60 / 60 / 60, lbl_6_bss_108A4 / 60 / 60 % 60,
                                  lbl_6_bss_108A4 / 60 % 60, total / 60 / 60 / 60, total / 60 / 60 % 60,
                                  total / 60 % 60);
}
