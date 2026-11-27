/* fragment of billiards.c, see the TU */
/* Game setup and the states before a shot (.text 0x4578-0x8554): menu selections, the lag for
 * the break, ball in hand, the pocket call, the monkeys in the balls, re-spotting the cue ball. */

/* ---- main_loop / DOL ---- */
/* = sel.c struct SelSettingsB (menu selections of the minigame) */
struct BilliardsSelSettings
{
    /*0x00*/ s8 unk0;
    /*0x01*/ s8 unk1[5];
    /*0x06*/ s8 unk6;
    /*0x07*/ s8 unk7;
    /*0x08*/ s8 unk8;
    /*0x09*/ u8 unk9[4];
    /*0x0D*/ u8 fillerD[3];
}; /* size = 0x10 */
extern struct BilliardsSelSettings lbl_1_bss_16F0;
extern s32 active_monkey_id[];
struct Ape *load_ape(int chara, int lod, int scene, int mesh);
void fn_1_D1F80(struct Ape *ape, int a, int b);
void set_global_LOD(int lod);
void g_set_up_debugtext_buffer(void);
/* projects a point through mtxa to screen coordinates (out[0], out[1]; out[2] = view depth) */
void g_math_unk18(Vec *pos, float *out, float tanHalfFov, float aspect);

/* ---- other billiards TUs ---- */
BOOL fn_6_12CE0(s8 ball);

void fn_6_7300(s8 dir);
void fn_6_8060(void);

/* State 0: takes over the menu selections (rules, players, characters), then starts the
 * training (lbl_6_bss_28 == 1), the break of a 4-player game or the lag for the break. */
void fn_6_4578(void)
{
    struct BilliardsSelSettings *sel;
    int i;

    sel = &lbl_1_bss_16F0;
    for (i = 0; i < 4; i++)
        lbl_6_bss_A80[i].unk1 = i;
    lbl_1_bss_176A = 0;
    lbl_6_bss_A80[0].unk2 = active_monkey_id[0];
    lbl_6_bss_A80[1].unk2 = active_monkey_id[1];
    lbl_6_bss_28 = sel->unk6;
    lbl_6_bss_14 = sel->unk0;
    lbl_6_bss_15 = 0;
    lbl_6_bss_7D = sel->unk1[(sel->unk6 == 1 || sel->unk7 == 1) ? 4 : active_monkey_id[1]];
    lbl_6_bss_C = (lbl_6_bss_28 == 1) ? (s8)3 : sel->unk7;
    lbl_6_bss_E = lbl_6_bss_D;
    lbl_6_bss_30 = 0;
    switch (lbl_6_bss_C)
    {
    case 0:
        lbl_6_bss_7F = 2;
        break;
    case 1:
        lbl_6_bss_7F = 4;
        lbl_6_bss_1E = 1;
        for (i = 3; i >= modeCtrl.playerCount; i--)
            lbl_6_bss_A80[i].unk3 = 1;
        lbl_6_bss_A80[0].unk6 = 20;
        lbl_6_bss_A80[1].unk6 = 20;
        lbl_6_bss_A80[2].unk6 = 20;
        lbl_6_bss_A80[3].unk6 = 20;
        lbl_6_bss_A80[2].unk2 = active_monkey_id[2];
        lbl_6_bss_A80[3].unk2 = active_monkey_id[3];
        if (modeCtrl.playerCount == 2)
        {
            struct BilliardsPlayer tmp;

            tmp = lbl_6_bss_A80[2];
            lbl_6_bss_A80[2] = lbl_6_bss_A80[1];
            lbl_6_bss_A80[1] = tmp;
            i = player_pad_map[2];
            player_pad_map[2] = player_pad_map[1];
            player_pad_map[1] = i;
        }
        break;
    case 2:
        lbl_6_bss_7F = 2;
        lbl_6_bss_1E = 1;
        lbl_6_bss_20 = 16;
        break;
    case 3:
        lbl_6_bss_7F = 2;
        lbl_6_bss_20 = 16;
        break;
    }
    if (lbl_6_bss_28 == 1)
    {
        lbl_6_bss_D = 8;
        cameras[0].eye.x = 1.1999999f;
        cameras[0].eye.y = 0.5f;
        cameras[0].eye.z = 10.05942f;
        for (i = 0; i < lbl_6_bss_20; i++)
        {
            lbl_6_bss_EF10[i].flags = 0;
            lbl_6_bss_EF10[i].unkC = 0.0f;
            lbl_6_bss_EF10[i].unk10 = 0.0f;
        }
        lbl_6_bss_EF10[0].flags = 1;
        lbl_6_bss_EF10[1].flags = 1;
        lbl_6_bss_A80[1].unk2 = lbl_6_rodata_8B0[0];
    }
    else if (lbl_6_bss_C == 1)
    {
        lbl_1_bss_176A = 0;
        fn_6_CB4();
        lbl_6_bss_30 = 0;
        lbl_6_bss_E = lbl_6_bss_D;
        g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
        g_player_id_for_sound = lbl_1_bss_176A;
        call_SoundReqID_arg_0(0x1E);
        fn_6_1145C(5, 1);
        lbl_6_bss_D = 13;
        fn_6_14C00(1);
    }
    else
    {
        lbl_6_bss_D = 9;
        fn_6_14C00(0);
        fn_6_5468();
    }
    fn_6_7910();
    if (modeCtrl.playerCount == 1)
    {
        if (lbl_6_bss_C == 1)
            lbl_6_bss_A80[2].unk3 = 1;
        else
            lbl_6_bss_A80[1].unk3 = 1;
    }
    if ((dip_switches & 1) && (pad_status_groups[2].unk0[0].button & PAD_TRIGGER_Z))
    {
        for (i = 0; i < lbl_6_bss_7F; i++)
            lbl_6_bss_A80[i].unk3 = 1;
    }
    lbl_6_bss_F5E4.unk0 = sel->unk8;
}

/* States 1-7: the debug setup menu (rules, first player, characters, number of games, table,
 * training); left/right change the current item (with auto-repeat), A goes to the next one. */
void fn_6_4AC8(void)
{
    s8 next;
    s8 moved;
    int i;

    next = 0;
    moved = 0;
    for (i = 0; i < 4; i++)
        lbl_6_bss_A80[i].unk1 = i + 1;
    for (i = 0; i < 4; i++)
    {
        if (pad_status_groups[i].unk0[0].err != 0)
            continue;
        if ((pad_status_groups[i].unk0[0].button & PAD_BUTTON_RIGHT) || pad_status_groups[i].unk0[0].stickX > 15)
        {
            if (lbl_6_bss_F5FC == 0 || (lbl_6_bss_F5FC > 30 && (lbl_6_bss_F5FC & 7) == 0))
            {
                switch (lbl_6_bss_D)
                {
                case 1:
                    lbl_6_bss_C = (lbl_6_bss_C + 1) % 4;
                    break;
                case 2:
                    lbl_1_bss_176A = 1 - lbl_1_bss_176A;
                    break;
                case 3:
                    lbl_6_bss_A80[0].unk2 = (lbl_6_bss_A80[0].unk2 + 1) & 3;
                    break;
                case 4:
                    lbl_6_bss_A80[1].unk2 = (lbl_6_bss_A80[1].unk2 + 1) & 3;
                    break;
                case 5:
                    lbl_6_bss_14 = (lbl_6_bss_14 + 1) & 3;
                    break;
                case 6:
                    lbl_6_bss_7D = (lbl_6_bss_7D + 1) % 5;
                    break;
                case 7:
                    lbl_6_bss_28 = 1;
                    break;
                }
            }
            moved = 1;
        }
        if ((pad_status_groups[i].unk0[0].button & PAD_BUTTON_LEFT) || pad_status_groups[i].unk0[0].stickX < -15)
        {
            if (lbl_6_bss_F5FC == 0 || (lbl_6_bss_F5FC > 30 && (lbl_6_bss_F5FC & 7) == 0))
            {
                switch (lbl_6_bss_D)
                {
                case 1:
                    lbl_6_bss_C = (lbl_6_bss_C + 3) % 4;
                    break;
                case 2:
                    lbl_1_bss_176A = 1 - lbl_1_bss_176A;
                    break;
                case 3:
                    lbl_6_bss_A80[0].unk2 = (lbl_6_bss_A80[0].unk2 + 3) & 3;
                    break;
                case 4:
                    lbl_6_bss_A80[1].unk2 = (lbl_6_bss_A80[1].unk2 + 3) & 3;
                    break;
                case 5:
                    lbl_6_bss_14 = (lbl_6_bss_14 + 3) & 3;
                    break;
                case 6:
                    lbl_6_bss_7D = (lbl_6_bss_7D + 4) % 5;
                    break;
                case 7:
                    lbl_6_bss_28 = 0;
                    break;
                }
            }
            moved = 1;
        }
        if ((pad_status_groups[i].unk0[0].button & PAD_BUTTON_A) && lbl_6_bss_30 > 30)
            next = 1;
    }
    lbl_6_bss_F5FC = (moved == 1) ? lbl_6_bss_F5FC + 1 : 0;
    if (!next)
        return;

    switch (lbl_6_bss_D)
    {
    case 1:
        switch (lbl_6_bss_C)
        {
        case 0:
            lbl_6_bss_7F = 2;
            break;
        case 1:
            lbl_6_bss_7F = 4;
            lbl_6_bss_1E = 1;
            lbl_6_bss_A80[1].unk3 = 1;
            lbl_6_bss_A80[3].unk3 = 1;
            lbl_6_bss_A80[0].unk6 = 20;
            lbl_6_bss_A80[1].unk6 = 20;
            lbl_6_bss_A80[2].unk6 = 20;
            lbl_6_bss_A80[3].unk6 = 20;
            lbl_6_bss_A80[1].unk2 = 0;
            lbl_6_bss_A80[2].unk2 = 1;
            lbl_6_bss_A80[3].unk2 = 3;
            break;
        case 2:
            lbl_6_bss_7F = 2;
            lbl_6_bss_1E = 1;
            lbl_6_bss_20 = 16;
            break;
        case 3:
            lbl_6_bss_7F = 2;
            lbl_6_bss_20 = 16;
            break;
        }
        lbl_6_bss_30 = 0;
        lbl_6_bss_E = lbl_6_bss_D;
        lbl_6_bss_D = 2;
        return;
    case 2:
        if (lbl_6_bss_C == 1)
        {
            if (pad_status_groups[0].unk0[0].button & PAD_BUTTON_LEFT)
            {
                lbl_6_bss_A80[0].unk3 = 1;
                lbl_6_bss_A80[0].unk2 = 2;
            }
            if (lbl_1_bss_176A == 1)
            {
                lbl_6_bss_A80[2].unk3 = 0;
                lbl_6_bss_A80[0].unk4 = 0;
                lbl_6_bss_A80[2].unk4 = 0;
                player_pad_map[2] = 1;
                lbl_6_bss_7D = 2;
            }
            else
            {
                lbl_6_bss_A80[2].unk3 = 1;
                lbl_6_bss_A80[0].unk4 = 1;
                lbl_6_bss_A80[2].unk4 = 1;
                player_pad_map[2] = 0;
                lbl_6_bss_7D = 4;
            }
            lbl_1_bss_176A = 0;
            fn_6_CB4();
            lbl_6_bss_30 = 0;
            lbl_6_bss_E = lbl_6_bss_D;
            g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
            g_player_id_for_sound = lbl_1_bss_176A;
            call_SoundReqID_arg_0(0x1E);
            fn_6_1145C(5, 1);
            lbl_6_bss_D = 13;
            fn_6_14C00(1);
            fn_6_7910();
            return;
        }
        if (lbl_1_bss_176A == 1)
        {
            lbl_6_bss_A80[1].unk3 = 0;
            if (pad_status_groups[1].unk0[0].err == 0)
                player_pad_map[1] = 1;
            else
                player_pad_map[1] = 0;
        }
        else
            lbl_6_bss_A80[1].unk3 = 1;
        if (pad_status_groups[0].unk0[0].button & PAD_BUTTON_LEFT)
        {
            lbl_6_bss_A80[0].unk3 = 1;
            lbl_6_bss_A80[1].unk3 = 1;
            lbl_6_bss_A80[2].unk3 = 1;
            lbl_6_bss_A80[3].unk3 = 1;
        }
        break;
    case 5:
        switch (lbl_6_bss_14)
        {
        case 0:
            lbl_6_bss_14 = 1;
            break;
        case 1:
            lbl_6_bss_14 = 3;
            break;
        case 2:
            lbl_6_bss_14 = 5;
            break;
        default:
            lbl_6_bss_14 = -1;
            break;
        }
        lbl_6_bss_15 = 0;
        break;
    }
    lbl_6_bss_E = lbl_6_bss_D;
    lbl_6_bss_30 = 0;
    if (lbl_6_bss_D == 2)
    {
        lbl_6_bss_A80[0].unk2 = 0;
        lbl_6_bss_D = 3;
    }
    else if (lbl_6_bss_D == 3)
    {
        lbl_6_bss_A80[1].unk2 = 0;
        lbl_6_bss_D = 4;
    }
    else if (lbl_6_bss_D == 4)
    {
        lbl_6_bss_14 = 0;
        lbl_6_bss_D = 5;
    }
    else if (lbl_6_bss_D == 5 && lbl_6_bss_A80[1].unk3 == 1)
    {
        lbl_6_bss_7D = 2;
        lbl_6_bss_D = 6;
    }
    else if (lbl_6_bss_D == 6)
    {
        lbl_6_bss_28 = 1;
        lbl_6_bss_D = 7;
    }
    else
    {
        if (lbl_6_bss_28 == 1)
        {
            lbl_6_bss_D = 8;
            cameras[0].eye.x = 1.1999999f;
            cameras[0].eye.y = 0.5f;
            cameras[0].eye.z = 10.05942f;
            for (i = 0; i < lbl_6_bss_20; i++)
            {
                lbl_6_bss_EF10[i].flags = 0;
                lbl_6_bss_EF10[i].unkC = 0.0f;
                lbl_6_bss_EF10[i].unk10 = 0.0f;
            }
            lbl_6_bss_EF10[0].flags = 1;
            lbl_6_bss_EF10[1].flags = 1;
            lbl_6_bss_A80[1].unk2 = lbl_6_rodata_8B0[0];
        }
        else
        {
            lbl_6_bss_D = 9;
            fn_6_14C00(0);
            fn_6_5468();
        }
        fn_6_7910();
    }
    lbl_1_bss_176A = 0;
}

/* Sets up the lag for the break: only the cue ball and the 1 ball on the table, side by side at
 * the head string, both power meters reset. */
void fn_6_5468(void)
{
    int i;

    for (i = 2; i < lbl_6_bss_20; i++)
    {
        lbl_6_bss_EF10[i].flags = 0;
        lbl_6_bss_EF10[i].unkC = 0.0f;
        lbl_6_bss_EF10[i].unk10 = 0.0f;
    }
    lbl_6_bss_EF10[0].pos.x = -11.1209f;
    lbl_6_bss_EF10[0].pos.z = -5.56042f;
    lbl_6_bss_EF10[0].unk38.x = 1.0f;
    lbl_6_bss_EF10[0].unk38.z = 0.0f;
    lbl_6_bss_EF10[1].pos.x = -11.1209f;
    lbl_6_bss_EF10[1].pos.z = 5.56042f;
    lbl_6_bss_EF10[1].unk38.x = 1.0f;
    lbl_6_bss_EF10[1].unk38.z = 0.0f;
    lbl_6_bss_4C = 0.0f;
    lbl_6_bss_50 = 0.0f;
    lbl_6_bss_54 = 0.016666668f;
    lbl_6_bss_58 = 0.016666668f;
    lbl_6_bss_EF10[0].unk1 = 0;
    lbl_6_bss_EF10[1].unk1 = 0;
    lbl_6_bss_F = 3;
    lbl_6_bss_10 = 1;
}

/* State 9: the lag for the break. Each player's power meter (lbl_6_bss_4C / lbl_6_bss_50,
 * speeds lbl_6_bss_54 / [2]) swings until A; once both have shot, the two shots are simulated
 * to the end, the camera is placed to watch the result and state 10 replays them. */
void fn_6_5614(void)
{
    struct ControllerInfo *pad0;
    float d;

    if (lbl_6_bss_EF10[0].unk1 == 0 && lbl_6_bss_30 >= 30
        && (lbl_6_bss_F5E4.unk0 == 0 || lbl_6_bss_F5E4.unk1 == 0))
    {
        lbl_6_bss_4C += lbl_6_bss_54;
        if (lbl_6_bss_4C > 0.999997f)
        {
            lbl_6_bss_4C = 1.0f;
            lbl_6_bss_54 = -lbl_6_bss_54;
        }
        else if (lbl_6_bss_4C < 3e-6f)
        {
            lbl_6_bss_4C = 0.0f;
            lbl_6_bss_54 = -lbl_6_bss_54;
        }
    }
    if (lbl_6_bss_EF10[1].unk1 == 0 && lbl_6_bss_30 >= 30
        && (lbl_6_bss_F5E4.unk0 == 0 || lbl_6_bss_F5E4.unk1 == 0))
    {
        lbl_6_bss_50 += lbl_6_bss_58;
        if (lbl_6_bss_50 > 0.999997f)
        {
            lbl_6_bss_50 = 1.0f;
            lbl_6_bss_58 = -lbl_6_bss_58;
        }
        else if (lbl_6_bss_50 < 3e-6f)
        {
            lbl_6_bss_50 = 0.0f;
            lbl_6_bss_58 = -lbl_6_bss_58;
        }
    }

    lbl_1_bss_176A = 0;
    fn_6_1CD0();
    pad0 = lbl_6_bss_F5D4;
    if (lbl_6_bss_EF10[0].unk1 == 0)
    {
        if (!(lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_A))
            lbl_6_bss_F &= 2;
        if ((lbl_6_bss_30 > 30 && !(lbl_6_bss_F & 1) && (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_A))
            || fabs(lbl_6_bss_54) > 0.05f)
        {
            if (lbl_6_bss_EF10[0].unk1 == 0)
            {
                g_smth_with_sound = 0;
                g_player_id_for_sound = 0;
                call_SoundReqID_arg_0(0x38A);
            }
            lbl_6_bss_EF10[0].unk1 = 1;
        }
    }

    lbl_1_bss_176A = 1;
    fn_6_1CD0();
    if (lbl_6_bss_EF10[0].unk1 == 1 || lbl_6_bss_F5D4 != pad0)
    {
        if (!(lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_A))
            lbl_6_bss_F &= 1;
        if ((lbl_6_bss_30 > 30 && !(lbl_6_bss_F & 2) && (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_A))
            || fabs(lbl_6_bss_58) > 0.05f)
        {
            if (lbl_6_bss_EF10[1].unk1 == 0)
            {
                g_smth_with_sound = 0;
                g_player_id_for_sound = 0;
                call_SoundReqID_arg_0(0x38A);
            }
            lbl_6_bss_EF10[1].unk1 = 1;
        }
    }
    else
    {
        /* one pad for both players: the second meter waits for the first shot */
        lbl_6_bss_50 = 0.0f;
        lbl_6_bss_58 = 0.016666668f;
    }

    /* both have shot: simulate the two shots to see whose ball stops closer to the head cushion */
    if (lbl_6_bss_EF10[0].unk1 != 0 && lbl_6_bss_EF10[1].unk1 != 0)
    {
        lbl_6_bss_4C += 0.01f * RANDF() - 0.005f;
        lbl_6_bss_50 += 0.01f * RANDF() - 0.005f;
        if (lbl_6_bss_4C < 0.01f)
            lbl_6_bss_4C = 0.01f;
        else if (lbl_6_bss_4C > 1.0f)
            lbl_6_bss_4C = 1.0f;
        if (lbl_6_bss_50 < 0.01f)
            lbl_6_bss_50 = 0.01f;
        else if (lbl_6_bss_50 > 1.0f)
            lbl_6_bss_50 = 1.0f;
        lbl_6_bss_4C = (lbl_6_bss_4C < 0.6f) ? math_sqrt(0.086119f * lbl_6_bss_4C)
                                             : 0.095186f + 0.367022f * (lbl_6_bss_4C * lbl_6_bss_4C);
        lbl_6_bss_50 = (lbl_6_bss_50 < 0.6f) ? math_sqrt(0.086119f * lbl_6_bss_50)
                                                   : 0.095186f + 0.367022f * (lbl_6_bss_50 * lbl_6_bss_50);
        lbl_6_bss_EF10[0].unk38.x *= lbl_6_bss_4C;
        lbl_6_bss_EF10[1].unk38.x *= lbl_6_bss_50;
        lbl_6_bss_4 = 0;
        do
            fn_6_1508C(0);
        while (fabs(lbl_6_bss_EF10[0].unk38.x) > 3e-6f || fabs(lbl_6_bss_EF10[1].unk38.x) > 3e-6f);

        d = fabs(lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[1].pos.x);
        if (d > 2.5f || d < 1.1920929e-07f)
        {
            cameras[0].eye.x = -44.48336f;
            cameras[0].eye.z = 0.0f;
            cameras[0].eye.y = 20.0f;
        }
        else
        {
            cameras[0].eye.x = (lbl_6_bss_EF10[0].pos.x < lbl_6_bss_EF10[1].pos.x) ? lbl_6_bss_EF10[0].pos.x - 0.5f
                                                                                   : lbl_6_bss_EF10[1].pos.x - 0.5f;
            cameras[0].eye.z = 22.24168f;
            cameras[0].eye.y = 3.0f;
        }
        lbl_6_bss_EF10[0].unk38.x = lbl_6_bss_4C;
        lbl_6_bss_EF10[1].unk38.x = lbl_6_bss_50;
        lbl_6_bss_EF10[0].pos.x = -11.1209f;
        lbl_6_bss_EF10[1].pos.x = -11.1209f;
        lbl_6_bss_EF10[0].pos.z = -5.56042f;
        lbl_6_bss_EF10[1].pos.z = 5.56042f;
        g_smth_with_sound = lbl_6_bss_A80[0].unk2;
        g_player_id_for_sound = 0;
        call_SoundReqID_arg_0(0x1E);
        g_smth_with_sound = lbl_6_bss_A80[1].unk2;
        g_player_id_for_sound = 0;
        call_SoundReqID_arg_0(0x1E);
        lbl_6_bss_EF10[0].unkC = 1.0f;
        lbl_6_bss_EF10[1].unkC = 1.0f;
        lbl_6_bss_30 = 0;
        lbl_6_bss_E = lbl_6_bss_D;
        lbl_6_bss_D = 10;
    }
}

/* State 13: ball in hand behind the head string (the break): the stick / pad moves the cue ball
 * along the string, A takes the shot (state 15). */
void fn_6_6328(void)
{
    float sc[2];
    float dx;
    float dz;

    math_sin_cos_v(lbl_6_bss_66 + lbl_6_bss_68, sc);
    dx = 0.5f * (0.5f * (0.016666668f * lbl_6_bss_F5D4->unk0[0].stickX));
    dz = -(0.5f * (0.5f * (0.016666668f * lbl_6_bss_F5D4->unk0[0].stickY)));
    if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_RIGHT)
        dx = 0.125f;
    else if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_LEFT)
        dx = -0.125f;
    if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_DOWN)
        dz = 0.125f;
    else if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_UP)
        dz = -0.125f;
    lbl_6_bss_EF10[0].pos.z += dz * sc[1] - dx * sc[0];
    if (lbl_6_bss_EF10[0].pos.z > 10.05942f)
        lbl_6_bss_EF10[0].pos.z = 10.05942f;
    else if (lbl_6_bss_EF10[0].pos.z < -10.05942f)
        lbl_6_bss_EF10[0].pos.z = -10.05942f;
    if (lbl_6_bss_13 == 0)
    {
        if (fn_6_1AD14())
        {
            lbl_6_bss_13 = 1;
            lbl_6_bss_30 = 0;
        }
    }
    else if (fn_6_1A9B8())
    {
        lbl_6_bss_13 = 0;
        lbl_6_bss_30 = 0;
    }
    lbl_6_bss_EF10[0].unk20 = lbl_6_bss_EF10[0].pos;
    lbl_6_bss_EF10[0].orient.x = 0.0f;
    lbl_6_bss_EF10[0].orient.y = 0.0f;
    lbl_6_bss_EF10[0].orient.z = 0.0f;
    lbl_6_bss_EF10[0].orient.w = 1.0f;
    lbl_6_bss_EF10[0].rot.x = 0.0f;
    lbl_6_bss_EF10[0].rot.y = 0.0f;
    lbl_6_bss_EF10[0].rot.z = 0.0f;
    lbl_6_bss_EF10[0].rot.w = 1.0f;
    if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_A) && lbl_6_bss_F == 0 && lbl_6_bss_30 > 30)
    {
        lbl_6_bss_F = 1;
        lbl_6_bss_30 = 0;
        lbl_6_bss_E = lbl_6_bss_D;
        fn_6_8060();
        lbl_6_bss_D = 15;
        lbl_6_bss_40 = 0;
        g_smth_with_sound = 0;
        g_player_id_for_sound = 0;
        call_SoundReqID_arg_0(0x175);
    }
}

/* last valid cue ball position while placing it (ball in hand) */
Vec lbl_6_data_2C4 = { 0.0f, 0.5f, 0.0f };

/* State 14: ball in hand anywhere on the table. Moves the cue ball with the stick / pad (or
 * back toward the last valid spot), keeps it off the object ball lbl_6_bss_5D and inside the
 * cushions, lifts it over other balls it overlaps, aims it at lbl_6_bss_5D; A places it
 * (state 15). */
void fn_6_66E4(void)
{
    float sc[2];
    Vec v;
    float dx;
    float dz;
    float dy;
    float d;
    s8 clipped;
    int i;

    if (fabs(lbl_6_bss_EF10[0].pos.y - 0.5f) < 1.1920929e-07f)
    {
        lbl_6_data_2C4.x = lbl_6_bss_EF10[0].pos.x;
        lbl_6_data_2C4.y = lbl_6_bss_EF10[0].pos.y;
        lbl_6_data_2C4.z = lbl_6_bss_EF10[0].pos.z;
    }
    math_sin_cos_v(lbl_6_bss_66 + lbl_6_bss_68, sc);
    v.x = 0.5f * (0.5f * (0.016666668f * lbl_6_bss_F5D4->unk0[0].stickX));
    v.y = 0.0f;
    v.z = -(0.5f * (0.5f * (0.016666668f * lbl_6_bss_F5D4->unk0[0].stickY)));
    if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_RIGHT)
        v.x = 0.125f;
    else if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_LEFT)
        v.x = -0.125f;
    if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_DOWN)
        v.z = 0.125f;
    else if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_UP)
        v.z = -0.125f;
    if (mathutil_vec_sq_len(&v) < 3e-6f)
    {
        /* no input: slide back toward the last valid spot */
        v.x = lbl_6_data_2C4.x - lbl_6_bss_EF10[0].pos.x;
        v.z = lbl_6_data_2C4.z - lbl_6_bss_EF10[0].pos.z;
        d = v.x * v.x + v.z * v.z;
        if (d > 0.040000003f)
        {
            d = 0.2f * math_rsqrt(d);
            v.x *= d;
            v.z *= d;
        }
        lbl_6_bss_EF10[0].pos.x += v.x;
        lbl_6_bss_EF10[0].pos.z += v.z;
    }
    else
    {
        lbl_6_bss_EF10[0].pos.x += v.x * sc[1] + v.z * sc[0];
        lbl_6_bss_EF10[0].pos.z += v.z * sc[1] - v.x * sc[0];
    }

    i = 0;
    do
    {
        clipped = 0;
        dx = lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[lbl_6_bss_5D].pos.x;
        dz = lbl_6_bss_EF10[0].pos.z - lbl_6_bss_EF10[lbl_6_bss_5D].pos.z;
        if (dx * dx + dz * dz < 1.010025f)
        {
            d = 1.005f * math_rsqrt(dx * dx + dz * dz);
            lbl_6_bss_EF10[0].pos.x = lbl_6_bss_EF10[lbl_6_bss_5D].pos.x + dx * d;
            lbl_6_bss_EF10[0].pos.z = lbl_6_bss_EF10[lbl_6_bss_5D].pos.z + dz * d;
            clipped = 1;
        }
        if (lbl_6_bss_EF10[0].pos.z > 10.05942f)
        {
            clipped |= 2;
            lbl_6_bss_EF10[0].pos.z = 10.05942f;
        }
        else if (lbl_6_bss_EF10[0].pos.z < -10.05942f)
        {
            clipped |= 2;
            lbl_6_bss_EF10[0].pos.z = -10.05942f;
        }
        if (lbl_6_bss_C == 3 && lbl_6_bss_26 == 1 && lbl_6_bss_EF10[0].pos.x > 11.1208f - 22.2417)
        {
            /* behind the head string only */
            clipped |= 2;
            lbl_6_bss_EF10[0].pos.x = -11.1209f;
        }
        else if (lbl_6_bss_EF10[0].pos.x > 21.181581f)
        {
            clipped |= 2;
            lbl_6_bss_EF10[0].pos.x = 21.181581f;
        }
        else if (lbl_6_bss_EF10[0].pos.x < -21.181581f)
        {
            clipped |= 2;
            lbl_6_bss_EF10[0].pos.x = -21.181581f;
        }
        i++;
    } while (clipped >= 2 && i <= 1000);
    if (i > 1000)
    {
        lbl_6_bss_EF10[0].pos.x = lbl_6_data_2C4.x;
        lbl_6_bss_EF10[0].pos.y = lbl_6_data_2C4.y;
        lbl_6_bss_EF10[0].pos.z = lbl_6_data_2C4.z;
    }

    lbl_6_bss_EF10[0].pos.y = 0.5f;
    for (i = 1; i < lbl_6_bss_20; i++)
    {
        if (lbl_6_bss_EF10[i].flags == 1 && i != lbl_6_bss_5D)
        {
            dx = lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[i].pos.x;
            dy = lbl_6_bss_EF10[0].pos.y - lbl_6_bss_EF10[i].pos.y;
            dz = lbl_6_bss_EF10[0].pos.z - lbl_6_bss_EF10[i].pos.z;
            if (dx * dx + dy * dy + dz * dz < 1.010025f)
                lbl_6_bss_EF10[0].pos.y = 0.5f + math_sqrt(1.010025f - dx * dx - dz * dz);
        }
    }
    lbl_6_bss_EF10[0].unk38.x = lbl_6_bss_EF10[lbl_6_bss_5D].pos.x - lbl_6_bss_EF10[0].pos.x;
    lbl_6_bss_EF10[0].unk38.z = lbl_6_bss_EF10[lbl_6_bss_5D].pos.z - lbl_6_bss_EF10[0].pos.z;
    vec_normalize_len(&lbl_6_bss_EF10[0].unk38);
    lbl_6_bss_EF10[0].unk38.x *= 1.5f;
    lbl_6_bss_EF10[0].unk38.z *= 1.5f;
    if (lbl_6_bss_13 == 1)
    {
        if (fn_6_1AD14())
        {
            lbl_6_bss_13 = 0;
            lbl_6_bss_30 = 0;
        }
    }
    else if (fn_6_1A9B8())
    {
        lbl_6_bss_13 = 1;
        lbl_6_bss_30 = 0;
    }
    lbl_6_bss_EF10[0].unk20 = lbl_6_bss_EF10[0].pos;
    lbl_6_bss_EF10[0].orient.x = 0.0f;
    lbl_6_bss_EF10[0].orient.y = 0.0f;
    lbl_6_bss_EF10[0].orient.z = 0.0f;
    lbl_6_bss_EF10[0].orient.w = 1.0f;
    lbl_6_bss_EF10[0].rot.x = 0.0f;
    lbl_6_bss_EF10[0].rot.y = 0.0f;
    lbl_6_bss_EF10[0].rot.z = 0.0f;
    lbl_6_bss_EF10[0].rot.w = 1.0f;
    if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_A) && lbl_6_bss_F == 0)
    {
        lbl_6_bss_EF10[0].pos.x = lbl_6_data_2C4.x;
        lbl_6_bss_EF10[0].pos.y = lbl_6_data_2C4.y;
        lbl_6_bss_EF10[0].pos.z = lbl_6_data_2C4.z;
        lbl_6_bss_F = 1;
        lbl_6_bss_30 = 0;
        lbl_6_bss_E = lbl_6_bss_D;
        fn_6_8060();
        g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
        g_player_id_for_sound = lbl_1_bss_176A;
        call_SoundReqID_arg_0(0x1E);
        lbl_6_bss_D = 15;
        fn_6_14C00(2);
        lbl_6_bss_40 = 0;
    }
}

/* State 19: calling the pocket. Left/right/up/down step the called pocket lbl_6_bss_5F (only
 * pockets on screen, see fn_6_7300), A confirms (state 18), B goes back. */
void fn_6_70A4(void)
{
    s8 moved;

    moved = 0;
    if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_RIGHT) || (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_DOWN)
        || lbl_6_bss_F5D4->unk0[0].stickX > 15 || lbl_6_bss_F5D4->unk0[0].stickY > 15)
    {
        if (lbl_6_bss_F600 == 0 || lbl_6_bss_F600 > 30)
            lbl_6_bss_5F = (lbl_6_bss_5F + 1) % 6;
        fn_6_7300(1);
        moved = 1;
        lbl_6_bss_F600++;
    }
    if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_LEFT) || (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_UP)
        || lbl_6_bss_F5D4->unk0[0].stickX < -15 || lbl_6_bss_F5D4->unk0[0].stickY < -15)
    {
        if (lbl_6_bss_F600 == 0 || lbl_6_bss_F600 > 30)
            lbl_6_bss_5F = (lbl_6_bss_5F + 5) % 6;
        fn_6_7300(-1);
        moved = 1;
        lbl_6_bss_F600++;
    }
    if (moved == 0)
        lbl_6_bss_F600 = 0;
    if ((lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_A) && lbl_6_bss_F == 0 && lbl_6_bss_30 > 30)
    {
        lbl_6_bss_30 = 0;
        lbl_6_bss_D = 18;
        lbl_6_bss_F = 1;
    }
    else if (lbl_6_bss_F5D4->unk0[0].button & PAD_BUTTON_B)
    {
        s8 state;
        s8 flag;

        lbl_6_bss_30 = 0;
        state = lbl_6_bss_E;
        lbl_6_bss_E = lbl_6_bss_D;
        lbl_6_bss_D = state;
        lbl_6_bss_4C = 0.0f;
        if (lbl_6_bss_26 == 0)
            flag = 1;
        else
            flag = 0;
        lbl_6_bss_5C = flag;
        call_SoundReqID_arg_0(0x119);
    }
}

/* Steps the called pocket lbl_6_bss_5F in direction dir until one of the four points around the
 * pocket's mouth is on screen (at most once around). */
#ifdef __MWERKS__
/* Not in the shipped code (dead-stripped at link, like billiards_pin_bss): the original
   created the TU's -1.0f literal here, before fn_6_7300's 1000.0f; this keeps .rodata in the
   original order. */
static void billiards_pin_rodata_m1(float *p)
{
    *p = -1.0f;
}
#endif

void fn_6_7300(s8 dir)
{
    Vec scr;
    Vec p;
    int i;

    for (i = 0; i < 6; i++)
    {
        mtxa_from_mtxb();
        p.x = lbl_6_rodata_820[lbl_6_bss_5F].pos.x + lbl_6_rodata_820[lbl_6_bss_5F].dirX * lbl_6_rodata_820[lbl_6_bss_5F].radius;
        p.z = lbl_6_rodata_820[lbl_6_bss_5F].pos.z + lbl_6_rodata_820[lbl_6_bss_5F].dirZ * lbl_6_rodata_820[lbl_6_bss_5F].radius;
        p.y = 0.0f;
        g_math_unk18(&p, &scr.x, cameras[0].sub28.view.tanHalfFov, cameras[0].sub28.view.aspect);
        if (scr.z < 0.0f && scr.x < 1000.0f && scr.y < 1000.0f)
            return;
        p.x = lbl_6_rodata_820[lbl_6_bss_5F].pos.x - lbl_6_rodata_820[lbl_6_bss_5F].dirX * lbl_6_rodata_820[lbl_6_bss_5F].radius;
        p.z = lbl_6_rodata_820[lbl_6_bss_5F].pos.z - lbl_6_rodata_820[lbl_6_bss_5F].dirZ * lbl_6_rodata_820[lbl_6_bss_5F].radius;
        g_math_unk18(&p, &scr.x, cameras[0].sub28.view.tanHalfFov, cameras[0].sub28.view.aspect);
        if (scr.z < 0.0f && scr.x < 1000.0f && scr.y < 1000.0f)
            return;
        p.x = lbl_6_rodata_820[lbl_6_bss_5F].pos.x + lbl_6_rodata_820[lbl_6_bss_5F].dirZ * lbl_6_rodata_820[lbl_6_bss_5F].radius;
        p.z = lbl_6_rodata_820[lbl_6_bss_5F].pos.z + lbl_6_rodata_820[lbl_6_bss_5F].dirX * lbl_6_rodata_820[lbl_6_bss_5F].radius;
        g_math_unk18(&p, &scr.x, cameras[0].sub28.view.tanHalfFov, cameras[0].sub28.view.aspect);
        if (scr.z < 0.0f && scr.x < 1000.0f && scr.y < 1000.0f)
            return;
        p.x = lbl_6_rodata_820[lbl_6_bss_5F].pos.x - lbl_6_rodata_820[lbl_6_bss_5F].dirZ * lbl_6_rodata_820[lbl_6_bss_5F].radius;
        p.z = lbl_6_rodata_820[lbl_6_bss_5F].pos.z - lbl_6_rodata_820[lbl_6_bss_5F].dirX * lbl_6_rodata_820[lbl_6_bss_5F].radius;
        g_math_unk18(&p, &scr.x, cameras[0].sub28.view.tanHalfFov, cameras[0].sub28.view.aspect);
        if (scr.z < 0.0f && scr.x < 1000.0f && scr.y < 1000.0f)
            return;
        lbl_6_bss_5F = (lbl_6_bss_5F + dir + 6) % 6;
    }
}

/* (Re)loads the monkeys inside the balls: the players' characters in the lag / training, the
 * shooter in the cue ball (and the last ball), the other balls cycle through the characters. */
void fn_6_7910(void)
{
    int count[4];
    int i;
    int last;
    int chara;

    for (i = 0; i < 16; i++)
    {
        if (lbl_6_bss_EF10[i].unk68 != NULL)
        {
            g_something_with_freeing_chara_heap_ape(lbl_6_bss_EF10[i].unk68);
            lbl_6_bss_EF10[i].unk68 = NULL;
        }
    }
    set_global_LOD(2);
    if (lbl_6_bss_D != 9 && lbl_6_bss_D != 10 && lbl_6_bss_D != 11)
    {
        last = 0;
        count[0] = count[1] = count[2] = count[3] = 0;
        for (i = 0; i < lbl_6_bss_20; i++)
        {
            if (!(s8)fn_6_12CE0(i))
                continue;
            if ((i == 0 || i == 1 || i == 2 || i == 3) && lbl_6_bss_D == 8)
                chara = lbl_6_bss_A80[i].unk2;
            else if (i == 0 || i == lbl_6_bss_20 - 1)
                chara = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
            else if (lbl_6_bss_20 == 16)
            {
                last = (last + 1) & 3;
                count[last]++;
                chara = last;
            }
            else if (lbl_6_bss_7F == 2)
            {
                do
                {
                    last = (last + 1) & 3;
                    count[last]++;
                } while (last == lbl_6_bss_A80[lbl_1_bss_176A].unk2 || last == lbl_6_bss_A80[1 - lbl_1_bss_176A].unk2);
                chara = last;
            }
            else
            {
                chara = i & 3;
                count[chara]++;
            }
            lbl_6_bss_EF10[i].unk68 = load_ape(chara, 2, 0x11, 1);
            lbl_6_bss_EF10[i].unk8 = lbl_6_bss_EF10[i].unk7 = 2;
            fn_1_D1F80(lbl_6_bss_EF10[i].unk68, 1, 0);
            lbl_6_bss_EF10[i].unk68->ballIdx = i;
            if ((i == 0 || i == 1 || ((i == 2 || i == 3) && lbl_6_bss_28 == 2)) && lbl_6_bss_D == 8)
                lbl_6_bss_EF10[i].unk68->colorIndex = i;
            else if (i == 0)
            {
                if (lbl_6_bss_C == 1 && lbl_6_bss_A80[1].unk3 == 1 && lbl_6_bss_A80[2].unk3 == 0
                    && (lbl_1_bss_176A == 1 || lbl_1_bss_176A == 2))
                    lbl_6_bss_EF10[i].unk68->colorIndex = 3 - lbl_1_bss_176A;
                else
                    lbl_6_bss_EF10[i].unk68->colorIndex = lbl_1_bss_176A;
            }
            else
                lbl_6_bss_EF10[i].unk68->colorIndex = count[chara] - 1;
        }
    }
    else
    {
        for (i = 0; i < lbl_6_bss_7F; i++)
        {
            chara = lbl_6_bss_A80[i].unk2;
            lbl_6_bss_EF10[i].unk68 = load_ape(chara, 2, 0x11, 1);
            lbl_6_bss_EF10[i].unk8 = lbl_6_bss_EF10[i].unk7 = 2;
            fn_1_D1F80(lbl_6_bss_EF10[i].unk68, 1, 0);
            lbl_6_bss_EF10[i].unk68->ballIdx = i;
            lbl_6_bss_EF10[i].unk68->colorIndex = i;
        }
    }
    lbl_6_bss_29 = 1;
}

/* After a scratch: if respot is set and the cue ball is off the table, puts it back at a random
 * free spot; then re-settles the balls (fn_6_1435C). */
void fn_6_7E3C(s8 respot)
{
    int i;

    fn_6_11EB0();
    if (respot && lbl_6_bss_EF10[0].flags != 1)
    {
        lbl_6_bss_EF10[0].flags = 1;
        do
        {
            lbl_6_bss_EF10[0].pos.x = 2.0f * (21.74168f * RANDF()) - 22.24168f - 0.5f;
            lbl_6_bss_EF10[0].pos.z = 2.0f * (10.62084f * RANDF()) - 11.12084f - 0.5f;
            for (i = 1; i < lbl_6_bss_20; i++)
            {
                if (lbl_6_bss_EF10[i].flags == 1
                    && mathutil_sum_of_sq_2(lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[i].pos.x,
                                            lbl_6_bss_EF10[0].pos.z - lbl_6_bss_EF10[i].pos.z) < 1.0f)
                    break;
            }
        } while (i < lbl_6_bss_20);
    }
    fn_6_1435C();
}

/* Prepares the next shot: reloads the monkeys, clears the per-shot ball state, re-spots the cue
 * ball if needed, finds the object ball (lowest on the table, or by the rules for 8-ball; re-racks
 * when there is none), aims the cue ball at it and resets the aiming camera and power. */
void fn_6_8060(void)
{
    int i;
    int j;

    if (dip_switches & 1)
        g_set_up_debugtext_buffer();
    fn_6_7910();
    for (i = 0; i < lbl_6_bss_20; i++)
    {
        lbl_6_bss_EF10[i].unkC = 0.0f;
        lbl_6_bss_EF10[i].unk10 = 0.0f;
        lbl_6_bss_EF10[i].pocketed = 0;
    }
    fn_6_11EB0();
    if (lbl_6_bss_EF10[0].flags != 1)
    {
        lbl_6_bss_EF10[0].flags = 1;
        do
        {
            lbl_6_bss_EF10[0].pos.x = 2.0f * (21.74168f * RANDF()) - 22.24168f - 0.5f;
            lbl_6_bss_EF10[0].pos.z = 2.0f * (10.62084f * RANDF()) - 11.12084f - 0.5f;
            for (j = 1; j < lbl_6_bss_20; j++)
            {
                if (lbl_6_bss_EF10[j].flags == 1
                    && mathutil_sum_of_sq_2(lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[j].pos.x,
                                            lbl_6_bss_EF10[0].pos.z - lbl_6_bss_EF10[j].pos.z) < 1.0f)
                    break;
            }
        } while (j < lbl_6_bss_20);
    }
    fn_6_1435C();
    for (i = 1; i < lbl_6_bss_20; i++)
    {
        if (lbl_6_bss_EF10[i].flags == 1)
            break;
        lbl_6_bss_EF10[i].flags = 0;
    }
    if (lbl_6_bss_C == 3)
        i = fn_6_12D40(lbl_1_bss_176A);
    if (i == lbl_6_bss_20)
    {
        lbl_6_bss_5D = 0;
        fn_6_CB4();
        fn_6_8060();
        return;
    }
    lbl_6_bss_5D = i;
    lbl_6_bss_EF10[0].unk38.x = lbl_6_bss_EF10[i].pos.x - lbl_6_bss_EF10[0].pos.x;
    lbl_6_bss_EF10[0].unk38.z = lbl_6_bss_EF10[i].pos.z - lbl_6_bss_EF10[0].pos.z;
    vec_normalize_len(&lbl_6_bss_EF10[0].unk38);
    lbl_6_bss_EF10[0].unk38.x *= 1.5f;
    lbl_6_bss_EF10[0].unk38.z *= 1.5f;
    lbl_6_bss_EF10[lbl_6_bss_5D].unkC = 1.0f;
    lbl_6_bss_EF10[lbl_6_bss_5D].unk10 = 0.0f;
    lbl_6_bss_F604.cueTarget.x = lbl_6_bss_EF10[0].pos.x;
    lbl_6_bss_F604.cueTarget.y = lbl_6_bss_EF10[0].pos.y;
    lbl_6_bss_F604.cueTarget.z = lbl_6_bss_EF10[0].pos.z;
    lbl_6_bss_F604.ballTarget.x = lbl_6_bss_EF10[0].pos.x;
    lbl_6_bss_F604.ballTarget.y = lbl_6_bss_EF10[0].pos.y;
    lbl_6_bss_F604.ballTarget.z = lbl_6_bss_EF10[0].pos.z;
    lbl_6_bss_4C = 0.0f;
    lbl_6_bss_54 = 0.022222223f;
    lbl_6_bss_74 = lbl_6_bss_78 = 0.0f;
    lbl_6_data_170.x = lbl_6_bss_EF10[0].pos.x;
    lbl_6_data_170.y = 1.0f + lbl_6_bss_EF10[0].pos.y;
    lbl_6_data_170.z = lbl_6_bss_EF10[0].pos.z;
    lbl_6_bss_66 = math_atan2(-lbl_6_bss_EF10[0].unk38.x, -lbl_6_bss_EF10[0].unk38.z);
    lbl_6_bss_68 = 0;
    lbl_6_bss_64 = -0x800;
    lbl_6_bss_6C = 20.0f;
    lbl_6_bss_38 = 0;
    fn_6_F0E4();
}
