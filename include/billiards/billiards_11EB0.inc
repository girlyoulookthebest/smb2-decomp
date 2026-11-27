/* fragment of billiards.c, see the TU */
/* Ball placement fix-up, module teardown, lights, pause menu flags, the rules helpers (legal
 * ball, called pocket) and the per-shot outcome bookkeeping (.text 0x11EB0-0x1508C). */

/* ---- main_loop / DOL ---- */
void free_minigame_gma_tpl(void);
void g_something_calls_sndPopGroup(void);
extern s8 g_active_players[4];
/* ---- other billiards TUs ---- */
void fn_6_2D264(struct Ape *ape, int mode);  /* billiards_5.c: the monkey inside a ball */

/* fn_1_10E394 (squared distance of a point from a segment) is declared in billiards_8554.inc */

/* Moves balls that ended up inside a cushion or outside the table back onto the cloth: for
 * every ball on the table, a ball overlapping a cushion is pushed out of it; otherwise a ball is
 * outside when fewer than 4 of the 7 rays to far-away points cross the cushions an odd number of
 * times, and it is moved towards the centre. A moved ball is then pushed on until it touches no
 * ball and no pocket. Repeats until nothing moves. */
void fn_6_11EB0(void)
{
    int i;
    int k;
    int j;
    s8 fix;
    s8 odd;
    s8 moved;
    int n;
    float lenSq;
    float t;
    float s;
    float r;

    do
    {
        Vec farPts[7] = {
            { 37.30043f, 0.5f, 37.30043f },
            { 37.30043f, 0.5f, -37.30043f },
            { -37.30043f, 0.5f, 37.30043f },
            { -37.30043f, 0.5f, -37.30043f },
            { 24.866955f, 0.5f, 0.0f },
            { -24.866955f, 0.5f, 0.0f },
            { 0.0f, 0.5f, 24.866955f },
        };
        Vec dir;
        Vec ballLocal;
        Vec farLocal;
        Vec v;
        s8 crossings[7];

        fix = 0;
        for (i = 0; i < lbl_6_bss_20; i++)
        {
            if (lbl_6_bss_EF10[i].flags != 1)
                continue;
            for (j = 0; j < 7; j++)
            {
                crossings[j] = 0;
                for (k = 0; k < 52; k++)
                {
                    mtxa_from_mtx((float (*)[4])lbl_6_bss_C0[k].planes);
                    mtxa_rigid_inv_tf_point(&lbl_6_bss_EF10[i].pos, &ballLocal);
                    mtxa_rigid_inv_tf_point(&farPts[j], &farLocal);
                    if (ballLocal.z < 0.5f && ballLocal.z > -0.5f && ballLocal.x < lbl_6_rodata_0[k].halfLen
                     && ballLocal.x > -lbl_6_rodata_0[k].halfLen)
                    {
                        /* inside the cushion: put it in front of the face, velocity away from it */
                        fix = 1;
                        if (dip_switches & DIP_DISP)
                            printf("Wall In:%d %d %d\n", i, k, frame_counter);
                        ballLocal.z = 0.5001f;
                        mtxa_tf_point(&ballLocal, &lbl_6_bss_EF10[i].pos);
                        mtxa_rigid_inv_tf_vec(&lbl_6_bss_EF10[i].unk38, &v);
                        if (v.z < 0.0)
                        {
                            v.z = -v.z;
                            mtxa_tf_vec(&v, &lbl_6_bss_EF10[i].unk38);
                        }
                        goto found;
                    }
                    if ((ballLocal.z <= 0.0 && farLocal.z >= 0.0) || (ballLocal.z >= 0.0 && farLocal.z <= 0.0))
                    {
                        /* the ray crosses the cushion's plane: count it if it hits the segment */
                        t = ballLocal.z / (ballLocal.z - farLocal.z);
                        s = 1.0 - t;
                        v.x = farLocal.x * t + ballLocal.x * s;
                        v.y = farLocal.y * t + ballLocal.y * s;
                        v.z = farLocal.z * t + ballLocal.z * s;
                        if (v.x < lbl_6_rodata_0[k].halfLen && v.x > -lbl_6_rodata_0[k].halfLen)
                            crossings[j]++;
                    }
                }
            }
            odd = 0;
            for (j = 0; j < 7; j++)
            {
                if ((crossings[j] & 1) == 1)
                    odd++;
            }
            if (odd != 0 && odd != 7 && (dip_switches & DIP_DISP) && lbl_6_bss_10870[0] != frame_counter)
            {
                printf("In Out Over:%d %d %d %f %f\n", i, odd, frame_counter, lbl_6_bss_EF10[i].pos.x,
                       lbl_6_bss_EF10[i].pos.z);
                lbl_6_bss_10870[0] = frame_counter;
            }
            if (odd < 4)
            {
                /* outside the table */
                fix = 2;
                if ((dip_switches & DIP_DISP) && lbl_6_bss_10870[0] != frame_counter)
                {
                    struct BilliardsBall *ball = &lbl_6_bss_EF10[i];

                    printf("Out:%d %d %f %f\n", i, frame_counter, ball->pos.x, ball->pos.z);
                    lbl_6_bss_10870[0] = frame_counter;
                }
                goto found;
            }
        }
    found:
        if (fix != 0)
        {
            /* step of at most 0.5 towards the centre of the table */
            dir.x = -lbl_6_bss_EF10[i].pos.x;
            dir.y = 0.0f;
            dir.z = -lbl_6_bss_EF10[i].pos.z;
            lenSq = mathutil_vec_sq_len(&dir);
            if (fn_80006E00(lenSq) != 0)
            {
                dir.x = 1.0f;
                dir.z = 0.0f;
                lbl_6_bss_EF10[i].pos.x = 0.0f;
                lbl_6_bss_EF10[i].pos.z = 0.0f;
            }
            else
            {
                lenSq = (lenSq > 248.66956f) ? 0.5f : (float)(double)math_rsqrt(lenSq);
                dir.x *= lenSq;
                dir.z *= lenSq;
            }
            if (fix == 2)
            {
                lbl_6_bss_EF10[i].pos.x += dir.x;
                lbl_6_bss_EF10[i].pos.z += dir.z;
            }
            do
            {
                moved = 0;
                for (n = 0; n < lbl_6_bss_20; n++)
                {
                    if (lbl_6_bss_EF10[n].flags == 1 && n != i
                     && mathutil_sum_of_sq_2(lbl_6_bss_EF10[n].pos.x - lbl_6_bss_EF10[i].pos.x,
                                             lbl_6_bss_EF10[n].pos.z - lbl_6_bss_EF10[i].pos.z) < 1.010025f)
                    {
                        moved = 1;
                        lbl_6_bss_EF10[i].pos.x += dir.x;
                        lbl_6_bss_EF10[i].pos.z += dir.z;
                    }
                }
                for (n = 0; n < 6; n++)
                {
                    r = 0.000003f + (0.5f + lbl_6_rodata_820[n].radius);
                    if (mathutil_sum_of_sq_2(lbl_6_bss_EF10[i].pos.x - lbl_6_rodata_820[n].pos.x,
                                             lbl_6_bss_EF10[i].pos.z - lbl_6_rodata_820[n].pos.z) < r * r)
                    {
                        moved = 1;
                        lbl_6_bss_EF10[i].pos.x += dir.x;
                        lbl_6_bss_EF10[i].pos.z += dir.z;
                    }
                }
            } while (moved == 1);
            if (fix == 2)
            {
                lbl_6_bss_EF10[i].unk38.x = 0.0f;
                lbl_6_bss_EF10[i].unk38.y = 0.0f;
                lbl_6_bss_EF10[i].unk38.z = 0.0f;
                lbl_6_bss_EF10[i].rot.x = 0.0f;
                lbl_6_bss_EF10[i].rot.y = 0.0f;
                lbl_6_bss_EF10[i].rot.z = 0.0f;
                lbl_6_bss_EF10[i].rot.w = 1.0f;
            }
        }
    } while (fix != 0);
}

/* Module teardown (_epilog): frees the debug text buffer, the minigame models, the sound group,
 * the monkeys' heaps and the monkeys inside the balls. */
void fn_6_12854(void)
{
    int i;

    g_set_up_debugtext_buffer();
    free_minigame_gma_tpl();
    g_something_calls_sndPopGroup();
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
    g_something_freeing_chara_heap_4(0, 2, 1);
    g_something_freeing_chara_heap_4(1, 2, 1);
    g_something_freeing_chara_heap_4(2, 2, 1);
    g_something_freeing_chara_heap_4(3, 2, 1);
}

/* the spot light over the table */
struct Light lbl_6_data_3E4 = {
    1, 0, 0x11, LIGHT_TYPE_SPOT, 1, 180, 1.0f, 1.0f, 1.0f, { 0.6f, 3.999999f, -2.8f }, -26368, -2560, 0,
    { -0.109539f, -0.724247f, 0.680784f }, 11.500008f, 0.2f, 0.0f, 0.0f, 22.0f
};

/* Lights of the table scene. */
void fn_6_12968(void)
{
    add_light_to_pool(&lbl_6_data_3E4);
    set_bg_ambient(0.6f, 0.6f, 0.65f);
}

/* Pause menu "retry" (flag 0x20): consumed, requests state 3 (lbl_6_bss_F). */
void fn_6_129B8(void)
{
    if (g_related_to_pause_menu_input.flags & 0x20)
    {
        g_related_to_pause_menu_input.flags &= ~0x20;
        lbl_6_bss_F = 3;
    }
}

/* Pause menu setup for this frame: who may pause (everyone when a CPU plays or between shots,
 * else only the current player) and the aiming guide toggle (flag 0x10 toggles, flag 0x08 shows
 * the current state). */
void fn_6_129F8(void)
{
    if (lbl_6_bss_A80[lbl_1_bss_176A].unk3 != 0 || lbl_6_bss_D == 9 || (u8)(lbl_6_bss_D - 11) <= 1
     || lbl_6_bss_D == 8)
    {
        g_related_to_pause_menu_input.unk16 = -1;
        g_active_players[0] = 1;
        g_active_players[1] = 1;
        g_active_players[2] = 1;
        g_active_players[3] = 1;
    }
    else
    {
        g_related_to_pause_menu_input.unk16 = player_pad_map[lbl_1_bss_176A];
        g_active_players[0] = g_active_players[1] = g_active_players[2] = g_active_players[3] = 0;
        g_active_players[lbl_1_bss_176A] = 1;
    }
    if (g_related_to_pause_menu_input.flags & 0x10)
    {
        g_related_to_pause_menu_input.flags &= ~0x10;
        lbl_6_bss_A80[lbl_1_bss_176A].unk4 ^= 1;
    }
    if (lbl_6_bss_A80[lbl_1_bss_176A].unk4 != 0)
        g_related_to_pause_menu_input.flags |= 8;
    else
        g_related_to_pause_menu_input.flags &= ~8;
}

/* Nonzero when `ball` is a legal object ball for `player` (8-ball rules: own group, then the
 * 8; lbl_6_bss_2B == 1: open table, anything but the 8; lbl_6_bss_F5D0: group cleared, the 8). */
s8 fn_6_12C10(s8 ball, s8 player)
{
    s8 r;

    if (lbl_6_bss_2B == 1)
    {
        if (ball != 8)
            return 1;
        return 0;
    }
    if (lbl_6_bss_F5D0[player] == 1)
    {
        if (ball == 8)
            return 1;
        return 0;
    }
    if (ball == 8)
        return 0;
    if (ball < 8)
        r = 1;
    else
        r = 0;
    if (player != (s8)lbl_6_bss_2A)
        r = 1 - r;
    return r;
}

/* Nonzero when `ball` is not the game ball (the 8 in 8-ball, else the highest ball). */
BOOL fn_6_12CE0(s8 ball)
{
    if (lbl_6_bss_C == 3)
        return ball != 8;
    return ball != lbl_6_bss_20 - 1;
}

#define BALL lbl_6_bss_EF10
#define POCKET lbl_6_rodata_820

/* Object ball the CPU `player` aims at. In order of preference: the only legal ball; a legal
 * ball that blocks the cue ball's straight line into a pocket alone (sunk by a straight shot;
 * nearest pocket wins); a legal ball with a clear path to its nearest pocket and a clear cut
 * angle (biggest cos, or nearest to the pocket when the cue ball is off the table); a legal ball
 * with a clear path to any pocket; else the first legal ball. 8 when none is legal. */
s8 fn_6_12D40(s8 player)
{
    float pocketDist[16];
    float cutCos[16];
    u8 shot[16];  /* 0 = not legal, 1 = legal, 2 = good cut into its nearest pocket, 3 = clear path */
    Vec toCue;
    Vec aim;
    Vec fromPocket;
    Vec toCue2;
    Vec dir;
    Vec toCue3;
    s8 i;     /* ball */
    s8 j;     /* ball count / pocket / other ball / best ball */
    s8 k;     /* the ball found / flag */
    s8 flag;  /* pass of the straight-shot search / flag */
    s8 best;
    s8 nLegal;
    s8 n;     /* balls near the line / nearest pocket */
    float minDist;
    float lenToPocket;
    float d;
    float distSq;
    float distSq2;
    float bestDist;
    float bestCos;

    if (lbl_6_bss_2B == 0 && lbl_6_bss_F5D0[player] != 0)
        return 8;
    j = 0;
    for (i = 1; i < lbl_6_bss_20; i++)
    {
        if (BALL[i].flags == 1 && i != 8 && (lbl_6_bss_2B == 1 || fn_6_12C10(i, player))
         && (lbl_6_bss_26 > 1 || BALL[i].pos.x > -11.120899981689455))
        {
            j++;
            k = i;
            shot[i] = 1;
        }
        else
        {
            shot[i] = 0;
        }
        pocketDist[i] = 0.0f;
        cutCos[i] = 1.0f;
    }
#ifndef __MWERKS__
    shot[0] = 0;  /* read below but never set in the original */
    pocketDist[0] = 0.0f;
    cutCos[0] = 1.0f;
#endif
    if (j == 0)
        return 8;
    if (j == 1)
        return k;

    /* a legal ball alone on the cue ball's line into a pocket */
    if (BALL[0].flags == 1)
    {
        for (flag = 0; flag < 2; flag++)
        {
            best = -1;
            minDist = 1e11f;
            for (i = 0; i < 6; i++)
            {
                toCue.x = BALL[0].pos.x - POCKET[i].pos.x;
                toCue.z = BALL[0].pos.z - POCKET[i].pos.z;
                toCue.y = 0.0f;
                lenToPocket = vec_normalize_len(&toCue);
                if (toCue.x * POCKET[i].dirX + toCue.z * POCKET[i].dirZ < 0.70710677f)
                    continue;
                nLegal = 0;
                n = 0;
                k = 0;
                for (j = 1; j < lbl_6_bss_20; j++)
                {
                    if (BALL[j].flags != 1)
                        continue;
                    d = fn_1_10E394(BALL[0].pos.x, BALL[0].pos.z,
                                    POCKET[i].pos.x + POCKET[i].dirX * POCKET[i].radius,
                                    POCKET[i].pos.z + POCKET[i].dirZ * POCKET[i].radius,
                                    BALL[j].pos.x, BALL[j].pos.z);
                    if (d < 1.0f)
                    {
                        if (shot[j] == 1 && (flag == 1 || d < 0.125f))
                            nLegal++;
                        n++;
                        k = j;
                    }
                }
                if (nLegal != 1 || n != 1)
                    continue;
                /* nothing between that ball and the pocket */
                for (j = 0; j < lbl_6_bss_20; j++)
                {
                    if (BALL[j].flags == 1 && j != k
                     && fn_1_10E394(BALL[k].pos.x, BALL[k].pos.z,
                                    POCKET[i].pos.x + POCKET[i].dirX * POCKET[i].radius,
                                    POCKET[i].pos.z + POCKET[i].dirZ * POCKET[i].radius,
                                    BALL[j].pos.x, BALL[j].pos.z) < 1.005f)
                        break;
                }
                if (j != lbl_6_bss_20)
                    continue;
                /* nothing between the cue ball and the contact point */
                for (j = 1; j < lbl_6_bss_20; j++)
                {
                    if (BALL[j].flags == 1 && j != k
                     && fn_1_10E394(BALL[0].pos.x, BALL[0].pos.z,
                                    BALL[k].pos.x + 2.0f * (0.5f * POCKET[i].dirX),
                                    BALL[k].pos.z + 2.0f * (0.5f * POCKET[i].dirZ),
                                    BALL[j].pos.x, BALL[j].pos.z) < 1.005f)
                        break;
                }
                if (j == lbl_6_bss_20 && minDist > lenToPocket)
                {
                    minDist = lenToPocket;
                    best = k;
                }
            }
            if (best != -1)
                return best;
        }
    }

    /* legal balls with a clear path to their nearest pocket and a cut angle below ~85 degrees */
    k = 0;
    for (i = 1; i < lbl_6_bss_20; i++)
    {
        if (shot[i] == 0)
            continue;
        minDist = 1e8f;
        n = 0;
        for (j = 0; j < 6; j++)
        {
            fromPocket.x = BALL[i].pos.x - POCKET[j].pos.x;
            fromPocket.z = BALL[i].pos.z - POCKET[j].pos.z;
            fromPocket.y = 0.0f;
            vec_normalize_len(&fromPocket);
            if (fromPocket.x * POCKET[j].dirX + fromPocket.z * POCKET[j].dirZ < 0.70710677f)
                continue;
            distSq = mathutil_sum_of_sq_2(POCKET[j].pos.x - BALL[i].pos.x, POCKET[j].pos.z - BALL[i].pos.z);
            if (distSq < minDist)
            {
                n = j;
                minDist = distSq;
            }
        }
        aim.x = BALL[i].pos.x - POCKET[n].pos.x;
        aim.y = 0.0f;
        aim.z = BALL[i].pos.z - POCKET[n].pos.z;
        vec_normalize_len(&aim);
        for (j = 0; j < lbl_6_bss_20; j++)
        {
            if (BALL[j].flags == 1 && j != i
             && fn_1_10E394(2.5f * (0.5f * aim.x) + BALL[i].pos.x, 2.5f * (0.5f * aim.z) + BALL[i].pos.z,
                            POCKET[n].pos.x + POCKET[n].dirX * POCKET[n].radius,
                            POCKET[n].pos.z + POCKET[n].dirZ * POCKET[n].radius,
                            BALL[j].pos.x, BALL[j].pos.z) < 1.25f)
                break;
        }
        if (j != lbl_6_bss_20)
            continue;
        if (BALL[0].flags == 1)
        {
            for (j = 1; j < lbl_6_bss_20; j++)
            {
                if (BALL[j].flags == 1
                 && fn_1_10E394(BALL[0].pos.x, BALL[0].pos.z, 2.01f * (0.5f * aim.x) + BALL[i].pos.x,
                                2.01f * (0.5f * aim.z) + BALL[i].pos.z, BALL[j].pos.x, BALL[j].pos.z) < 1.0005f)
                    break;
            }
        }
        if (j != lbl_6_bss_20)
            continue;
        toCue2.x = BALL[0].pos.x - BALL[i].pos.x;
        toCue2.y = 0.0f;
        toCue2.z = BALL[0].pos.z - BALL[i].pos.z;
        vec_normalize_len(&toCue2);
        if (toCue2.x * aim.x + toCue2.z * aim.z > 0.087155744f)
        {
            k = 1;
            shot[i] = 2;
            pocketDist[i] = minDist;
            cutCos[i] = toCue2.x * aim.x + toCue2.z * aim.z;
        }
    }
    if (k == 1)
    {
        bestDist = 1e8f;
        bestCos = -1.0f;
        j = 0;
        for (i = 0; i < lbl_6_bss_20; i++)
        {
            if (shot[i] != 2)
                continue;
            if (BALL[0].flags != 1)
            {
                if (bestDist > pocketDist[i])
                {
                    bestDist = pocketDist[i];
                    j = i;
                }
            }
            else
            {
                if (bestCos < cutCos[i])
                {
                    bestCos = cutCos[i];
                    j = i;
                }
            }
        }
        return j;
    }

    /* legal balls with a clear path to any pocket */
    flag = 0;
    for (i = 1; i < lbl_6_bss_20; i++)
    {
        if (shot[i] == 0)
            continue;
        for (j = 0; j < 6; j++)
        {
            dir.x = BALL[i].pos.x - POCKET[j].pos.x;
            dir.y = 0.0f;
            dir.z = BALL[i].pos.z - POCKET[j].pos.z;
            vec_normalize_len(&dir);
            if (dir.x * POCKET[j].dirX + dir.z * POCKET[j].dirZ < 0.70710677f)
                continue;
            for (k = 0; k < lbl_6_bss_20; k++)
            {
                if (k != i && BALL[k].flags == 1
                 && fn_1_10E394(2.5f * (0.5f * dir.x) + BALL[i].pos.x, 2.5f * (0.5f * dir.z) + BALL[i].pos.z,
                                POCKET[j].pos.x + POCKET[j].dirX * POCKET[j].radius,
                                POCKET[j].pos.z + POCKET[j].dirZ * POCKET[j].radius,
                                BALL[k].pos.x, BALL[k].pos.z) < 1.25f)
                    break;
            }
            if (k == lbl_6_bss_20 && BALL[0].flags == 1)
            {
                for (k = 1; k < lbl_6_bss_20; k++)
                {
                    if (BALL[k].flags == 1
                     && fn_1_10E394(BALL[0].pos.x, BALL[0].pos.z, 2.01f * (0.5f * dir.x) + BALL[i].pos.x,
                                    2.01f * (0.5f * dir.z) + BALL[i].pos.z, BALL[k].pos.x, BALL[k].pos.z) < 1.0005f)
                        break;
                }
            }
            if (k != lbl_6_bss_20)
                continue;
            flag = 1;
            if (BALL[0].flags == 1)
            {
                toCue3.x = BALL[0].pos.x - BALL[i].pos.x;
                toCue3.y = 0.0f;
                toCue3.z = BALL[0].pos.z - BALL[i].pos.z;
                vec_normalize_len(&toCue3);
                d = dir.x * toCue3.x + dir.z * toCue3.z;
                if (shot[i] == 3)
                {
                    if (cutCos[i] < d)
                        cutCos[i] = d;
                }
                else
                {
                    shot[i] = 3;
                    cutCos[i] = d;
                }
            }
            else
            {
                distSq2 = mathutil_sum_of_sq_2(BALL[i].pos.x - POCKET[j].pos.x, BALL[i].pos.z - POCKET[j].pos.z);
                if (shot[i] == 3)
                {
                    if (pocketDist[i] > distSq2)
                        pocketDist[i] = distSq2;
                }
                else
                {
                    shot[i] = 3;
                    pocketDist[i] = distSq2;
                }
            }
        }
    }
    if (flag != 0)
    {
        bestDist = 1e8f;
        bestCos = -1.0f;
        j = 0;
        for (i = 1; i < lbl_6_bss_20; i++)
        {
            if (shot[i] != 3)
                continue;
            if (BALL[0].flags != 1)
            {
                if (pocketDist[i] < bestDist)
                {
                    bestDist = pocketDist[i];
                    j = i;
                }
            }
            else
            {
                if (cutCos[i] > bestCos)
                {
                    bestCos = cutCos[i];
                    j = i;
                }
            }
        }
        return j;
    }

    /* the first legal ball */
    for (i = 1; i < lbl_6_bss_20; i++)
    {
        if (BALL[i].flags == 1
         && (lbl_6_bss_2B == 1 || (i != 8 && fn_6_12C10(i, player)) || (lbl_6_bss_F5D0[player] != 0 && i == 8)))
            break;
    }
    return i;
}

/* Pushes apart overlapping balls on the table (both to 0.505 from their midpoint, kept on the
 * cloth), until none overlap (at most 1000 rounds); then the balls' sub-step start positions
 * (unk20) are reset to their positions. */
void fn_6_1435C(void)
{
    int iter;
    int j;
    int i;
    s8 moved;
    float dx;
    float dz;
    float s;
    float midX;
    float midZ;

    iter = 0;
    do
    {
        moved = 0;
        for (i = 0; i < lbl_6_bss_20 - 1; i++)
        {
            if (BALL[i].flags != 1)
                continue;
            for (j = i + 1; j < lbl_6_bss_20; j++)
            {
                if (BALL[j].flags != 1)
                    continue;
                dx = BALL[i].pos.x - BALL[j].pos.x;
                dz = BALL[i].pos.z - BALL[j].pos.z;
                s = dx * dx + dz * dz;
                if (s < 1.0201f)
                {
                    s = 0.505f * math_rsqrt(dx * dx + dz * dz);
                    midX = 0.5f * (BALL[j].pos.x + BALL[i].pos.x);
                    midZ = 0.5f * (BALL[j].pos.z + BALL[i].pos.z);
                    BALL[i].pos.x = midX + dx * s;
                    BALL[i].pos.z = midZ + dz * s;
                    BALL[j].pos.x = midX - dx * s;
                    BALL[j].pos.z = midZ - dz * s;
                    moved |= 1;
                    if (BALL[i].pos.z > 10.05942f)
                    {
                        moved |= 2;
                        BALL[i].pos.z = 10.05942f;
                    }
                    else if (BALL[i].pos.z < -10.05942f)
                    {
                        moved |= 2;
                        BALL[i].pos.z = -10.05942f;
                    }
                    if (BALL[i].pos.x > 21.181581f)
                    {
                        moved |= 2;
                        BALL[i].pos.x = 21.181581f;
                    }
                    else if (BALL[i].pos.x < -21.181581f)
                    {
                        moved |= 2;
                        BALL[i].pos.x = -21.181581f;
                    }
                    if (BALL[j].pos.z > 10.05942f)
                    {
                        moved |= 2;
                        BALL[j].pos.z = 10.05942f;
                    }
                    else if (BALL[j].pos.z < -10.05942f)
                    {
                        moved |= 2;
                        BALL[j].pos.z = -10.05942f;
                    }
                    if (BALL[j].pos.x > 21.181581f)
                    {
                        moved |= 2;
                        BALL[j].pos.x = 21.181581f;
                    }
                    else if (BALL[j].pos.x < -21.181581f)
                    {
                        moved |= 2;
                        BALL[j].pos.x = -21.181581f;
                    }
                    BALL[j].unk20.x = BALL[j].pos.x;
                    BALL[j].unk20.z = BALL[j].pos.z;
                    BALL[i].unk20.x = BALL[i].pos.x;
                    BALL[i].unk20.z = BALL[i].pos.z;
                }
            }
        }
        iter++;
    } while (moved >= 1 && iter <= 1000);
    for (j = 0; j < lbl_6_bss_20; j++)
    {
        BALL[j].unk20.x = BALL[j].pos.x;
        BALL[j].unk20.y = BALL[j].pos.y;
        BALL[j].unk20.z = BALL[j].pos.z;
    }
}

/* Per frame: lbl_6_bss_62 = 1 when the shot just pocketed a ball that keeps the turn (state 21:
 * in rotation-style games the called ball (lbl_6_bss_11 == lbl_6_bss_5D) and any pocketed ball;
 * in 8-ball a ball of the player's own group, groups decided); then updates the monkeys inside
 * the balls. */
void fn_6_149AC(void)
{
    int i;

    lbl_6_bss_62 = 0;
    if (lbl_6_bss_D == 21)
    {
        switch (lbl_6_bss_C)
        {
        case 0:
        case 1:
        case 2:
            if (lbl_6_bss_11 == lbl_6_bss_5D)
            {
                for (i = 1; i < lbl_6_bss_20; i++)
                {
                    if (BALL[i].pocketed != 0)
                    {
                        lbl_6_bss_62 = 1;
                        break;
                    }
                }
            }
            break;
        case 3:
            if (BALL[8].flags == 1 && lbl_6_bss_11 > 0 && lbl_6_bss_2B == 0)
            {
                for (i = 1; i < lbl_6_bss_20; i++)
                {
                    if (BALL[i].pocketed != 0 && fn_6_12C10(i, lbl_1_bss_176A))
                    {
                        lbl_6_bss_62 = 1;
                        break;
                    }
                }
            }
            break;
        }
    }
    for (i = 0; i < 16; i++)
    {
        if (BALL[i].unk68 != NULL)
            fn_6_2D264(BALL[i].unk68, 0);
    }
}

/* every object ball but the 8 is off the table */
#define ONLY_8_LEFT()                                                                            \
    (BALL[1].flags == 0 && BALL[2].flags == 0 && BALL[3].flags == 0 && BALL[4].flags == 0         \
     && BALL[5].flags == 0 && BALL[6].flags == 0 && BALL[7].flags == 0 && BALL[9].flags == 0      \
     && BALL[10].flags == 0 && BALL[11].flags == 0 && BALL[12].flags == 0 && BALL[13].flags == 0  \
     && BALL[14].flags == 0 && BALL[15].flags == 0)

/* Shows the rules hint banner (lbl_6_bss_F5E4.unk2, for 30 frames) to a human player:
 * 1 = break, 2 = after a shot (who's on: group / called ball / 8), 3 = ball in hand, else `msg`. */
void fn_6_14C00(s16 msg)
{
    struct BilliardsF5E4 *hint;

    if (lbl_6_bss_A80[lbl_1_bss_176A].unk3 != 0)
        return;
    hint = &lbl_6_bss_F5E4;
    hint->unk1 = 1;
    hint->unk4 = 30;
    switch (msg)
    {
    default:
        hint->unk2 = msg;
        break;
    case 1:
        if (lbl_6_bss_C == 3)
            hint->unk2 = 4;
        else
            hint->unk2 = 1;
        break;
    case 2:
        if (lbl_6_bss_C == 0)
            hint->unk2 = 2;
        else if (lbl_6_bss_C == 1)
        {
            if (lbl_6_bss_5D == 9 && (s8)lbl_6_bss_15 + 1 != lbl_6_bss_14)
                hint->unk2 = 14;
            else
                hint->unk2 = 13;
        }
        else if (lbl_6_bss_C == 2)
            hint->unk2 = 15;
        else if (ONLY_8_LEFT())
            hint->unk2 = 12;
        else if (lbl_6_bss_2B != 0)
            hint->unk2 = 5;
        else if (lbl_6_bss_F5D0[lbl_1_bss_176A] != 0)
            hint->unk2 = 12;
        else if (lbl_1_bss_176A == (s8)lbl_6_bss_2A)
            hint->unk2 = 6;
        else
            hint->unk2 = 7;
        break;
    case 3:
        if (lbl_6_bss_C != 3)
            hint->unk2 = 3;
        else if (lbl_6_bss_26 == 1)
            hint->unk2 = 8;
        else if (ONLY_8_LEFT())
            hint->unk2 = 11;
        else if (lbl_6_bss_2B != 0)
            hint->unk2 = 9;
        else if (lbl_6_bss_F5D0[lbl_1_bss_176A] != 0)
            hint->unk2 = 11;
        else
            hint->unk2 = 10;
        break;
    }
}

#undef ONLY_8_LEFT
#undef BALL
#undef POCKET
