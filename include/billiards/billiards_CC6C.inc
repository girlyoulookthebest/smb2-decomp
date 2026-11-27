/* fragment of billiards.c, see the TU: g_references_420_04, fn_6_E570, fn_6_E764, fn_6_F0E4,
 * fn_6_F12C, fn_6_F1CC, fn_6_11058, fn_6_1145C, fn_6_11C94 (0xCC6C-0x11EB0) */

void fn_1_E6760(Mtx mtx);
void fn_1_E6BD0(int state);
void g_return_to_sel_ngc(int a);
s32 fn_6_11058(s8 stat);
s8 fn_6_11C94(s8 mode);
void g_math_unk8(Quat *q, float t, Vec *a, Vec *b);
void event_dest(int id);
void fn_6_8060(void);
void fn_1_D250C(float a);
s8 fn_1_2F5B0(int cameraId, Vec *pos, s8 *pan, s8 *span);
int call_SoundReqID_arg_1_copy(u32 soundId);
void SoundRevID(int soundId, u8 reverb);

/* Set result (state 0x1A): while the match goes on, the racked balls roll back onto the table
 * and settle; when the match is over the balls go to the corners. After the delay or A:
 * end of the match -> results / tournament next match, else the next set (break). */
void g_references_420_04(void)
{
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec savedPos;
    s8 charas[5];
    s8 ranks[5];
    s8 order[4];
    struct BilliardsPlayer tmp;
    int i;
    int j;
    s8 settled;
    s8 iter;
    s8 overlap;
    s8 onGoing;
    int goesOn;
    s8 t;
    float dx;
    float dy;
    float dz;
    float lenSq;

    settled = 0;
    goesOn = 0;
    if ((lbl_6_bss_C == 1 && lbl_6_bss_14 != (s8)lbl_6_bss_15)
     || (lbl_6_bss_A80[0].unk6 < lbl_6_bss_14 / 2 + 1 && lbl_6_bss_A80[1].unk6 < lbl_6_bss_14 / 2 + 1)
     || lbl_6_bss_14 == -1)
        goesOn = 1;
    onGoing = goesOn;
    if (onGoing)
    {
        if (lbl_6_bss_30 == 1)
        {
            cameras[0].eye.x = -44.48336f;
            cameras[0].eye.y = 15.0f;
            cameras[0].eye.z = 0.0f;
            lbl_6_bss_EF10[9].pos.y = 0.5f;
            for (i = 0; i < 2; i++)
            {
                lbl_6_bss_EF10[i].rot.x = 0.0f;
                lbl_6_bss_EF10[i].rot.y = 0.0f;
                lbl_6_bss_EF10[i].rot.z = 0.0f;
                lbl_6_bss_EF10[i].rot.w = 1.0f;
            }
        }
        lbl_6_bss_EF10[0].unkC = 0.0f;
        lbl_6_bss_EF10[0].unk10 = 0.0f;
        if (lbl_6_bss_EF10[0].flags == 1)
            lbl_6_bss_EF10[0].pos.y = 0.5f;
        for (i = 1; i < lbl_6_bss_20; i++)
        {
            lbl_6_bss_EF10[i].flags = 1;
            lbl_6_bss_EF10[i].unkC = 1.0f;
            lbl_6_bss_EF10[i].unk10 = 0.0f;
            if (lbl_6_bss_EF10[i].pos.y < 0.49999988f)
            {
                lbl_6_bss_EF10[i].pos.y += 0.2f;
                if (lbl_6_bss_EF10[i].pos.y >= 0.5f)
                    lbl_6_bss_EF10[i].pos.y = 0.5f;
            }
            else
            {
                lbl_6_bss_EF10[i].pos.y = 0.5f;
                lbl_6_bss_EF10[i].unk38.x = lbl_6_bss_EF10[i].unk2C.x - lbl_6_bss_EF10[i].pos.x;
                lbl_6_bss_EF10[i].unk38.y = 0.0f;
                lbl_6_bss_EF10[i].unk38.z = lbl_6_bss_EF10[i].unk2C.z - lbl_6_bss_EF10[i].pos.z;
                lenSq = mathutil_vec_sq_len(&lbl_6_bss_EF10[i].unk38);
                if (lenSq > 0.000003f)
                {
                    if (lenSq > 0.040000003f)
                    {
                        vec_normalize_len(&lbl_6_bss_EF10[i].unk38);
                        lbl_6_bss_EF10[i].unk38.x *= 0.2f;
                        lbl_6_bss_EF10[i].unk38.z *= 0.2f;
                    }
                    else
                        settled++;
                    lbl_6_bss_EF10[i].pos.x += lbl_6_bss_EF10[i].unk38.x;
                    lbl_6_bss_EF10[i].pos.z += lbl_6_bss_EF10[i].unk38.z;
                    if (i != 0)
                        g_math_unk8(&lbl_6_bss_EF10[i].rot, 0.5f, &lbl_6_bss_EF10[i].unk38, &up);
                }
                else
                {
                    settled++;
                    lbl_6_bss_EF10[i].rot.x = 0.0f;
                    lbl_6_bss_EF10[i].rot.y = 0.0f;
                    lbl_6_bss_EF10[i].rot.z = 0.0f;
                    lbl_6_bss_EF10[i].rot.w = 1.0f;
                }
            }
        }
        if (settled == lbl_6_bss_20 - 1 && lbl_6_bss_30 < 420)
            lbl_6_bss_30 = 420;
        /* stack the balls that overlap on top of each other */
        iter = 0;
        do
        {
            overlap = 0;
            for (i = 0; i < lbl_6_bss_20 - 1; i++)
            {
                if (lbl_6_bss_EF10[i].flags != 1)
                    continue;
                for (j = i + 1; j < lbl_6_bss_20; j++)
                {
                    if (lbl_6_bss_EF10[j].flags != 1)
                        continue;
                    dx = lbl_6_bss_EF10[i].pos.x - lbl_6_bss_EF10[j].pos.x;
                    dy = lbl_6_bss_EF10[i].pos.y - lbl_6_bss_EF10[j].pos.y;
                    dz = lbl_6_bss_EF10[i].pos.z - lbl_6_bss_EF10[j].pos.z;
                    if (dx * dx + dy * dy + dz * dz < 1.0f)
                    {
                        lenSq = math_sqrt(1.0 - dx * dx - dz * dz);
                        lbl_6_bss_EF10[i].pos.y = lenSq + lbl_6_bss_EF10[j].pos.y;
                        overlap = 1;
                    }
                }
            }
            iter++;
        } while (overlap && iter < 100);
    }
    else
    {
        if (lbl_6_bss_30 == 1)
        {
            g_related_to_pause_menu_input.flags |= 2;
            g_smth_with_sound = 0;
            g_player_id_for_sound = 0;
            call_SoundReqID_arg_0(0x1E0);
        }
        lbl_6_bss_EF10[1].pos.x = -22.24168f;
        lbl_6_bss_EF10[1].pos.z = -11.12084f;
        lbl_6_bss_EF10[2].pos.x = 22.24168f;
        lbl_6_bss_EF10[2].pos.z = -11.12084f;
        lbl_6_bss_EF10[3].pos.x = -22.24168f;
        lbl_6_bss_EF10[3].pos.z = 11.12084f;
        lbl_6_bss_EF10[4].pos.x = 22.24168f;
        lbl_6_bss_EF10[4].pos.z = 11.12084f;
        lbl_6_bss_EF10[1].unkC = 1.0f;
        lbl_6_bss_EF10[2].unkC = 1.0f;
        lbl_6_bss_EF10[3].unkC = 1.0f;
        lbl_6_bss_EF10[4].unkC = 1.0f;
        lbl_6_bss_EF10[1].unk10 = 0.0f;
        lbl_6_bss_EF10[2].unk10 = 0.0f;
        lbl_6_bss_EF10[3].unk10 = 0.0f;
        lbl_6_bss_EF10[4].unk10 = 0.0f;
    }

    if ((onGoing && (lbl_6_bss_30 > 480 || fn_6_11C94(0) != 0))
     || (!onGoing && lbl_6_bss_30 > 180 && fn_6_11C94(0) != 0))
    {

        if (((lbl_6_bss_C == 0 || lbl_6_bss_C == 2 || lbl_6_bss_C == 3) && lbl_6_bss_14 != -1
             && ((lbl_6_bss_28 == 0 && (lbl_6_bss_A80[0].unk6 >= lbl_6_bss_14 / 2 + 1 || lbl_6_bss_A80[1].unk6 >= lbl_6_bss_14 / 2 + 1))
                 || (lbl_6_bss_28 == 4 && lbl_6_bss_A80[0].unk6 >= lbl_6_bss_14 / 2 + 1)
                 || (lbl_6_bss_28 > 0 && lbl_6_bss_A80[1].unk6 >= lbl_6_bss_14 / 2 + 1)))
         || (lbl_6_bss_C == 1 && lbl_6_bss_14 == (s8)lbl_6_bss_15
             && (lbl_6_bss_28 == 0
                 || (lbl_6_bss_28 == 2
                     && (lbl_6_bss_A80[0].unk6 < lbl_6_bss_A80[1].unk6 || lbl_6_bss_A80[0].unk6 < lbl_6_bss_A80[2].unk6
                         || lbl_6_bss_A80[0].unk6 < lbl_6_bss_A80[3].unk6)))))
        {
            /* the match is over: free the monkeys, go to the results */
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
            camera_set_state(0x46);
            lbl_1_data_6DC4 = 0.1f;
            lbl_6_bss_E = lbl_6_bss_D;
            lbl_6_bss_30 = 0;
            lbl_6_bss_D = 0x1B;
            lbl_6_bss_1C = 0;
            event_dest(0x13);
            event_init(0x13);
            g_fade_track_volume(100, 8);
            event_init(0xE);
            if (lbl_6_bss_C == 1)
            {
                if (lbl_6_bss_A80[1].unk3 == 1 && lbl_6_bss_A80[2].unk3 == 0)
                {
                    tmp = lbl_6_bss_A80[1];
                    lbl_6_bss_A80[1] = lbl_6_bss_A80[2];
                    lbl_6_bss_A80[2] = tmp;
                }
                for (i = 0; i < lbl_6_bss_7F; i++)
                {
                    charas[i] = lbl_6_bss_A80[i].unk2;
                    if (lbl_6_bss_A80[i].unk3 != 0)
                        charas[i] |= 0x40;
                    order[i] = i;
                }
                for (i = 0; i < lbl_6_bss_7F; i++)
                {
                    for (j = 0; j < lbl_6_bss_7F - 1; j++)
                    {
                        if (lbl_6_bss_A80[order[j]].unk6 < lbl_6_bss_A80[order[j + 1]].unk6)
                        {
                            t = order[j];
                            order[j] = order[j + 1];
                            order[j + 1] = t;
                        }
                    }
                }
                for (i = 0; i < lbl_6_bss_7F; i++)
                {
                    if (i != 0 && lbl_6_bss_A80[order[i]].unk6 == lbl_6_bss_A80[order[i - 1]].unk6)
                        ranks[order[i]] = ranks[order[i - 1]];
                    else
                        ranks[order[i]] = i;
                }
                g_related_to_pause_menu_input.flags |= 2;
                event_init(0xC);
                fn_1_E4708(charas, ranks);
                g_load_stage_for_menu_bg(3, 1);
                if (lbl_6_bss_28 == 2)
                    fn_1_E67BC(2);
            }
            else if (lbl_6_bss_28 == 4 && lbl_6_bss_A80[0].unk6 >= lbl_6_bss_14 / 2 + 1)
            {
                /* won the tournament: the ending */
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
                    lbl_1_bss_176A = 0;
                }
                else
                {
                    ranks[0] = 1;
                    ranks[1] = 0;
                    lbl_1_bss_176A = 1;
                }
                g_related_to_pause_menu_input.flags |= 2;
                event_init(0xC);
                fn_1_E4708(charas, ranks);
                g_load_stage_for_menu_bg(3, 1);
            }
            fn_6_12968();
            fade_screen_to_color(0x100, 0xFFFFFF, 4);
            return;
        }

        if ((lbl_6_bss_28 > 0 && (lbl_6_bss_C == 0 || lbl_6_bss_C == 2 || lbl_6_bss_C == 3)
             && lbl_6_bss_A80[0].unk6 >= lbl_6_bss_14 / 2 + 1)
         || (lbl_6_bss_C == 1 && (s8)lbl_6_bss_15 >= lbl_6_bss_14 && lbl_6_bss_A80[0].unk6 >= lbl_6_bss_A80[1].unk6
             && lbl_6_bss_A80[0].unk6 >= lbl_6_bss_A80[2].unk6 && lbl_6_bss_A80[0].unk6 >= lbl_6_bss_A80[3].unk6))
        {
            /* tournament: the next match */
            lbl_6_bss_28++;
            if (lbl_6_bss_28 == 4
             && (lbl_6_bss_14 >= 90
                 || (lbl_6_bss_EBA0[1][1].wins + lbl_6_bss_EBA0[3][1].wins == 0 && lbl_6_bss_EBA0[2][0].unk28 >= 80
                     && lbl_6_bss_7D == 4)
                 || (pad_status_groups[player_pad_map[0]].unk0[0].triggerLeft > 20
                     && pad_status_groups[player_pad_map[0]].unk0[0].triggerLeft < 100
                     && pad_status_groups[player_pad_map[0]].unk0[0].triggerRight > 20
                     && pad_status_groups[player_pad_map[0]].unk0[0].triggerRight < 100)))
                lbl_6_bss_6 = 1;
            else
                lbl_6_bss_6 = 0;
            for (i = 0; i < lbl_6_bss_20; i++)
            {
                lbl_6_bss_EF10[i].flags = 0;
                lbl_6_bss_EF10[i].unkC = 0.0f;
                lbl_6_bss_EF10[i].unk10 = 0.0f;
            }
            switch (lbl_6_bss_28)
            {
            case 2:
            default:
                lbl_6_bss_7F = 4;
                lbl_6_bss_1E = 1;
                lbl_6_bss_A80[1].unk3 = 1;
                lbl_6_bss_A80[2].unk3 = 1;
                lbl_6_bss_A80[3].unk3 = 1;
                lbl_6_bss_A80[0].unk6 = 20;
                lbl_6_bss_A80[1].unk6 = 20;
                lbl_6_bss_A80[2].unk6 = 20;
                lbl_6_bss_A80[3].unk6 = 20;
                lbl_6_bss_A80[1].unk2 = 0;
                lbl_6_bss_A80[2].unk2 = 1;
                lbl_6_bss_A80[3].unk2 = 2;
                lbl_6_bss_EF10[0].flags = 1;
                lbl_6_bss_EF10[1].flags = 1;
                lbl_6_bss_EF10[2].flags = 1;
                lbl_6_bss_EF10[3].flags = 1;
                lbl_6_bss_20 = 10;
                lbl_6_bss_15 = 0;
                lbl_6_bss_C = 1;
                break;
            case 3:
                lbl_6_bss_7F = 2;
                lbl_6_bss_1E = 0;
                lbl_6_bss_EF10[0].flags = 1;
                lbl_6_bss_EF10[1].flags = 1;
                lbl_6_bss_A80[1].unk2 = lbl_6_rodata_8B0[lbl_6_bss_28 - 1];
                lbl_6_bss_15 = 0;
                lbl_6_bss_A80[0].unk6 = 0;
                lbl_6_bss_A80[1].unk6 = 0;
                lbl_6_bss_20 = 10;
                lbl_6_bss_C = 0;
                break;
            case 4:
                lbl_6_bss_7F = 2;
                lbl_6_bss_1E = 1;
                lbl_6_bss_20 = 16;
                lbl_6_bss_EF10[0].flags = 1;
                lbl_6_bss_EF10[1].flags = 1;
                lbl_6_bss_A80[1].unk2 = lbl_6_rodata_8B0[lbl_6_bss_28 - 1];
                lbl_6_bss_15 = 0;
                lbl_6_bss_A80[0].unk6 = 0;
                lbl_6_bss_A80[1].unk6 = 0;
                lbl_6_bss_C = 2;
                break;
            }
            lbl_6_bss_E = lbl_6_bss_D;
            lbl_6_bss_30 = 0;
            lbl_6_bss_D = 8;
            cameras[0].eye.x = 1.1999999f;
            cameras[0].eye.y = 0.5f;
            cameras[0].eye.z = 10.05942f;
            fn_6_7910();
            g_fade_track_volume(100, 8);
            g_related_to_pause_menu_input.flags &= ~2;
            return;
        }

        /* the next set */
        lbl_6_bss_30 = 0;
        lbl_6_bss_E = lbl_6_bss_D;
        if (lbl_6_bss_C == 1 && lbl_6_bss_EF10[0].flags == 1)
        {
            /* JPN 9-ball: the cue ball stays where it stopped */
            savedPos = lbl_6_bss_EF10[0].pos;
            fn_6_CB4();
            lbl_6_bss_EF10[0].pos = savedPos;
            lbl_6_bss_EF10[0].pos.y = 0.5f;
            lbl_6_bss_EF10[0].flags = 1;
            fn_6_8060();
            lbl_6_bss_E = 0xD;
            lbl_6_bss_D = 0xF;
            fn_6_14C00(2);
            lbl_6_bss_40 = 0;
            g_smth_with_sound = 0;
            g_player_id_for_sound = 0;
            call_SoundReqID_arg_0(0x175);
            fn_6_14C00(1);
        }
        else
        {
            if (lbl_6_bss_C == 1)
                lbl_1_bss_176A = (lbl_1_bss_176A + 1) % lbl_6_bss_7F;
            else if ((s8)lbl_6_bss_15 & 1)
                lbl_1_bss_176A = 1 - lbl_6_bss_17;
            else
                lbl_1_bss_176A = lbl_6_bss_17;
            fn_6_CB4();
            lbl_6_bss_D = 0xD;
            fn_6_14C00(1);
        }
        g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
        g_player_id_for_sound = lbl_1_bss_176A;
        call_SoundReqID_arg_0(0x1E);
        if (lbl_6_bss_C == 0 || lbl_6_bss_C == 1)
        {
            fn_6_1145C(5, 1);
            if (lbl_6_bss_C == 0)
                fn_6_1145C(4, 1);
        }
        fn_6_7910();
        fn_1_D250C(1.0f);
        g_fade_track_volume(100, 8);
    }
}

/* Endless mode result / exit: the total result camera at frame 240, the level announcement,
 * and on A (fn_6_11C94) the fade out and return to the menu. */
void fn_6_E570(void)
{
    Mtx mtx;

    mtxa_from_identity();
    mtxa_translate_xyz(0.0f, 1.0f, 0.0f);
    mtxa_to_mtx(mtx);
    fn_1_E6760(mtx);
    if (lbl_6_bss_30 == 240 && lbl_6_bss_28 == 5)
    {
        fn_1_E6BD0(2);
        camera_set_state(0x41);
        cameras[1].mode = 0x42;
        cameras[0].unk26 = 10;
        cameras[0].flags |= 0x10;
        cameras[1].unk26 = 10;
        cameras[1].flags |= 0x10;
        lbl_1_bss_1768 = 0x2AAA;
    }
    if (lbl_6_bss_28 == 5 && lbl_6_bss_30 > 240 && lbl_1_bss_1768 <= 0x1000)
        fn_1_E67BC(0xB);
    if (((lbl_6_bss_28 != 5 && lbl_6_bss_30 > 120) || (lbl_6_bss_28 == 5 && (s8)lbl_6_bss_1C != 0))
     && fn_6_11C94(2) != 0)
    {
        call_SoundReqID_arg_0(0xD1);
        lbl_6_bss_30 = -61;
    }
    if (lbl_6_bss_30 < 0)
    {
        if (lbl_6_bss_30 == -61)
        {
            fade_screen_to_color(0x101, 0xFFFFFF, 60);
            g_fade_track_volume(60, 2);
        }
        if (lbl_6_bss_30 == -1)
        {
            dest_all_events();
            g_return_to_sel_ngc(modeCtrl.gameType);
        }
    }
}

/* Lag for the break (two-cue-ball shot to the cushion): the mode's music at frame 1 (and frame 4
 * for the final), the two cue balls (and the demo balls) set up on the head string, the
 * special-match decoration balls in a ring, the camera; after 120 frames or A, either JPN 9-ball
 * starts directly or the lag shot begins. */
void fn_6_E764(void)
{
    float sincos[2];
    int i;
    int j;

    if (lbl_6_bss_30 == 1)
    {
        g_smth_with_sound = 0;
        g_player_id_for_sound = 0;
        switch (lbl_6_bss_28)
        {
        case 1:
            call_SoundReqID_arg_0(0x16F);
            break;
        case 2:
            SoundRevID(call_SoundReqID_arg_1_copy(0x170), 0x20);
            break;
        case 3:
            SoundRevID(call_SoundReqID_arg_1_copy(0x171), 0x40);
            break;
        case 4:
            if (lbl_6_bss_6 != 0)
                SoundRevID(call_SoundReqID_arg_1_copy(0x182), 0x7F);
            else
                SoundRevID(call_SoundReqID_arg_1_copy(0x178), 0x60);
            break;
        }
    }
    if (lbl_6_bss_30 == 4)
    {
        g_smth_with_sound = 0;
        g_player_id_for_sound = 0;
        switch (lbl_6_bss_28)
        {
        case 4:
            if (lbl_6_bss_6 != 0)
                SoundRevID(call_SoundReqID_arg_1_copy(0x182), 0x7F);
            else
                SoundRevID(call_SoundReqID_arg_1_copy(0x178), 0x60);
            break;
        }
    }
    lbl_6_bss_EF10[0].pos.x = -1.0f;
    lbl_6_bss_EF10[0].pos.y = 0.5f;
    lbl_6_bss_EF10[0].pos.z = 0.0f;
    lbl_6_bss_EF10[1].pos.x = 1.0f;
    lbl_6_bss_EF10[1].pos.y = 0.5f;
    lbl_6_bss_EF10[1].pos.z = 0.0f;
    lbl_6_bss_EF10[2].pos.x = 0.29289323f;
    lbl_6_bss_EF10[2].pos.y = 0.5f;
    lbl_6_bss_EF10[2].pos.z = -0.70710677f;
    lbl_6_bss_EF10[3].pos.x = 1.7071068f;
    lbl_6_bss_EF10[3].pos.y = 0.5f;
    lbl_6_bss_EF10[3].pos.z = -0.70710677f;
    lbl_6_bss_EF10[0].unkC = 1.0f;
    lbl_6_bss_EF10[0].unk10 = 0.0f;
    lbl_6_bss_EF10[1].unkC = 1.0f;
    lbl_6_bss_EF10[1].unk10 = 0.0f;
    if (lbl_6_bss_EF10[2].flags != 0)
    {
        lbl_6_bss_EF10[2].unkC = 1.0f;
        lbl_6_bss_EF10[2].unk10 = 0.0f;
    }
    if (lbl_6_bss_EF10[3].flags != 0)
    {
        lbl_6_bss_EF10[3].unkC = 1.0f;
        lbl_6_bss_EF10[3].unk10 = 0.0f;
    }
    lbl_6_bss_EF10[0].rot.x = 0.0f;
    lbl_6_bss_EF10[0].rot.y = 0.0f;
    lbl_6_bss_EF10[0].rot.z = 0.0f;
    lbl_6_bss_EF10[0].rot.w = 1.0f;
    lbl_6_bss_EF10[1].rot.x = 0.0f;
    lbl_6_bss_EF10[1].rot.y = 0.0f;
    lbl_6_bss_EF10[1].rot.z = 0.0f;
    lbl_6_bss_EF10[1].rot.w = 1.0f;
    lbl_6_bss_EF10[2].rot.x = 0.0f;
    lbl_6_bss_EF10[2].rot.y = 0.0f;
    lbl_6_bss_EF10[2].rot.z = 0.0f;
    lbl_6_bss_EF10[2].rot.w = 1.0f;
    lbl_6_bss_EF10[3].rot.x = 0.0f;
    lbl_6_bss_EF10[3].rot.y = 0.0f;
    lbl_6_bss_EF10[3].rot.z = 0.0f;
    lbl_6_bss_EF10[3].rot.w = 1.0f;
    if (lbl_6_bss_6 != 0)
    {
        for (i = 0; i < lbl_6_bss_20 - 3; i++)
        {
            math_sin_cos_v(i * 0xAAA + 0x6000, sincos);
            lbl_6_bss_EF10[i + 2].pos.x = sincos[0];
            lbl_6_bss_EF10[i + 2].pos.z = sincos[1];
            lbl_6_bss_EF10[i + 2].pos.x *= 4.0;
            lbl_6_bss_EF10[i + 2].pos.z *= 4.0;
            lbl_6_bss_EF10[i + 2].pos.y = 0.5f;
            lbl_6_bss_EF10[i + 2].flags = 1;
            lbl_6_bss_EF10[i + 2].rot.x = 0.0f;
            lbl_6_bss_EF10[i + 2].rot.y = 0.0f;
            lbl_6_bss_EF10[i + 2].rot.z = 0.0f;
            lbl_6_bss_EF10[i + 2].rot.w = 1.0f;
        }
    }
    cameras[0].eye.x = 0.01f * (120 - lbl_6_bss_30);
    cameras[0].eye.y = 0.5f;
    cameras[0].eye.z = 10.05942f;
    if (lbl_6_bss_30 > 120 || fn_6_11C94(0) != 0)
    {
        lbl_6_bss_E = lbl_6_bss_D;
        lbl_6_bss_30 = 0;
        if (lbl_6_bss_C == 1)
        {
            lbl_1_bss_176A = 0;
            fn_6_CB4();
            lbl_6_bss_30 = 0;
            lbl_6_bss_E = lbl_6_bss_D;
            g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
            g_player_id_for_sound = lbl_1_bss_176A;
            call_SoundReqID_arg_0(0x1E);
            fn_6_1145C(5, 1);
            lbl_6_bss_D = 0xD;
            fn_6_14C00(1);
        }
        else
        {
            lbl_6_bss_D = 9;
            fn_6_14C00(0);
            for (j = 2; j < lbl_6_bss_20; j++)
            {
                lbl_6_bss_EF10[j].flags = 0;
                lbl_6_bss_EF10[j].unkC = 0.0f;
                lbl_6_bss_EF10[j].unk10 = 0.0f;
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
        fn_6_7910();
    }
}

/* Clears the delayed sound request queue. */
void fn_6_F0E4(void)
{
    int i;

    for (i = 0; i < 0x40; i++)
    {
        lbl_6_bss_FF28[i].delay = -1;
        lbl_6_bss_FF28[i].soundId = 0;
    }
}

/* Queues sound soundId to be played after delay frames (first free slot), remembering the
 * current sound context. */
void fn_6_F12C(s16 delay, s32 soundId)
{
    int i;

    for (i = 0; i < 0x40; i++)
    {
        if (lbl_6_bss_FF28[i].delay == -1)
        {
            lbl_6_bss_FF28[i].delay = delay;
            lbl_6_bss_FF28[i].soundId = soundId;
            lbl_6_bss_FF28[i].smthWithSound = g_smth_with_sound;
            lbl_6_bss_FF28[i].playerIdForSound = g_player_id_for_sound;
            return;
        }
    }
}

/* 3D sound id with the pan/span from fn_1_2F5B0 */
#define BILLIARDS_SND(id, pan, span) ((((pan) & 0x7F) << 18) | (id) | (((span) & 0x7F) << 25))

/* Ball sounds every frame: ball-ball clicks (and the characters' reactions), cushion hits,
 * the cue ball's break shot, crowd reactions when a ball drops near a pocket, pocket sounds,
 * the scratch and good/bad pocket jingles, the crowd on a decisive ball; then the delayed sound
 * queue (fn_6_F12C) and the previous ball positions. */
void fn_6_F1CC(void)
{
    s8 pan;
    s8 span;
    s8 ballHitChars[4];
    s8 cushionHitChars[4];
    Vec ballPos;
    Vec cushionPos;
    int i;
    int j;
    int ballHits;
    int cushionHits;
    int flag;
    float ballImpact;
    float cushionImpact;
    float r2;
    float inv;
    float invCushion;

    if (lbl_6_bss_30 == 0)
    {
        /* (only x is in the loop in the original; y and z go to the entry after the last ball) */
        for (i = 0; i < lbl_6_bss_20; i++)
            lbl_6_bss_1032C[i].x = lbl_6_bss_EF10[i].pos.x;
#ifdef __MWERKS__
        lbl_6_bss_1032C[i].y = lbl_6_bss_EF10[i].pos.y;
        lbl_6_bss_1032C[i].z = lbl_6_bss_EF10[i].pos.z;
#endif
    }
    for (i = 0; i < 4; i++)
    {
        ballHitChars[i] = 0;
        cushionHitChars[i] = 0;
    }
    ballHits = 0;
    cushionHits = 0;
    ballImpact = 0.0f;
    cushionImpact = 0.0f;
    ballPos.x = ballPos.y = ballPos.z = 0.0f;
    cushionPos.x = cushionPos.y = cushionPos.z = 0.0f;
    for (i = 0; i < lbl_6_bss_4; i++)
    {
        if (lbl_6_bss_103EC[i].type == 3)
        {
            ballHits++;
            ballImpact += lbl_6_bss_103EC[i].impact;
            ballPos.x += lbl_6_bss_103EC[i].pos.x;
            ballPos.y += lbl_6_bss_103EC[i].pos.y;
            ballPos.z += lbl_6_bss_103EC[i].pos.z;
            if ((s8)fn_6_12CE0(lbl_6_bss_103EC[i].ballId) != 0)
                ballHitChars[lbl_6_bss_EF10[lbl_6_bss_103EC[i].ballId].unk68->charaId] = 1;
            if ((s8)fn_6_12CE0(lbl_6_bss_103EC[i].otherId) != 0)
                ballHitChars[lbl_6_bss_EF10[lbl_6_bss_103EC[i].otherId].unk68->charaId] = 1;
        }
        else if (lbl_6_bss_103EC[i].type == 0)
        {
            cushionHits++;
            cushionImpact += lbl_6_bss_103EC[i].impact;
            cushionPos.x += lbl_6_bss_103EC[i].pos.x;
            cushionPos.y += lbl_6_bss_103EC[i].pos.y;
            cushionPos.z += lbl_6_bss_103EC[i].pos.z;
            if ((s8)fn_6_12CE0(lbl_6_bss_103EC[i].ballId) != 0)
                cushionHitChars[lbl_6_bss_EF10[lbl_6_bss_103EC[i].ballId].unk68->charaId] = 1;
            if (lbl_6_bss_D == 0xB)
            {
                if (lbl_6_bss_A80[0].unk3 == 0 && lbl_6_bss_103EC[i].ballId == 0)
                    g_rumble_controller(player_pad_map[0], 1, 7);
                if (lbl_6_bss_A80[1].unk3 == 0 && lbl_6_bss_103EC[i].ballId == 1)
                    g_rumble_controller(player_pad_map[1], 1, 7);
            }
            else if (lbl_6_bss_A80[lbl_1_bss_176A].unk3 == 0 && lbl_6_bss_103EC[i].ballId == 0)
            {
                g_rumble_controller(player_pad_map[lbl_1_bss_176A], 1, 7);
            }
        }
    }
    inv = 1.0f / ballHits;
    invCushion = 1.0f / cushionHits;
    ballPos.x *= inv;
    ballPos.y *= inv;
    ballPos.z *= inv;
    cushionPos.x *= invCushion;
    cushionPos.y *= invCushion;
    cushionPos.z *= invCushion;

    /* ball against ball */
    if (ballImpact > 0.01f)
    {
        fn_1_2F5B0(0, &ballPos, &pan, &span);
        if (ballImpact < 0.1f)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x79, pan, span));
        else if (ballImpact < 0.2f)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x7A, pan, span));
        else if (ballImpact < 0.3f)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x7C, pan, span));
        else if (ballImpact < 0.4f)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x7B, pan, span));
        else if (ballImpact < 0.5f)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x74, pan, span));
        else if (ballImpact < 0.6f)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x77, pan, span));
        else if (ballImpact < 0.7f)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x76, pan, span));
        else
            call_SoundReqID_arg_0(BILLIARDS_SND(0x75, pan, span));
        for (i = 0; i < 4; i++)
        {
            if (ballHitChars[i] == 0)
                continue;
            if (i == lbl_6_bss_A80[lbl_1_bss_176A].unk2)
                flag = 0;
            else
                flag = 0x3B000;
            g_smth_with_sound = i;
            g_player_id_for_sound = lbl_1_bss_176A;
            if (ballImpact < 0.1f)
                fn_6_F12C(2, flag | BILLIARDS_SND(0x17, pan, span));
            else if (ballImpact < 0.3f)
                fn_6_F12C(2, flag | BILLIARDS_SND(0x18, pan, span));
            else
                fn_6_F12C(2, flag | BILLIARDS_SND(0x1A, pan, span));
        }
    }

    /* cushion */
    if (cushionHits > 0)
    {
        fn_1_2F5B0(0, &cushionPos, &pan, &span);
        if (cushionImpact > 0.1f)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x72, pan, span));
        else if (cushionImpact > 0.001f)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x73, pan, span));
        if (cushionImpact > 0.01f)
        {
            for (i = 0; i < 4; i++)
            {
                if (i == lbl_6_bss_A80[lbl_1_bss_176A].unk2)
                    flag = 0;
                else
                    flag = 0x3B000;
                g_smth_with_sound = i;
                g_player_id_for_sound = lbl_1_bss_176A;
                if (cushionHitChars[i] == 0)
                    continue;
                switch (rand() & 7)
                {
                case 0:
                    fn_6_F12C(2, flag | BILLIARDS_SND(0x5A, pan, span));
                    break;
                case 1:
                    fn_6_F12C(2, flag | BILLIARDS_SND(0x5B, pan, span));
                    break;
                case 2:
                    fn_6_F12C(2, flag | BILLIARDS_SND(0x5C, pan, span));
                    break;
                case 3:
                    fn_6_F12C(2, flag | BILLIARDS_SND(0x5D, pan, span));
                    break;
                case 4:
                    fn_6_F12C(2, flag | BILLIARDS_SND(0x5E, pan, span));
                    break;
                case 5:
                    fn_6_F12C(2, flag | BILLIARDS_SND(0x5F, pan, span));
                    break;
                case 6:
                    fn_6_F12C(2, flag | BILLIARDS_SND(0x60, pan, span));
                    break;
                case 7:
                default:
                    fn_6_F12C(2, flag | BILLIARDS_SND(0x61, pan, span));
                    break;
                }
            }
        }
    }

    /* the break shot */
    if (lbl_6_bss_EF10[0].flags == -60)
    {
        ballPos.x = lbl_6_bss_EF10[0].pos.x;
        ballPos.y = lbl_6_bss_EF10[0].pos.y;
        ballPos.z = lbl_6_bss_EF10[0].pos.z;
        fn_1_2F5B0(0, &ballPos, &pan, &span);
        g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
        g_player_id_for_sound = lbl_1_bss_176A;
        call_SoundReqID_arg_0(BILLIARDS_SND(0x1D, pan, span));
    }

    /* a character's ball rolls up to a pocket: its owner reacts */
    for (i = 0; i < 6; i++)
    {
        r2 = 3.0f * lbl_6_rodata_820[i].radius;
        r2 = r2 * r2;
        for (j = 0; j < lbl_6_bss_20; j++)
        {
            if ((s8)fn_6_12CE0(j) != 0 && lbl_6_bss_EF10[j].flags == 1
             && mathutil_sum_of_sq_2(lbl_6_rodata_820[i].pos.x - lbl_6_bss_EF10[j].pos.x,
                                     lbl_6_rodata_820[i].pos.z - lbl_6_bss_EF10[j].pos.z) < r2
             && mathutil_sum_of_sq_2(lbl_6_rodata_820[i].pos.x - lbl_6_bss_1032C[j].x,
                                     lbl_6_rodata_820[i].pos.z - lbl_6_bss_1032C[j].z) >= r2)
            {
                ballPos.x = lbl_6_bss_EF10[j].pos.x;
                ballPos.y = lbl_6_bss_EF10[j].pos.y;
                ballPos.z = lbl_6_bss_EF10[j].pos.z;
                fn_1_2F5B0(0, &ballPos, &pan, &span);
                g_smth_with_sound = lbl_6_bss_EF10[j].unk68->charaId;
                g_player_id_for_sound = lbl_1_bss_176A;
                if (lbl_6_bss_EF10[j].unk68->charaId == lbl_6_bss_A80[lbl_1_bss_176A].unk2)
                    flag = 0;
                else
                    flag = 0x3B000;
                switch ((rand() & 0x7FFF) % 8)
                {
                default:
                    call_SoundReqID_arg_0(flag | BILLIARDS_SND(0x3A, pan, span));
                    break;
                case 1:
                    call_SoundReqID_arg_0(flag | BILLIARDS_SND(0x3B, pan, span));
                    break;
                case 2:
                    call_SoundReqID_arg_0(flag | BILLIARDS_SND(0x3F, pan, span));
                    break;
                case 3:
                    call_SoundReqID_arg_0(flag | BILLIARDS_SND(0x53, pan, span));
                    break;
                case 4:
                    call_SoundReqID_arg_0(flag | BILLIARDS_SND(0x54, pan, span));
                    break;
                case 5:
                    call_SoundReqID_arg_0(flag | BILLIARDS_SND(0x55, pan, span));
                    break;
                case 6:
                    call_SoundReqID_arg_0(flag | BILLIARDS_SND(0x56, pan, span));
                    break;
                case 7:
                    call_SoundReqID_arg_0(flag | BILLIARDS_SND(0x57, pan, span));
                    break;
                }
                break;
            }
        }
    }

    /* balls dropping into the pockets */
    for (i = 0; i < lbl_6_bss_20; i++)
    {
        if (lbl_6_bss_EF10[i].flags == -30)
        {
            ballPos.x = lbl_6_bss_EF10[i].pos.x;
            ballPos.y = lbl_6_bss_EF10[i].pos.y;
            ballPos.z = lbl_6_bss_EF10[i].pos.z;
            fn_1_2F5B0(0, &ballPos, &pan, &span);
            call_SoundReqID_arg_0(BILLIARDS_SND(0x80, pan, span));
            call_SoundReqID_arg_0(BILLIARDS_SND(0x7F, pan, span));
        }
        if (lbl_6_bss_EF10[i].flags != -1)
            continue;
        if (i == 0)
        {
            call_SoundReqID_arg_0(0x158);
        }
        else if (lbl_6_bss_EF10[0].flags == 1 && lbl_6_bss_11 == lbl_6_bss_5D
              && (lbl_6_bss_C != 3 || fn_6_12C10(i, lbl_1_bss_176A) != 0))
        {
            if ((lbl_6_bss_C == 3 && i == 8)
             || (lbl_6_bss_C == 2
                 && (lbl_6_bss_38 + lbl_6_bss_A80[lbl_1_bss_176A].unk5 > 60
                     || (lbl_6_bss_38 + lbl_6_bss_A80[lbl_1_bss_176A].unk5 == 60
                         && lbl_6_bss_A80[1 - lbl_1_bss_176A].unk5 == 60)))
             || (lbl_6_bss_C == 0 && i == 9)
             || (lbl_6_bss_C == 1 && i == 9 && lbl_6_bss_EF10[1].flags != 1 && lbl_6_bss_EF10[2].flags != 1
                 && lbl_6_bss_EF10[3].flags != 1 && lbl_6_bss_EF10[4].flags != 1 && lbl_6_bss_EF10[5].flags != 1
                 && lbl_6_bss_EF10[6].flags != 1 && lbl_6_bss_EF10[7].flags != 1 && lbl_6_bss_EF10[8].flags != 1))
                call_SoundReqID_arg_0(0x14D);
            else if (i == lbl_6_bss_5D)
                call_SoundReqID_arg_0(0x14E);
            else
                call_SoundReqID_arg_0(0x14F);
        }
    }

    /* the crowd on a decisive ball */
    if ((lbl_6_bss_EF10[lbl_6_bss_20 - 1].flags == -60
         || (lbl_6_bss_D != 9 && lbl_6_bss_D != 0xA && lbl_6_bss_D != 0xB && lbl_6_bss_D != 0xC
             && ((lbl_6_bss_C == 0 && lbl_6_bss_EF10[9].flags == 0)
                 || (lbl_6_bss_C == 3 && lbl_6_bss_EF10[8].flags == 0 && fn_6_12C10(8, lbl_1_bss_176A) != 0
                     && lbl_6_bss_5F != -1
                     && mathutil_sum_of_sq_2(lbl_6_bss_EF10[8].pos.x - lbl_6_rodata_820[lbl_6_bss_5F].pos.x,
                                             lbl_6_bss_EF10[8].pos.z - lbl_6_rodata_820[lbl_6_bss_5F].pos.z) < 9.0f)
                 || (lbl_6_bss_C == 2 && lbl_6_bss_38 + lbl_6_bss_A80[lbl_1_bss_176A].unk5 > 60)
                 || (lbl_6_bss_38 + lbl_6_bss_A80[lbl_1_bss_176A].unk5 == 60
                     && lbl_6_bss_A80[1 - lbl_1_bss_176A].unk5 == 60)
                 || (lbl_6_bss_C == 1 && lbl_6_bss_EF10[1].flags == 0 && lbl_6_bss_EF10[2].flags == 0
                     && lbl_6_bss_EF10[3].flags == 0 && lbl_6_bss_EF10[4].flags == 0 && lbl_6_bss_EF10[5].flags == 0
                     && lbl_6_bss_EF10[6].flags == 0 && lbl_6_bss_EF10[7].flags == 0 && lbl_6_bss_EF10[8].flags == 0
                     && lbl_6_bss_EF10[9].flags == 0))
             && lbl_6_bss_10328 == 0))
     && lbl_6_bss_EF10[0].flags == 1 && lbl_6_bss_11 == lbl_6_bss_5D)
    {
        lbl_6_bss_10328 = (rand() & 0x7F) + 180;
        ballPos.x = lbl_6_bss_EF10[lbl_6_bss_20 - 1].pos.x;
        ballPos.y = lbl_6_bss_EF10[lbl_6_bss_20 - 1].pos.y;
        ballPos.z = lbl_6_bss_EF10[lbl_6_bss_20 - 1].pos.z;
        fn_1_2F5B0(0, &ballPos, &pan, &span);
        g_smth_with_sound = lbl_6_bss_A80[lbl_1_bss_176A].unk2;
        g_player_id_for_sound = lbl_1_bss_176A;
        if (lbl_6_bss_26 == 0)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x59, pan, span));
        else if (lbl_6_bss_5D == lbl_6_bss_20 - 1)
            call_SoundReqID_arg_0(BILLIARDS_SND(0x1B, pan, span));
        else
            call_SoundReqID_arg_0(BILLIARDS_SND(0x58, pan, span));
    }
    if (lbl_6_bss_10328 > 0)
        lbl_6_bss_10328--;

    /* the delayed sounds */
    for (i = 0; i < 0x40; i++)
    {
        if (lbl_6_bss_FF28[i].delay < 0)
            continue;
        lbl_6_bss_FF28[i].delay--;
        if (lbl_6_bss_FF28[i].delay == -1)
        {
            g_smth_with_sound = lbl_6_bss_FF28[i].smthWithSound;
            g_player_id_for_sound = lbl_6_bss_FF28[i].playerIdForSound;
            call_SoundReqID_arg_0(lbl_6_bss_FF28[i].soundId);
        }
    }
    for (i = 0; i < lbl_6_bss_20; i++)
    {
        lbl_6_bss_1032C[i].x = lbl_6_bss_EF10[i].pos.x;
        lbl_6_bss_1032C[i].y = lbl_6_bss_EF10[i].pos.y;
        lbl_6_bss_1032C[i].z = lbl_6_bss_EF10[i].pos.z;
    }
}

/* Sum of one statistic (0-17) over the players of the current game mode. */
s32 fn_6_11058(s8 stat)
{
    s32 sum = 0;
    int i;

    for (i = 0; i < lbl_6_bss_7F; i++)
    {
        switch (stat)
        {
        case 0:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].aces;
            break;
        case 1:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].runOuts;
            break;
        case 2:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].fouls;
            break;
        case 3:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].chng;
            break;
        case 4:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].breakAces;
            break;
        case 5:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].breakRuns;
            break;
        case 6:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].combos;
            break;
        case 7:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].cannons;
            break;
        case 8:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].kisses;
            break;
        case 9:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].unk2;
            break;
        case 10:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].unk4;
            break;
        case 11:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].unk3;
            break;
        case 12:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].drops;
            break;
        case 13:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].shots;
            break;
        case 14:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].wins;
            break;
        case 15:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].twoDas;
            break;
        case 16:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].twoDtm;
            break;
        case 17:
            sum += lbl_6_bss_EBA0[lbl_6_bss_28][i].unk28;
            break;
        }
    }
    return sum;
}

/* Adds delta to one statistic (0-17) of the current player; when a highlighted statistic first
 * reaches 2 in total (shots: every player has shot and the total is a multiple of 8), shows it
 * in the statistics panel (lbl_6_bss_EBA0[mode][0].unk0/unk1/unk8). */
void fn_6_1145C(s8 stat, s8 delta)
{
    s8 show = 0;
    s8 all;
    s8 i;

    switch (stat)
    {
    case 0:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].aces += delta;
        if (fn_6_11058(stat) > 1)
        {
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 = 1;
            show = 1;
        }
        break;
    case 1:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].runOuts += delta;
        if (fn_6_11058(stat) > 1)
        {
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 = 1;
            show = 1;
        }
        break;
    case 2:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].fouls += delta;
        if (fn_6_11058(stat) > 1)
        {
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 = 1;
            show = 1;
        }
        break;
    case 3:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].chng += delta;
        break;
    case 4:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].breakAces += delta;
        break;
    case 5:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].breakRuns += delta;
        break;
    case 6:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].combos += delta;
        if (fn_6_11058(stat) > 1)
        {
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 = 1;
            show = 1;
        }
        break;
    case 7:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].cannons += delta;
        if (fn_6_11058(stat) > 1)
        {
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 = 1;
            show = 1;
        }
        break;
    case 8:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].kisses += delta;
        if (fn_6_11058(stat) > 1)
        {
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 = 1;
            show = 1;
        }
        break;
    case 9:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk2 += delta;
        break;
    case 10:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk4 += delta;
        break;
    case 11:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].unk3 += delta;
        break;
    case 12:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].drops += delta;
        break;
    case 13:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].shots += delta;
        all = 1;
        for (i = 0; i < lbl_6_bss_7F; i++)
        {
            if (lbl_6_bss_EBA0[lbl_6_bss_28][i].shots == 0)
                all = 0;
        }
        if (all && (fn_6_11058(stat) & 7) == 0)
        {
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 = 1;
            show = 1;
        }
        break;
    case 14:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].wins += delta;
        break;
    case 15:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].twoDas += delta;
        if (fn_6_11058(stat) > 1)
        {
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 = 1;
            show = 1;
        }
        break;
    case 16:
        lbl_6_bss_EBA0[lbl_6_bss_28][lbl_1_bss_176A].twoDtm += delta;
        break;
    case 17:
        lbl_6_bss_EBA0[lbl_6_bss_28][0].unk28 += delta;
        break;
    }
    if (show)
    {
        lbl_6_bss_EBA0[lbl_6_bss_28][0].unk0 = stat;
        lbl_6_bss_EBA0[lbl_6_bss_28][0].unk8 = 0;
    }
}

/* Waits for A on the result screens. mode 0: every human player must press A (CPU players count
 * as pressed), 1: the current player, 2: anyone (or immediately on a CPU's turn). Resets the
 * pressed mask when the state changes; nothing during the first 30 frames. */
s8 fn_6_11C94(s8 mode)
{
    int i;
    s8 mask;

    if (lbl_6_bss_D != lbl_6_bss_1086C)
    {
        lbl_6_bss_1086C = lbl_6_bss_D;
        lbl_6_bss_1B = 0;
        for (i = 0; i < lbl_6_bss_7F; i++)
        {
            if (lbl_6_bss_A80[i].unk3 != 0 && mode == 0)
                lbl_6_bss_1B |= 1 << i;
        }
        return 0;
    }
    if (lbl_6_bss_30 < 30)
        return 0;
    for (i = 0; i < lbl_6_bss_7F; i++)
    {
        if (pad_status_groups[player_pad_map[i]].unk0[2].button & PAD_BUTTON_A)
        {
            if (mode == 2 || lbl_6_bss_A80[lbl_1_bss_176A].unk3 != 0)
                return 1;
            lbl_6_bss_1B |= 1 << i;
        }
        if (lbl_6_bss_A80[i].unk3 != 0 && mode == 0)
            lbl_6_bss_1B |= 1 << i;
    }
    switch (mode)
    {
    case 0:
    default:
        mask = (1 << lbl_6_bss_7F) - 1;
        break;
    case 1:
        mask = 1 << lbl_1_bss_176A;
        break;
    }
    if (mask == (mask & lbl_6_bss_1B))
        return 1;
    return 0;
}
