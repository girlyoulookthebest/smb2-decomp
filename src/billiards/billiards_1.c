/* Monkey Billiards: ball physics (.text 0x1508C-0x19C50). One frame of ball motion is
 * simulated as a sequence of sub-steps: find the earliest collision (cushion face, cushion
 * end, ball pair, pocket) along every ball's straight path, move to it, resolve it, repeat.
 * Original file name (OSPanic): mini_billiards.c */
#include "billiards.h"

/* ---- main_loop ---- */
void debug_textdraw_set_pos(int x, int y);
int debug_textdraw_vsprintf_buf_0(char *fmt, ...);
void debug_textdraw_vsprintf_buf_1(char *fmt, ...);
int g_some_printf_function_2(int unused, char *fmt, ...);
void call_SoundReqID_arg_0(int soundId);
void mtxa_rotate_y_sin_cos(float sin, float cos);
void mtxa_rotate_z_sin_cos(float sin, float cos);
void g_math_unk6(Quat *q);
/* float parameter moved forward (ABI-identical on GC; the PC shim defines them this way) */
void g_math_unk7(Quat *q, float t, Vec *out, Vec *axis);
void g_math_unk8(Quat *out, float t, Vec *in, Vec *axis);
void g_math_unk10(Quat *a, Quat *b);
void g_math_unk11(Quat *a, Quat *b);
void quat_mult(Quat *dst, Quat *a, Quat *b);
void quat_slerp(Quat *out, Quat *a, Quat *b, float t);
#ifdef __MWERKS__
double quat_to_axis_angle(Quat *q, Vec *axis);
#else
float quat_to_axis_angle(Quat *q, Vec *axis);  /* the PC shim returns float */
#endif
/* skeleton.c geometry helpers. The original's prototypes list the float parameters at other
   positions (ABI-identical on GC, where argument evaluation follows the prototype) and the
   segment distance with float parameters; the PC build uses skeleton.c's real ones. */
#ifdef __MWERKS__
int fn_1_10E0D8(Vec *a, Vec *b, float r1, Vec *c, Vec *d, float r2, float *out);
float fn_1_10E394(float x1, float y1, float x2, float y2, float px, float py);
int fn_1_10E5B8(Vec *a, Vec *b, Vec *c, float r, Vec *out, s8 which, float *tOut);
#define SWEEP_SPHERES(r1, r2, a, b, c, d, out) fn_1_10E0D8(a, b, r1, c, d, r2, out)
#define SWEEP_CIRCLE_POINT(r, a, b, c, out, which, t) fn_1_10E5B8(a, b, c, r, out, which, t)
#else
int fn_1_10E0D8(float r1, float r2, Vec *a, Vec *b, Vec *c, Vec *d, float *out);
float fn_1_10E394(double x1, double y1, double x2, double y2, double px, double py);
int fn_1_10E5B8(float r, Vec *a, Vec *b, Vec *c, Vec *out, s8 which, float *tOut);
#define SWEEP_SPHERES fn_1_10E0D8
#define SWEEP_CIRCLE_POINT fn_1_10E5B8
#endif
extern u32 g_smth_with_sound;
extern u32 g_player_id_for_sound;

/* ---- billiards.c ---- */
void fn_6_F12C(s16 delay, s32 soundId);
void fn_6_1145C(s8 a, int b);
s8 fn_6_12C10(s8 ballId, s8 player);


/* ---- .data 0x430-0x660 ---- */

/* unreferenced */
static u8 lbl_6_data_430[0x170] = {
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

#define BALL_RADIUS 0.5f
#define MAX_EVENTS 52

#define BALL lbl_6_bss_EF10
#define CUSHION lbl_6_rodata_0
#define POCKET lbl_6_rodata_820
/* a cushion's three planes, read as the rows of its frame matrix */
#define CUSHION_MTX(j) ((float (*)[4])lbl_6_bss_C0[j].planes)

/* the ball neither moves nor spins */
#define BALL_AT_REST(b) (mathutil_vec_sq_len(&(b).unk38) < FLT_EPSILON && fabs((b).rot.w) > 0.99999988f)

/* distance in the xz plane */
#define DIST_XZ(a, b) math_sqrt(mathutil_sum_of_sq_2((a).x - (b).x, (a).z - (b).z))

/* Advance all balls by one frame: fn_6_18E44 (rolling, friction, the position step), then
 * find and resolve the collisions in time order (at most 48 sub-steps per shot).
 * mode 1 = a real shot (rules, fouls, sounds); mode 2 = the ball the cue ball hits is not
 * moved by the collision. */
/* initial values of fn_6_1508C's axis vectors; named objects, so the function addresses its
   literals one by one (anonymous aggregate initializers make MWCC pool .rodata) */
static const Vec lbl_6_rodata_BB0 = {0.0f, 1.0f, 0.0f};
static const Vec lbl_6_rodata_BBC = {0.0f, 0.0f, 1.0f};
static const Vec lbl_6_rodata_BC8 = {0.0f, 0.0f, -1.0f};

void fn_6_1508C(s8 mode)
{
    s8 evType[MAX_EVENTS];
    s8 evBall[MAX_EVENTS];
    s8 evOther[MAX_EVENTS];
    Vec up = lbl_6_rodata_BB0;
    Vec zAxis = lbl_6_rodata_BBC;
    Vec down = lbl_6_rodata_BC8;
    Vec localPos;
    Vec localPrev;
    Vec hitPos;
    Vec corner;
    Vec circleHit;
    Vec startA;
    Vec startB;
    Vec pocket;
    Vec posA;
    Vec posB;
    Vec velA;
    Vec velB;
    Vec dir;
    Vec axis;
    Quat localRot;
    float scale;
    float best;
    float dx;
    float dy;
    float len3;
    float t0;      /* also the bisection step */
    float d;
    float dz;
    float d2;      /* also the spin, the swap temporary and a debug distance (one variable in the original) */
    float invLen;
    float rem;
    float t;
    float impact;
    float len;
    float tHit;
    int i;
    int j;
    s8 n;

    fn_6_18E44(mode);
    impact = 0.0f;
    n = 0;
    while (n >= 0 && lbl_6_bss_4 < 48)
    {
        n = -1;
        best = 1.1f;

        /* find the earliest collision(s) of this sub-t0 */
        for (i = 0; i < lbl_6_bss_20; i++)
        {
            if (BALL[i].flags != 1)
                continue;
            if (!BALL_AT_REST(BALL[i]))
            {
                /* cushions */
                for (j = 0; j < 52; j++)
                {
                    mtxa_from_mtx(CUSHION_MTX(j));
                    mtxa_rigid_inv_tf_point(&BALL[i].pos, &localPos);
                    mtxa_rigid_inv_tf_point(&BALL[i].unk20, &localPrev);
                    if (localPrev.z > BALL_RADIUS && localPos.z <= BALL_RADIUS)
                    {
                        float back;

                        t = BALL[i].stepT + (localPrev.z - BALL_RADIUS) / (-localPos.z + localPrev.z) * (1.0 - BALL[i].stepT);
                        back = 1.0f - t;
                        hitPos.x = BALL[i].pos.x - back * BALL[i].unk38.x;
                        hitPos.y = BALL[i].pos.y - back * BALL[i].unk38.y;
                        hitPos.z = BALL[i].pos.z - back * BALL[i].unk38.z;
                        mtxa_rigid_inv_tf_point(&hitPos, &hitPos);
                        if (hitPos.x < CUSHION[j].halfLen && hitPos.x > -CUSHION[j].halfLen)
                        {
                            if (fabs(t - best) <= FLT_EPSILON)
                            {
                                n++;
                                evType[n] = BILLIARDS_HIT_CUSHION;
                                evBall[n] = i;
                                evOther[n] = j;
                                lbl_6_bss_44++;
                                continue;
                            }
                            if (t < best)
                            {
                                n = 0;
                                best = t;
                                evType[n] = BILLIARDS_HIT_CUSHION;
                                evBall[n] = i;
                                evOther[n] = j;
                                continue;
                            }
                        }
                    }
                    /* the cushion's end */
                    if (fn_1_10E394(localPos.x, localPos.z, localPrev.x, localPrev.z, CUSHION[j].halfLen, 0.0f) < 0.499997f)
                    {
                        corner.x = CUSHION[j].halfLen;
                        corner.y = BALL_RADIUS;
                        corner.z = 0.0f;
                        if ((s8)SWEEP_CIRCLE_POINT(BALL_RADIUS, &localPrev, &localPos, &corner, &circleHit, -1, &t) != 0)
                        {
                            t = t * (1.0f - BALL[i].stepT) + BALL[i].stepT;
                            if (t < best)
                            {
                                n = 0;
                                best = t;
                                evType[n] = BILLIARDS_HIT_CORNER;
                                evBall[n] = i;
                                evOther[n] = j;
                            }
                        }
                    }
                }
            }

            /* other balls */
            for (j = i + 1; j < lbl_6_bss_20; j++)
            {
                if (BALL[j].flags != 1)
                    continue;
                if (BALL_AT_REST(BALL[i]) && BALL_AT_REST(BALL[j]))
                    continue;
                if (BALL[i].lastHitType == BILLIARDS_HIT_BALL && BALL[j].lastHitType == BILLIARDS_HIT_BALL
                 && j == BALL[i].lastHitId && i == BALL[j].lastHitId)
                    continue;
                /* both paths start at the later of the two balls' sub-t0 starts */
                if (BALL[i].stepT < FLT_EPSILON && BALL[j].stepT < FLT_EPSILON)
                {
                    startA.x = BALL[i].unk20.x;
                    startA.y = BALL[i].unk20.y;
                    startA.z = BALL[i].unk20.z;
                    startB.x = BALL[j].unk20.x;
                    startB.y = BALL[j].unk20.y;
                    startB.z = BALL[j].unk20.z;
                    t0 = 0.0f;
                }
                else if (BALL[i].stepT > BALL[j].stepT)
                {
                    float a, b, s;

                    t0 = BALL[i].stepT;
                    a = 1.0f - t0;
                    b = t0 - BALL[j].stepT;
                    s = 1.0f / (1.0f - BALL[j].stepT);
                    startA.x = BALL[i].unk20.x;
                    startA.y = BALL[i].unk20.y;
                    startA.z = BALL[i].unk20.z;
                    startB.x = s * (a * BALL[j].unk20.x + b * BALL[j].pos.x);
                    startB.y = s * (a * BALL[j].unk20.y + b * BALL[j].pos.y);
                    startB.z = s * (a * BALL[j].unk20.z + b * BALL[j].pos.z);
                }
                else if (BALL[i].stepT <= BALL[j].stepT)
                {
                    float a, b, s;

                    t0 = BALL[j].stepT;
                    a = 1.0f - t0;
                    b = t0 - BALL[i].stepT;
                    s = 1.0f / (1.0f - BALL[i].stepT);
                    startB.x = BALL[j].unk20.x;
                    startB.y = BALL[j].unk20.y;
                    startB.z = BALL[j].unk20.z;
                    startA.x = s * (a * BALL[i].unk20.x + b * BALL[i].pos.x);
                    startA.y = s * (a * BALL[i].unk20.y + b * BALL[i].pos.y);
                    startA.z = s * (a * BALL[i].unk20.z + b * BALL[i].pos.z);
                }
                else
                    continue;
                if (SWEEP_SPHERES(BALL_RADIUS, BALL_RADIUS, &startA, &BALL[i].pos, &startB, &BALL[j].pos, &t) != 0)
                {
                    tHit = t0 + t * (1.0f - t0);
                    /* refine by bisection until the balls just touch */
                    t0 = 0.5 * tHit;
                    do
                    {
                        float dist;

                        startA.x = BALL[i].pos.x - (1.0 - tHit) * BALL[i].unk38.x;
                        startA.y = BALL[i].pos.y - (1.0 - tHit) * BALL[i].unk38.y;
                        startA.z = BALL[i].pos.z - (1.0 - tHit) * BALL[i].unk38.z;
                        startB.x = BALL[j].pos.x - (1.0 - tHit) * BALL[j].unk38.x;
                        startB.y = BALL[j].pos.y - (1.0 - tHit) * BALL[j].unk38.y;
                        startB.z = BALL[j].pos.z - (1.0 - tHit) * BALL[j].unk38.z;
                        dist = DIST_XZ(startA, startB);
                        if (dist < 1.0000001f)
                            tHit -= t0;
                        else if (dist > 1.0010002f)
                            tHit += t0;
                        else
                            break;
                        t0 *= 0.5f;
                    } while (t0 > (double)1.5e-6f);
                    if (fabs(tHit - best) <= FLT_EPSILON)
                    {
                        n++;
                        evType[n] = BILLIARDS_HIT_BALL;
                        evBall[n] = i;
                        evOther[n] = j;
                        lbl_6_bss_44++;
                        if (dip_switches & DIP_DISP)
                        {
                            debug_textdraw_set_pos(20, 2);
                            debug_textdraw_vsprintf_buf_1("same time %d\n", lbl_6_bss_44);
                        }
                    }
                    if (tHit < best)
                    {
                        n = 0;
                        best = tHit;
                        evType[n] = BILLIARDS_HIT_BALL;
                        evBall[n] = i;
                        evOther[n] = j;
                    }
                }
            }

            /* pockets */
            for (j = 0; j < 6; j++)
            {
                if (BALL[i].flags != 1)
                    continue;
                if (mathutil_vec_sq_len(&BALL[i].unk38) < FLT_EPSILON)
                    continue;
                pocket.x = POCKET[j].pos.x;
                pocket.y = POCKET[j].pos.y;
                pocket.z = POCKET[j].pos.z;
                if (SWEEP_SPHERES(BALL_RADIUS, POCKET[j].radius - BALL_RADIUS, &BALL[i].unk20, &BALL[i].pos, &pocket, &pocket, &t) != 0
                 && t > 0.0f)
                {
                    tHit = t * (1.0 - BALL[i].stepT) + BALL[i].stepT;
                    if (fabs(tHit - best) <= FLT_EPSILON)
                    {
                        n++;
                        evType[n] = BILLIARDS_HIT_POCKET;
                        evBall[n] = i;
                        evOther[n] = j;
                        lbl_6_bss_44++;
                        if (dip_switches & DIP_DISP)
                        {
                            debug_textdraw_set_pos(20, 2);
                            debug_textdraw_vsprintf_buf_1("same time %d\n", lbl_6_bss_44);
                        }
                    }
                    if (tHit < best)
                    {
                        n = 0;
                        best = tHit;
                        evType[n] = BILLIARDS_HIT_POCKET;
                        evBall[n] = i;
                        evOther[n] = j;
                    }
                }
            }
        }

        if (n >= 0)
        {
            /* resolve the first event that is not a ball pair, else the first event */
            if (n == 0)
                i = n;
            else
            {
                for (i = 0; i <= n; i++)
                {
                    if (evType[i] != BILLIARDS_HIT_BALL)
                        break;
                }
            }
            if (i == n + 1)
                i = 0;
            BALL[evBall[i]].unk2 = 0;
            switch (evType[i])
            {
            case BILLIARDS_HIT_CUSHION:
                mtxa_from_mtx(CUSHION_MTX(evOther[i]));
                rem = 1.0 - best;
                BALL[evBall[i]].unk20.x = BALL[evBall[i]].pos.x - rem * BALL[evBall[i]].unk38.x;
                BALL[evBall[i]].unk20.y = BALL[evBall[i]].pos.y - rem * BALL[evBall[i]].unk38.y;
                BALL[evBall[i]].unk20.z = BALL[evBall[i]].pos.z - rem * BALL[evBall[i]].unk38.z;
                mathutil_vec_len(&BALL[evBall[i]].unk38);
                mtxa_rigid_inv_tf_vec(&BALL[evBall[i]].unk38, &velA);
                impact = fabs(velA.z);
                velA.z = -velA.z;
                /* the d2 about the cushion normal turns into sideways velocity */
                g_math_unk11(&BALL[evBall[i]].rot, &localRot);
                g_math_unk7(&localRot, 0.5f, &velB, &zAxis);
                d2 = fabs(velB.y);
                velB.y = 0.0f;
                dir = velA;
                vec_normalize_len(&dir);
                velB.x += dir.x * d2;
                velB.z += dir.z * d2;
                d2 = quat_to_axis_angle(&BALL[evBall[i]].rot, &axis);
                d2 = math_sqrt(0.5f * (0.5f * (d2 * d2)) + mathutil_vec_sq_len(&velA));
                velA.x += velB.x;
                velA.z += velB.z;
                vec_normalize_len(&velA);
                velA.x *= d2;
                velA.z *= d2;
                if (velA.z < 0.0f)
                    velA.z = -0.0f;
                mtxa_tf_vec(&velA, &BALL[evBall[i]].unk38);
                BALL[evBall[i]].unk38.x *= 0.95f;
                BALL[evBall[i]].unk38.z *= 0.95f;
                BALL[evBall[i]].rot.x = 0.0f;
                BALL[evBall[i]].rot.y = 0.0f;
                BALL[evBall[i]].rot.z = 0.0f;
                BALL[evBall[i]].rot.w = 1.0f;
                BALL[evBall[i]].unk38.y = 0.0f;
                BALL[evBall[i]].pos.x = BALL[evBall[i]].unk20.x + rem * BALL[evBall[i]].unk38.x;
                BALL[evBall[i]].pos.y = BALL[evBall[i]].unk20.y + rem * BALL[evBall[i]].unk38.y;
                BALL[evBall[i]].pos.z = BALL[evBall[i]].unk20.z + rem * BALL[evBall[i]].unk38.z;
                BALL[evBall[i]].stepT = best;
                break;
            case BILLIARDS_HIT_CORNER:
                mtxa_from_mtx(CUSHION_MTX(evOther[i]));
                mtxa_tf_point_xyz(CUSHION[evOther[i]].halfLen, BALL_RADIUS, 0.0f, &posB);
                goto corner;
            case BILLIARDS_HIT_CORNER_NEG:
                mtxa_from_mtx(CUSHION_MTX(evOther[i]));
                mtxa_tf_point_xyz(-CUSHION[evOther[i]].halfLen, 0.0f, 0.0f, &posB);
            corner:
                rem = 1.0f - best;
                posA.x = BALL[evBall[i]].pos.x - rem * BALL[evBall[i]].unk38.x;
                posA.y = BALL[evBall[i]].pos.y - rem * BALL[evBall[i]].unk38.y;
                posA.z = BALL[evBall[i]].pos.z - rem * BALL[evBall[i]].unk38.z;
                if (DIST_XZ(posA, posB) < 0.499997f)
                {
                    DIST_XZ(posA, posB);
                    if (dip_switches & DIP_DISP)
                    {
                        debug_textdraw_set_pos(24, 3);
                        debug_textdraw_vsprintf_buf_0("kado illigal.%d %f", evBall[i], DIST_XZ(posA, posB));
                        g_some_printf_function_2(1, "old:%14.6e\n", DIST_XZ(posA, posB));
                    }
                }
                /* frame with x pointing from the ball to the corner */
                dx = posB.x - posA.x;
                dy = 0.0f;
                dz = posB.z - posA.z;
                d2 = dx * dx + dz * dz;
                if (d2 < 0.000001f)
                {
                    dx = 0.001f;
                    dz = 0.0f;
                    d2 = dx * dx + dz * dz;
                }
                len = math_sqrt(d2);
                invLen = 1.0 / len;
                len3 = 1.0 / math_sqrt(d2 + dy * dy);
                mtxa_from_identity();
                mtxa_translate(&posA);
                mtxa_rotate_y_sin_cos(dx * invLen, dz * invLen);
                mtxa_rotate_z_sin_cos(dy * len3, len3 * len);
                mtxa_rigid_inv_tf_vec(&BALL[evBall[i]].unk38, &velA);
                impact = fabs(velA.z);
                if (velA.z < 0.0f)
                {
                    velA.x = -velA.x;
                    velA.y = -velA.y;
                    velA.z = -velA.z;
                    BALL[evBall[i]].unk38.x = -BALL[evBall[i]].unk38.x;
                    BALL[evBall[i]].unk38.y = -BALL[evBall[i]].unk38.y;
                    BALL[evBall[i]].unk38.z = -BALL[evBall[i]].unk38.z;
                    if (dip_switches & DIP_DISP)
                    {
                        debug_textdraw_set_pos(24, 4);
                        debug_textdraw_vsprintf_buf_0("Reverse kado %d", lbl_6_bss_3C);
                    }
                }
                else
                {
                    velA.z = -velA.z;
                    mtxa_tf_vec(&velA, &BALL[evBall[i]].unk38);
                }
                BALL[evBall[i]].pos.x = posA.x + rem * BALL[evBall[i]].unk38.x;
                BALL[evBall[i]].pos.y = posA.y + rem * BALL[evBall[i]].unk38.y;
                BALL[evBall[i]].pos.z = posA.z + rem * BALL[evBall[i]].unk38.z;
                BALL[evBall[i]].unk20.x = posA.x;
                BALL[evBall[i]].unk20.y = posA.y;
                BALL[evBall[i]].unk20.z = posA.z;
                if (fn_1_10E394(BALL[evBall[i]].pos.x, BALL[evBall[i]].pos.z, BALL[evBall[i]].unk20.x,
                                BALL[evBall[i]].unk20.z, posB.x, posB.z) < 0.499997f)
                {
                    fn_1_10E394(BALL[evBall[i]].pos.x, BALL[evBall[i]].pos.z, BALL[evBall[i]].unk20.x,
                                BALL[evBall[i]].unk20.z, posB.x, posB.z);
                    DIST_XZ(BALL[evBall[i]].unk20, posB);
                    DIST_XZ(BALL[evBall[i]].pos, posB);
                    if (dip_switches & DIP_DISP)
                    {
                        debug_textdraw_set_pos(24, 3);
                        debug_textdraw_vsprintf_buf_0("KADO illigal.%d %12.6e", evBall[i],
                            fn_1_10E394(BALL[evBall[i]].pos.x, BALL[evBall[i]].pos.z, BALL[evBall[i]].unk20.x,
                                        BALL[evBall[i]].unk20.z, posB.x, posB.z));
                        d2 = DIST_XZ(BALL[evBall[i]].unk20, posB);
                        tHit = DIST_XZ(BALL[evBall[i]].pos, posB);
                        g_some_printf_function_2(1, "KADO:%14.6e %14.6e %14.6e\n",
                            fn_1_10E394(BALL[evBall[i]].pos.x, BALL[evBall[i]].pos.z, BALL[evBall[i]].unk20.x,
                                        BALL[evBall[i]].unk20.z, posB.x, posB.z),
                            d2, tHit);
                    }
                }
                BALL[evBall[i]].stepT = best;
                break;
            case BILLIARDS_HIT_BALL:
                BALL[evOther[i]].unk2 = 0;
                if (lbl_6_bss_11 == 0)
                {
                    /* the first ball the cue ball touches */
                    lbl_6_bss_11 = (evBall[i] != 0) ? evBall[i] : evOther[i];
                    if (mode == 1)
                    {
                        if ((lbl_6_bss_C != 3 && lbl_6_bss_11 != lbl_6_bss_5D)
                         || (lbl_6_bss_C == 3 && lbl_6_bss_2B == 0 && lbl_6_bss_F5D0[lbl_1_bss_176A] != 1
                             && fn_6_12C10(lbl_6_bss_11, lbl_1_bss_176A) == 0))
                        {
                            g_smth_with_sound = 0;
                            g_player_id_for_sound = 0;
                            fn_6_F12C(30, 0x179);
                        }
                    }
                }
                rem = 1.0f - best;
                posA.x = BALL[evBall[i]].pos.x - rem * BALL[evBall[i]].unk38.x;
                posA.y = BALL[evBall[i]].pos.y - rem * BALL[evBall[i]].unk38.y;
                posA.z = BALL[evBall[i]].pos.z - rem * BALL[evBall[i]].unk38.z;
                posB.x = BALL[evOther[i]].pos.x - rem * BALL[evOther[i]].unk38.x;
                posB.y = BALL[evOther[i]].pos.y - rem * BALL[evOther[i]].unk38.y;
                posB.z = BALL[evOther[i]].pos.z - rem * BALL[evOther[i]].unk38.z;
                if (dip_switches & DIP_DISP)
                {
                    d = math_sqrt(mathutil_sum_of_sq_3(posA.x - posB.x, posA.y - posB.y, posA.z - posB.z));
                    if (d > 1.005f)
                    {
                        debug_textdraw_set_pos(20, 3);
                        debug_textdraw_vsprintf_buf_0("coli illigal.%d %d\n", evBall[i], evOther[i]);
                    }
                    if (d < 0.9999999f)
                    {
                        debug_textdraw_set_pos(20, 3);
                        debug_textdraw_vsprintf_buf_0("coli illigal.%d %d %f %f\n", evBall[i], evOther[i], d, best);
                    }
                }
                /* frame with x pointing from ball A to ball B */
                dx = posB.x - posA.x;
                dy = posB.y - posA.y;
                dz = posB.z - posA.z;
                d2 = dx * dx + dz * dz;
                if (d2 < 0.000001f)
                {
                    dx = 0.001f;
                    dz = 0.0f;
                    d2 = dx * dx + dz * dz;
                }
                len = math_sqrt(d2);
                invLen = 1.0 / len;
                len3 = math_sqrt(d2 + dy * dy);
                mtxa_from_identity();
                mtxa_translate(&posA);
                mtxa_rotate_y_sin_cos(dx * invLen, dz * invLen);
                mtxa_rotate_z_sin_cos(dy * len3, len3 * len);
                mtxa_rigid_inv_tf_vec(&BALL[evBall[i]].unk38, &velA);
                mtxa_rigid_inv_tf_vec(&BALL[evOther[i]].unk38, &velB);
                /* follow / draw: the striking ball's d2 along the collision axis */
                g_math_unk11(&BALL[evBall[i]].rot, &localRot);
                if (fabs(localRot.w) < 0.99999988f)
                {
                    g_math_unk7(&localRot, 0.5f, &dir, &up);
                    if (dir.z > 0.0f)
                    {
                        if (dir.z > velA.z)
                        {
                            dir.z -= velA.z;
                            velA.z *= 2.0f;
                        }
                        else
                        {
                            dir.z = 0.0f;
                            velA.z += dir.z;
                        }
                        g_math_unk8(&localRot, 0.5f, &dir, &up);
                        g_math_unk10(&localRot, &BALL[evBall[i]].rot);
                    }
                }
                /* equal masses: exchange the velocity components along the collision axis */
                impact = fabs(velA.z - velB.z);
                d2 = velA.z;
                velA.z = velB.z;
                velB.z = d2;
                mtxa_tf_vec(&velA, &BALL[evBall[i]].unk38);
                mtxa_tf_vec(&velB, &BALL[evOther[i]].unk38);
                if (mathutil_vec_sq_len(&BALL[evBall[i]].unk38) > 1.9985948f)
                {
                    scale = 1.4137167f * math_rsqrt(mathutil_vec_sq_len(&BALL[evBall[i]].unk38));
                    BALL[evBall[i]].unk38.x *= scale;
                    BALL[evBall[i]].unk38.y *= scale;
                    BALL[evBall[i]].unk38.z *= scale;
                }
                if (mathutil_vec_sq_len(&BALL[evOther[i]].unk38) > 1.9985948f)
                {
                    scale = 1.4137167f * math_rsqrt(mathutil_vec_sq_len(&BALL[evOther[i]].unk38));
                    BALL[evOther[i]].unk38.x *= scale;
                    BALL[evOther[i]].unk38.y *= scale;
                    BALL[evOther[i]].unk38.z *= scale;
                }
                BALL[evBall[i]].unk38.y = 0.0f;
                BALL[evOther[i]].unk38.y = 0.0f;
                BALL[evBall[i]].pos.x = posA.x + rem * BALL[evBall[i]].unk38.x;
                BALL[evBall[i]].pos.y = posA.y + rem * BALL[evBall[i]].unk38.y;
                BALL[evBall[i]].pos.z = posA.z + rem * BALL[evBall[i]].unk38.z;
                BALL[evBall[i]].unk20.x = posA.x;
                BALL[evBall[i]].unk20.y = posA.y;
                BALL[evBall[i]].unk20.z = posA.z;
                BALL[evBall[i]].stepT = best;
                if (mode == 2)
                    break;
                BALL[evOther[i]].pos.x = posB.x + rem * BALL[evOther[i]].unk38.x;
                BALL[evOther[i]].pos.y = posB.y + rem * BALL[evOther[i]].unk38.y;
                BALL[evOther[i]].pos.z = posB.z + rem * BALL[evOther[i]].unk38.z;
                BALL[evOther[i]].unk20.x = posB.x;
                BALL[evOther[i]].unk20.y = posB.y;
                BALL[evOther[i]].unk20.z = posB.z;
                BALL[evOther[i]].stepT = best;
                break;
            case BILLIARDS_HIT_POCKET:
                rem = 1.0 - best;
                BALL[evBall[i]].unk20.x = BALL[evBall[i]].pos.x = BALL[evBall[i]].pos.x - rem * BALL[evBall[i]].unk38.x;
                BALL[evBall[i]].unk20.y = BALL[evBall[i]].pos.y = BALL[evBall[i]].pos.y - rem * BALL[evBall[i]].unk38.y;
                BALL[evBall[i]].unk20.z = BALL[evBall[i]].pos.z = BALL[evBall[i]].pos.z - rem * BALL[evBall[i]].unk38.z;
                if (mode == 1)
                {
                    lbl_6_bss_2C = evBall[i];
                    if (lbl_6_bss_C != 3 || lbl_6_bss_2B == 1 || fn_6_12C10(evBall[i], lbl_1_bss_176A) != 0)
                    {
                        lbl_6_bss_12++;
                        fn_6_1145C(12, 1);
                        BALL[evBall[i]].pocketed = 1;
                        if (lbl_6_bss_C == 2)
                            lbl_6_bss_38 += evBall[i];
                        if ((lbl_6_bss_C != 0 || BALL[9].flags == 1) && lbl_6_bss_11 == lbl_6_bss_5D
                         && BALL[0].flags == 1 && evBall[i] != 0)
                        {
                            if (lbl_6_bss_26 > 0)
                            {
                                if (evBall[i] != lbl_6_bss_5D && BALL[evBall[i]].lastBallHit == 0)
                                {
                                    g_smth_with_sound = 0;
                                    g_player_id_for_sound = 0;
                                    call_SoundReqID_arg_0(0x176);
                                    fn_6_1145C(10, 1);
                                    lbl_6_bss_19 |= 2;
                                    lbl_6_bss_1A = 0;
                                    goto pocketed;
                                }
                                if (evBall[i] == lbl_6_bss_5D && BALL[evBall[i]].lastBallHit != 0)
                                {
                                    g_smth_with_sound = 0;
                                    g_player_id_for_sound = 0;
                                    call_SoundReqID_arg_0(0x17C);
                                    fn_6_1145C(11, 1);
                                    lbl_6_bss_19 |= 4;
                                    lbl_6_bss_1A = 0;
                                    goto pocketed;
                                }
                                if (evBall[i] != lbl_6_bss_5D && BALL[evBall[i]].lastBallHit != 0)
                                {
                                    g_smth_with_sound = 0;
                                    g_player_id_for_sound = 0;
                                    call_SoundReqID_arg_0(0x177);
                                    fn_6_1145C(9, 1);
                                    lbl_6_bss_19 |= 1;
                                    lbl_6_bss_1A = 0;
                                    goto pocketed;
                                }
                            }
                            g_smth_with_sound = 0;
                            g_player_id_for_sound = 0;
                            if (((lbl_6_bss_C == 0 || lbl_6_bss_C == 1) && evBall[i] == 9)
                             || (lbl_6_bss_C == 3 && evBall[i] == 8)
                             || (lbl_6_bss_C == 2 && lbl_6_bss_38 + lbl_6_bss_A80[lbl_1_bss_176A].unk5 > 60)
                             || (lbl_6_bss_38 + lbl_6_bss_A80[lbl_1_bss_176A].unk5 == 60
                                 && lbl_6_bss_A80[1 - lbl_1_bss_176A].unk5 == 60))
                                call_SoundReqID_arg_0(0x180);
                            else if (evBall[i] != 0)
                            {
                                switch ((rand() & 0x7FFF) % 3)
                                {
                                case 0:
                                    call_SoundReqID_arg_0(0x17D);
                                    break;
                                case 1:
                                    call_SoundReqID_arg_0(0x17E);
                                    break;
                                default:
                                    call_SoundReqID_arg_0(0x17F);
                                    break;
                                }
                            }
                        }
                        else if (evBall[i] == 0 && (lbl_6_bss_11 == lbl_6_bss_5D || lbl_6_bss_11 == 0))
                        {
                            /* the cue ball went in */
                            g_smth_with_sound = 0;
                            g_player_id_for_sound = 0;
                            fn_6_F12C(15, 0x179);
                        }
                    }
                }
            pocketed:
                BALL[evBall[i]].flags = -60;
                break;
            }

            /* remember the cue ball's first contacts */
            if ((lbl_6_bss_D == 20 || lbl_6_bss_D == 18 || lbl_6_bss_D == 15 || lbl_6_bss_D == 16 || lbl_6_bss_D == 17)
             && evBall[i] == 0)
            {
                switch (lbl_6_bss_48)
                {
                case 0:
                    if (evType[i] != BILLIARDS_HIT_CUSHION
                     && (evType[i] != BILLIARDS_HIT_BALL || mathutil_vec_sq_len(&BALL[0].unk38) < FLT_EPSILON
                         || !(lbl_6_bss_F5D4->unk0[0].button & PAD_TRIGGER_R)))
                    {
                        lbl_6_bss_F604.cueTarget.x = BALL[0].unk20.x;
                        lbl_6_bss_F604.cueTarget.y = BALL[0].unk20.y;
                        lbl_6_bss_F604.cueTarget.z = BALL[0].unk20.z;
                        lbl_6_bss_F620[0] = evType[i];
                        lbl_6_bss_F624[0] = evOther[i];
                        lbl_6_bss_F604.ballTarget.x = BALL[0].unk20.x;
                        lbl_6_bss_F604.ballTarget.y = BALL[0].unk20.y;
                        lbl_6_bss_F604.ballTarget.z = BALL[0].unk20.z;
                        lbl_6_bss_F620[1] = evType[i];
                        lbl_6_bss_F624[1] = evOther[i];
                        lbl_6_bss_48 = 2;
                    }
                    else
                    {
                        lbl_6_bss_F604.cueTarget.x = BALL[0].unk20.x;
                        lbl_6_bss_F604.cueTarget.y = BALL[0].unk20.y;
                        lbl_6_bss_F604.cueTarget.z = BALL[0].unk20.z;
                        lbl_6_bss_F620[0] = evType[i];
                        lbl_6_bss_F624[0] = evOther[i];
                        lbl_6_bss_48 = 1;
                    }
                    break;
                case 1:
                    lbl_6_bss_F604.ballTarget.x = BALL[0].unk20.x;
                    lbl_6_bss_F604.ballTarget.y = BALL[0].unk20.y;
                    lbl_6_bss_F604.ballTarget.z = BALL[0].unk20.z;
                    lbl_6_bss_F620[1] = evType[i];
                    lbl_6_bss_F624[1] = evOther[i];
                    lbl_6_bss_48 = 2;
                    break;
                }
            }
        }

        if (n >= 0)
        {
            BALL[evBall[i]].lastHitType = evType[i];
            BALL[evBall[i]].lastHitId = evOther[i];
            if (evType[i] == BILLIARDS_HIT_BALL)
            {
                BALL[evOther[i]].lastHitType = evType[i];
                BALL[evOther[i]].lastHitId = evBall[i];
                BALL[evBall[i]].lastBallHit = evOther[i];
                BALL[evOther[i]].lastBallHit = evBall[i];
            }
            lbl_6_bss_103EC[lbl_6_bss_4].t = best;
            lbl_6_bss_103EC[lbl_6_bss_4].ballId = evBall[i];
            lbl_6_bss_103EC[lbl_6_bss_4].otherId = evOther[i];
            lbl_6_bss_103EC[lbl_6_bss_4].type = evType[i];
            lbl_6_bss_103EC[lbl_6_bss_4].impact = impact;
            lbl_6_bss_103EC[lbl_6_bss_4].pos.x = BALL[evBall[i]].unk20.x;
            lbl_6_bss_103EC[lbl_6_bss_4].pos.y = BALL[evBall[i]].unk20.y;
            lbl_6_bss_103EC[lbl_6_bss_4].pos.z = BALL[evBall[i]].unk20.z;
            lbl_6_bss_4++;
        }
    }
    if ((dip_switches & DIP_DISP) && lbl_6_bss_4 == 48)
    {
        debug_textdraw_set_pos(20, 20);
        debug_textdraw_vsprintf_buf_0("Ball Calc Overflow.\n");
    }
    lbl_6_bss_3C++;
}

/* Start of a frame for every moving ball: rolling (d2 vs. velocity), side d2, rolling
 * friction, the position t0, falling into a pocket and staying inside it. */
void fn_6_18E44(s8 mode)
{
    Vec up = {0.0f, 1.0f, 0.0f};
    Quat qa;
    Quat qb;
    Quat rollRot;
    Quat tmpRot;
    Vec axis;
    Vec dir;
    Vec side;
    float limit;
    float energy;
    double angle2;
    float s;
    float d2;
    float inv;
    float px;
    float dz;
    float s2;
    float speed;
    float dist;
    float dx;
    float pz;
    int i;
    int j;
#ifdef __MWERKS__
    /* this function's view of it: the result is used unrounded */
    extern float quat_to_axis_angle(Quat *q, Vec *axis);
#endif

    for (i = 0; i < lbl_6_bss_20; i++)
    {
        if (BALL_AT_REST(BALL[i]))
            continue;
        /* rolling without slipping: blend the spin towards the spin matching the velocity */
        energy = mathutil_vec_sq_len(&BALL[i].unk38);
        if (energy > FLT_EPSILON)
            g_math_unk8(&rollRot, 0.5f, &BALL[i].unk38, &up);
        else
        {
            rollRot.x = 0.0f;
            rollRot.y = 0.0f;
            rollRot.z = 0.0f;
            rollRot.w = 1.0f;
        }
        tmpRot = rollRot;
        g_math_unk6(&tmpRot);
        quat_mult(&tmpRot, &tmpRot, &BALL[i].rot);
        if (BALL[i].unk2 == 0)
        {
            energy = quat_to_axis_angle(&BALL[i].rot, &axis);
            quat_slerp(&qa, &BALL[i].rot, &rollRot, 0.125f);
            quat_slerp(&qb, &BALL[i].rot, &rollRot, 0.875f);
            quat_normalize(&qa);
            quat_normalize(&qb);
            angle2 = quat_to_axis_angle(&qa, &axis);
            /* keep the kinetic energy (translation + rotation) */
            energy = (0.5f * (0.5f * (float)((double)energy * energy)) + mathutil_vec_sq_len(&BALL[i].unk38))
                   - 0.5f * (0.5f * (float)(angle2 * angle2));
            if (energy < FLT_EPSILON)
                energy = 0.0f;
            else
                energy = math_sqrt(energy);
            g_math_unk7(&qb, 0.5f, &dir, &up);
            dir.x += BALL[i].unk38.x;
            dir.y += BALL[i].unk38.y;
            dir.z += BALL[i].unk38.z;
            vec_normalize_len(&dir);
            BALL[i].unk38.x = dir.x * energy;
            BALL[i].unk38.z = dir.z * energy;
            BALL[i].rot = qa;
        }
        quat_mult(&qa, &BALL[i].rot, &BALL[i].orient);
        BALL[i].orient = qa;

        energy = BALL[i].unk38.x * BALL[i].unk38.x + BALL[i].unk38.z * BALL[i].unk38.z;
        if (energy >= FLT_EPSILON)
        {
            speed = math_sqrt(energy);
            inv = 1.0 / speed;
            /* side spin curves the path */
            mtxa_from_identity();
            mtxa_rotate_y_sin_cos(inv * BALL[i].unk38.x, inv * BALL[i].unk38.z);
            mtxa_rotate_z_sin_cos(0.0f, 1.0f);
            g_math_unk11(&BALL[i].rot, &qa);
            g_math_unk7(&qa, 0.5f, &side, &up);
            side.y = 0.0f;
            side.z = 0.0f;
            if (fabs(side.x) > FLT_EPSILON)
            {
                mtxa_tf_vec(&side, &side);
                side.x *= 0.01f;
                side.z *= 0.01f;
                BALL[i].unk38.x += side.x;
                BALL[i].unk38.z += side.z;
            }
            vec_normalize_len(&BALL[i].unk38);
            if (speed < 0.0039999997f && fabs(BALL[i].rot.w) > 0.99f)
            {
                /* stop */
                BALL[i].unk38.x = 0.0f;
                BALL[i].unk38.y = 0.0f;
                BALL[i].unk38.z = 0.0f;
                BALL[i].rot.x = 0.0f;
                BALL[i].rot.y = 0.0f;
                BALL[i].rot.z = 0.0f;
                BALL[i].rot.w = 1.0f;
                if (mode == 1 && i != 0 && BALL[i].flags == 1 && BALL[0].flags == 1 && BALL[9].flags == 1
                 && lbl_6_bss_11 == lbl_6_bss_5D
                 && (fabs(BALL[i].pos.x) > 21.181581f || fabs(BALL[i].pos.z) > 10.05942f))
                    call_SoundReqID_arg_0(0x8A);
            }
            else
            {
                /* rolling friction */
                inv = 0.000711f * inv;
                if (inv > 0.0019f)
                    inv = 0.0019f;
                energy = speed * inv;
                speed = speed * (1.0f - inv);
                BALL[i].unk38.x *= speed;
                BALL[i].unk38.y *= speed;
                BALL[i].unk38.z *= speed;
                if (fabs(BALL[i].rot.w) < 0.99999988f)
                {
                    angle2 = (double)quat_to_axis_angle(&BALL[i].rot, &side) - (energy = 3.1415927f * energy);
                    if (angle2 < 0.0)
                        angle2 = 0.0;
#ifdef __MWERKS__
                    {
                        /* the original passes the double unrounded (its prototype takes a double) */
                        extern void g_math_unk9_smth_w_quats(Quat *, Vec *, double);

                        g_math_unk9_smth_w_quats(&BALL[i].rot, &side, angle2);
                    }
#else
                    g_math_unk9_smth_w_quats(&BALL[i].rot, &side, angle2);
#endif
                }
            }
        }

        BALL[i].stepT = 0.0f;
        BALL[i].unk20.x = BALL[i].pos.x;
        BALL[i].unk20.y = BALL[i].pos.y;
        BALL[i].unk20.z = BALL[i].pos.z;
        BALL[i].pos.x = BALL[i].pos.x + BALL[i].unk38.x;
        BALL[i].pos.z = BALL[i].pos.z + BALL[i].unk38.z;
        if (BALL[i].flags != 1)
        {
            /* dropping into a pocket */
            BALL[i].unk38.y -= 0.015891548f;
            BALL[i].pos.y += BALL[i].unk38.y;
            if (BALL[i].pos.y < -1.5f)
            {
                BALL[i].pos.y = -1.5f;
                BALL[i].unk38.y = 0.0f;
            }
            if (BALL[i].pos.y < 0.0f)
                speed = 0.5f;
            else
                speed = math_sqrt(0.25f + BALL[i].pos.y * BALL[i].pos.y);
            for (j = 0; j < 6; j++)
            {
                px = POCKET[j].pos.x;
                pz = POCKET[j].pos.z;
                dx = BALL[i].pos.x - px;
                dz = BALL[i].pos.z - pz;
                d2 = dx * dx + dz * dz;
                limit = POCKET[j].radius;
                if (d2 < (3.0f + limit) * (3.0f + limit))
                    break;
            }
            if (j < 6)
            {
                dist = math_sqrt(d2);
                s = 1.0 / dist;
                s2 = limit - speed;
                if (dist > s2)
                {
                    s2 *= s;
                    BALL[i].pos.x = px + dx * s2;
                    BALL[i].pos.z = pz + dz * s2;
                }
            }
        }
        else
            BALL[i].pos.y = 0.5f;
    }
}
