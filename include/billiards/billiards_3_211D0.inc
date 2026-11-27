/* fragment of billiards_3.c, see the TU */

void fn_6_244EC(void);
void destroy_sprite_with_unique_id(s32 id);

/* HUD sprites, rebuilt every frame: the set result faces, the rack/set counters and scores,
 * the ball rack (balls still on the table), the next ball to hit, the current player's
 * marker, the shot power gauges, the debug safe-area frame and the per-player score panels.
 * Then fn_6_244EC. */
void fn_6_211D0(void)
{
    /* bmp of the face of a player's character [character][0-3 by score i] */
    s16 winFaces[4][4] = {
        { 0x0F, 0x47, 0x48, 0x48 },
        { 0x20, 0x2F, 0x30, 0x30 },
        { 0x33, 0x33, 0x41, 0x41 },
        { 0x03, 0x5C, 0x5D, 0x5D },
    };
    s16 loseFaces[4][4] = {
        { 0x0F, 0x13, 0x16, 0x1C },
        { 0x20, 0x24, 0x27, 0x2C },
        { 0x33, 0x35, 0x38, 0x3E },
        { 0x03, 0x09, 0x4D, 0x56 },
    };
    int i;
    s8 swapCpu;
    float offsetX;
    int u;
    int row;
    float alpha1;
    int j;
    struct Sprite *sprite;
    float frac;
    int count;
    int v;
    float alpha2;
    s8 end;
    float panelY;
    float gauge;
    s8 start;
    int score;
    int x;

    if (lbl_6_bss_C == 1 && lbl_6_bss_A80[1].unk3 == 1 && lbl_6_bss_A80[2].unk3 == 0)
        swapCpu = TRUE;
    else
        swapCpu = FALSE;
    destroy_sprite_with_unique_id(0);

    /* set result: both players' faces */
    if (lbl_6_bss_D == 0x1A && (lbl_6_bss_C == 0 || lbl_6_bss_C == 2 || lbl_6_bss_C == 3))
    {
        if (lbl_6_bss_A80[0].unk6 < lbl_6_bss_14 / 2 + 1 && lbl_6_bss_A80[1].unk6 < lbl_6_bss_14 / 2 + 1)
            u = 0;
        else
            u = -80;
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 200.0f;
            sprite->y = (s16)u + 208;
            sprite->textAlign = 4;
            sprite->flags |= 0x01000000;
            sprite->widescreenArg = 200;
            sprite->scaleX = 0.6f;
            sprite->scaleY = 0.39000002f;
            sprite->depth = 0.1f;
            i = lbl_6_bss_A80[0].unk6 - lbl_6_bss_A80[1].unk6;
            if ((s8)lbl_6_bss_61 == 0)
            {
                if (i > 3)
                    i = 3;
                else if (i < 0)
                    i = 0;
                sprite->bmpId = winFaces[lbl_6_bss_A80[0].unk2][i];
            }
            else
            {
                i = -i;
                if (i > 3)
                    i = 3;
                else if (i < 0)
                    i = 0;
                sprite->bmpId = loseFaces[lbl_6_bss_A80[0].unk2][i];
            }
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 440.0f;
            sprite->y = (s16)u + 208;
            sprite->textAlign = 4;
            sprite->flags |= 0x01000000;
            sprite->widescreenArg = 440;
            sprite->scaleX = 0.6f;
            sprite->scaleY = 0.39000002f;
            sprite->depth = 0.1f;
            i = lbl_6_bss_A80[1].unk6 - lbl_6_bss_A80[0].unk6;
            if ((s8)lbl_6_bss_61 == 1)
            {
                if (i > 3)
                    i = 3;
                else if (i < 0)
                    i = 0;
                sprite->bmpId = winFaces[lbl_6_bss_A80[1].unk2][i];
            }
            else
            {
                i = -i;
                if (i > 3)
                    i = 3;
                else if (i < 0)
                    i = 0;
                sprite->bmpId = loseFaces[lbl_6_bss_A80[1].unk2][i];
            }
        }
    }

    /* JPN 9-ball: "RACK" and the rack number */
    if (lbl_6_bss_C == 1 && lbl_6_bss_D != 9 && lbl_6_bss_D != 0xA && lbl_6_bss_D != 0xB && lbl_6_bss_D != 0xC
     && lbl_6_bss_D != 0x1B && lbl_6_bss_D != 8 && lbl_6_bss_D != 0x1A && lbl_6_bss_D != 0x18)
    {
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 205.0f;
            sprite->y = 43.0f;
            sprite->textAlign = 0;
            sprite->unk90 = 0.5681818f;
            sprite->unk94 = 0.5f;
            sprite->unk98 = 0.4318182f + sprite->unk90;
            sprite->unk9C = 0.25f + sprite->unk94;
            sprite->scaleX = 0.4318182f;
            sprite->scaleY = 0.25f;
            sprite->depth = 0.1f;
            sprite->bmpId = 0x807;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            i = ((s8)lbl_6_bss_15 + 1) % 10;
            u = i % 6 * 14;
            v = i / 6 * 16;
            sprite->type = 1;
            if ((s8)lbl_6_bss_15 + 1 < 10)
                sprite->x = 247.0f;
            else
                sprite->x = 261.0f;
            sprite->y = 43.0f;
            sprite->textAlign = 0;
            sprite->unk90 = u / 84.0f;
            sprite->unk94 = v / 32.0f;
            sprite->unk98 = 0.16666667f + sprite->unk90;
            sprite->unk9C = 0.5f + sprite->unk94;
            sprite->scaleX = 0.16666667f;
            sprite->scaleY = 0.5f;
            sprite->depth = 0.1f;
            sprite->bmpId = 0x80E;
        }
        if ((s8)lbl_6_bss_15 + 1 >= 10)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                i = ((s8)lbl_6_bss_15 + 1) / 10;
                u = i % 6 * 14;
                v = i / 6 * 16;
                sprite->type = 1;
                sprite->x = 247.0f;
                sprite->y = 43.0f;
                sprite->textAlign = 0;
                sprite->unk90 = u / 84.0f;
                sprite->unk94 = v / 32.0f;
                sprite->unk98 = 0.16666667f + sprite->unk90;
                sprite->unk9C = 0.5f + sprite->unk94;
                sprite->scaleX = 0.16666667f;
                sprite->scaleY = 0.5f;
                sprite->depth = 0.1f;
                sprite->bmpId = 0x80E;
            }
        }
    }

    /* 9-ball, rotation, 8-ball: the two players' set counts */
    if ((lbl_6_bss_C == 0 || lbl_6_bss_C == 2 || lbl_6_bss_C == 3) && lbl_6_bss_D != 9 && lbl_6_bss_D != 0xA
     && lbl_6_bss_D != 0xB && lbl_6_bss_D != 0xC && lbl_6_bss_D != 0x1B && lbl_6_bss_D != 8
     && lbl_6_bss_D != 0x1A && lbl_6_bss_D != 0x18)
    {
        if (lbl_6_bss_20 == 16)
            offsetX = 4.0f;
        else
            offsetX = 0.0f;
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 214.0f + offsetX;
            sprite->y = 24.0f;
            sprite->textAlign = 0;
            sprite->unk90 = 0.5681818f;
            sprite->unk94 = 0.5f;
            sprite->unk98 = 0.4318182f + sprite->unk90;
            sprite->unk9C = 0.25f + sprite->unk94;
            sprite->scaleX = 0.4318182f;
            sprite->scaleY = 0.25f;
            sprite->depth = 0.1f;
            sprite->bmpId = 0x807;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 197.0f + offsetX;
            sprite->y = 43.0f;
            sprite->textAlign = 0;
            sprite->unk94 = 0.5f;
            if (lbl_6_bss_A80[0].unk3 != 0)
                sprite->unk90 = 0.8f;
            else
                sprite->unk90 = 0.0f;
            sprite->unk98 = 0.2f + sprite->unk90;
            sprite->unk9C = 0.25f + sprite->unk94;
            sprite->scaleX = 0.2f;
            sprite->scaleY = 0.25f;
            sprite->depth = 0.1f;
            sprite->bmpId = 0x80F;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 241.0f + offsetX;
            sprite->y = 43.0f;
            sprite->textAlign = 0;
            sprite->unk94 = 0.25f;
            if (lbl_6_bss_A80[1].unk3 != 0)
                sprite->unk90 = 0.8f;
            else
                sprite->unk90 = 0.2f;
            sprite->unk98 = 0.2f + sprite->unk90;
            sprite->unk9C = 0.25f + sprite->unk94;
            sprite->scaleX = 0.2f;
            sprite->scaleY = 0.25f;
            sprite->depth = 0.1f;
            sprite->bmpId = 0x80F;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 225.0f + offsetX;
            sprite->y = 63.0f;
            sprite->textAlign = 0;
            sprite->unk90 = 0.6666667f;
            sprite->unk94 = 0.5f;
            sprite->unk98 = 0.16666667f + sprite->unk90;
            sprite->unk9C = 0.5f + sprite->unk94;
            sprite->scaleX = 0.16666667f;
            sprite->scaleY = 0.5f;
            sprite->depth = 0.1f;
            sprite->bmpId = 0x80E;
        }
        for (j = 0; j < 2; j++)
        {
            if (lbl_6_bss_A80[j].unk6 > 59)
            {
                debug_textdraw_set_pos((j * 44 + 198) / 12, 4);
                debug_textdraw_vsprintf_buf_1("%d", lbl_6_bss_A80[j].unk6);
                continue;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                i = lbl_6_bss_A80[j].unk6 % 10;
                u = i % 6 * 14;
                v = i / 6 * 16;
                sprite->type = 1;
                if (lbl_6_bss_A80[j].unk6 >= 10)
                {
                    if (j == 0)
                        sprite->x = 210.0f + offsetX;
                    else
                        sprite->x = 254.0f + offsetX;
                }
                else if (j == 0)
                    sprite->x = 204.0f + offsetX;
                else
                    sprite->x = 248.0f + offsetX;
                sprite->y = 62.0f;
                sprite->textAlign = 0;
                sprite->unk90 = u / 84.0f;
                sprite->unk94 = v / 32.0f;
                sprite->unk98 = 0.16666667f + sprite->unk90;
                sprite->unk9C = 0.5f + sprite->unk94;
                sprite->scaleX = 0.16666667f;
                sprite->scaleY = 0.5f;
                sprite->depth = 0.1f;
                sprite->bmpId = 0x80E;
            }
            if (lbl_6_bss_A80[j].unk6 >= 10)
            {
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    u = lbl_6_bss_A80[j].unk6 / 10 % 6 * 14;
                    sprite->type = 1;
                    if (j == 0)
                        sprite->x = 198.0f + offsetX;
                    else
                        sprite->x = 242.0f;
                    sprite->y = 62.0f;
                    sprite->textAlign = 0;
                    sprite->unk90 = u / 84.0f;
                    sprite->unk94 = 0.0f;
                    sprite->unk98 = 0.16666667f + sprite->unk90;
                    sprite->unk9C = 0.5f + sprite->unk94;
                    sprite->scaleX = 0.16666667f;
                    sprite->scaleY = 0.5f;
                    sprite->depth = 0.1f;
                    sprite->bmpId = 0x80E;
                }
            }
        }
    }

    /* the rack: the balls still on the table */
    if (STATE_IN(0x14, 0x16) || STATE_IN(0xE, 0x12) || lbl_6_bss_D == 0x17)
    {
        if (lbl_6_bss_C == 1 || lbl_6_bss_C == 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = 81.0f;
                sprite->y = 35.0f;
                sprite->textAlign = 0;
                sprite->flags |= 0x01000000;
                sprite->widescreenArg = 56.0f + sprite->x;
                sprite->bmpId = 0x805;
                sprite->depth = 0.102f;
            }
            for (j = 0; j < 2; j++)
            {
                for (i = 1; i < lbl_6_bss_20 - 1; i++)
                {
                    if (lbl_6_bss_EF10[i].flags != 1 && j == 1)
                        continue;
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    u = (i - 1) & 3;
                    row = (i - 1) >> 2;
                    sprite->type = 1;
                    sprite->x = u * 24 + 87;
                    sprite->y = row * 26 + 25;
                    sprite->flags |= 0x01000000;
                    sprite->widescreenArg = 135;
                    if (lbl_6_bss_EF10[i].flags == 1 && j == 1)
                    {
                        u = 4;
                        row = 1;
                        sprite->opacity = 0.5f;
                    }
                    else
                    {
                        u = (i - 1) % 5;
                        row = (i - 1) / 5;
                        if (lbl_6_bss_EF10[i].flags == 1)
                            sprite->opacity = 0.4f;
                        else if (lbl_6_bss_EF10[i].pocketed != 0 && (frame_counter & 0xF) < 7)
                            sprite->opacity = 0.0f;
                    }
                    sprite->unk90 = 0.2f * u;
                    sprite->unk94 = 0.5f * row;
                    sprite->unk98 = 0.2f + sprite->unk90;
                    sprite->unk9C = 0.5f + sprite->unk94;
                    sprite->scaleX = 0.2f;
                    sprite->scaleY = 0.5f;
                    sprite->textAlign = 0;
                    sprite->bmpId = 0x801;
                    if (j == 0)
                        sprite->depth = 0.1f;
                    else
                        sprite->depth = 0.101f;
                }
            }
        }
        else
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = 81.0f;
                sprite->y = 29.0f;
                sprite->textAlign = 0;
                sprite->flags |= 0x01000000;
                sprite->widescreenArg = 60.0f + sprite->x;
                sprite->bmpId = 0x800;
                sprite->depth = 0.102f;
            }
            for (j = 0; j < 2; j++)
            {
                for (i = 1; i < lbl_6_bss_20; i++)
                {
                    if (lbl_6_bss_EF10[i].flags != 1 && j == 1)
                        continue;
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    sprite->bmpId = 0x810;
                    u = (i - 1) % 5;
                    row = (i - 1) / 5;
                    sprite->type = 1;
                    sprite->x = u * 21 + 99;
                    sprite->y = row * 21 + 32;
                    sprite->flags |= 0x01000000;
                    sprite->widescreenArg = 141;
                    sprite->unk90 = 0.2f * u;
                    sprite->unk94 = 0.33333334f * row;
                    sprite->unk98 = 0.2f + sprite->unk90;
                    sprite->unk9C = 0.33333334f + sprite->unk94;
                    sprite->scaleX = 0.16666667f;
                    sprite->scaleY = 0.2777778f;
                    if (lbl_6_bss_EF10[i].flags == 1 && j == 1)
                    {
                        u = 4;
                        row = 1;
                        sprite->opacity = 0.5f;
                        sprite->bmpId = 0x801;
                        sprite->unk90 = 0.2f * u;
                        sprite->unk94 = 0.5f * row;
                        sprite->unk98 = 0.2f + sprite->unk90;
                        sprite->unk9C = 0.5f + sprite->unk94;
                        sprite->scaleX = 0.16666667f;
                        sprite->scaleY = 0.41666666f;
                    }
                    else
                    {
                        u = (i - 1) % 5;
                        row = (i - 1) / 5;
                        if (lbl_6_bss_EF10[i].flags == 1)
                            sprite->opacity = 0.4f;
                        else if (lbl_6_bss_EF10[i].pocketed != 0 && (frame_counter & 0xF) < 7)
                            sprite->opacity = 0.0f;
                    }
                    sprite->textAlign = 4;
                    if (j == 0)
                        sprite->depth = 0.1f;
                    else
                        sprite->depth = 0.101f;
                }
            }
            /* 8-ball: solids / stripes panel, the current player's group pulses */
            if (lbl_6_bss_C == 3)
            {
                if (lbl_6_bss_2B == 1)
                {
                    alpha1 = 0.4f;
                    alpha2 = 0.4f;
                }
                else if (lbl_1_bss_176A != (s8)lbl_6_bss_2A)
                {
                    alpha1 = 0.4f;
                    alpha2 = 0.6f + 0.2f * math_sin(frame_counter << 11);
                }
                else
                {
                    alpha1 = 0.6f + 0.2f * math_sin(frame_counter << 11);
                    alpha2 = 0.4f;
                }
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->type = 1;
                    sprite->x = 87.0f;
                    sprite->y = 21.0f;
                    sprite->textAlign = 0;
                    sprite->flags |= 0x01000000;
                    sprite->widescreenArg = 141;
                    sprite->unk94 = 0.0f;
                    sprite->unk9C = 0.33333334f;
                    sprite->scaleY = 0.33333334f;
                    sprite->depth = 0.15f;
                    sprite->opacity = alpha1;
                    if ((s8)lbl_6_bss_2A != 0)
                        sprite->bmpId = 0x813;
                    else
                        sprite->bmpId = 0x804;
                }
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->type = 1;
                    sprite->x = 87.0f;
                    sprite->y = 42.0f;
                    sprite->textAlign = 0;
                    sprite->flags |= 0x01000000;
                    sprite->widescreenArg = 141;
                    sprite->unk90 = 0.0f;
                    sprite->unk98 = 0.5f;
                    sprite->scaleX = 0.5f;
                    sprite->unk94 = 0.33333334f;
                    sprite->unk9C = 0.6666667f;
                    sprite->scaleY = 0.33333334f;
                    sprite->depth = 0.15f;
                    sprite->opacity = alpha1;
                    if ((s8)lbl_6_bss_2A != 0)
                        sprite->bmpId = 0x813;
                    else
                        sprite->bmpId = 0x804;
                }
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->type = 1;
                    sprite->x = 143.0f;
                    sprite->y = 42.0f;
                    sprite->textAlign = 0;
                    sprite->flags |= 0x01000000;
                    sprite->widescreenArg = 141;
                    sprite->unk90 = 0.5f;
                    sprite->unk98 = 1.0f;
                    sprite->scaleX = 0.5f;
                    sprite->unk94 = 0.33333334f;
                    sprite->unk9C = 0.6666667f;
                    sprite->scaleY = 0.33333334f;
                    sprite->depth = 0.15f;
                    sprite->opacity = alpha2;
                    if ((s8)lbl_6_bss_2A != 0)
                        sprite->bmpId = 0x813;
                    else
                        sprite->bmpId = 0x804;
                }
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->type = 1;
                    sprite->x = 87.0f;
                    sprite->y = 63.0f;
                    sprite->flags |= 0x01000000;
                    sprite->widescreenArg = 141;
                    sprite->textAlign = 0;
                    sprite->unk94 = 0.6666667f;
                    sprite->unk9C = 1.0f;
                    sprite->scaleY = 0.33333334f;
                    sprite->depth = 0.15f;
                    sprite->opacity = alpha2;
                    if ((s8)lbl_6_bss_2A != 0)
                        sprite->bmpId = 0x813;
                    else
                        sprite->bmpId = 0x804;
                }
            }
        }
    }

    /* the next ball to hit and the current player's marker */
    if (lbl_6_bss_D != 0xD && lbl_6_bss_D != 9 && lbl_6_bss_D != 0xA && lbl_6_bss_D != 0xB && lbl_6_bss_D != 0xC
     && lbl_6_bss_D != 0x1B && lbl_6_bss_D != 8 && lbl_6_bss_D != 0x18 && lbl_6_bss_D != 0x19 && lbl_6_bss_D != 0x1A)
    {
        for (i = 1; i < lbl_6_bss_20; i++)
        {
            if (lbl_6_bss_EF10[i].flags == 1)
                break;
        }
        if (lbl_6_bss_C == 3 && lbl_6_bss_2B != 1)
        {
            if (lbl_1_bss_176A == (s8)lbl_6_bss_2A)
            {
                start = 1;
                end = 8;
            }
            else
            {
                start = 9;
                end = 16;
            }
            for (i = start; i < end; i++)
            {
                if (lbl_6_bss_EF10[i].flags == 1)
                    break;
            }
            if (i == end)
                i = 8;
            else
                i = -i;
        }
        if (i < lbl_6_bss_20)
        {
            if (lbl_6_bss_2B != 1)
            {
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->type = 1;
                    sprite->x = 26.0f;
                    sprite->y = 29.0f;
                    sprite->textAlign = 0;
                    sprite->flags |= 0x01000000;
                    sprite->widescreenArg = 20.0f + sprite->x;
                    sprite->depth = 0.101f;
                    if (i >= 0)
                    {
                        u = (i - 1) % 5;
                        row = (i - 1) / 5;
                        sprite->unk90 = 0.2f * u;
                        sprite->unk94 = 0.33333334f * row;
                        sprite->unk98 = 0.2f + sprite->unk90;
                        sprite->unk9C = 0.33333334f + sprite->unk94;
                        sprite->scaleX = 0.2f;
                        sprite->scaleY = 0.33333334f;
                        sprite->bmpId = 0x809;
                    }
                    else
                    {
                        if (-i < 8)
                        {
                            sprite->unk90 = 0.0f;
                            sprite->unk94 = 0.0f;
                        }
                        else
                        {
                            sprite->unk90 = 0.5f;
                            sprite->unk94 = 0.0f;
                        }
                        sprite->unk98 = 0.5f + sprite->unk90;
                        sprite->scaleX = 0.5f;
                        sprite->bmpId = 0x811;
                    }
                }
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = 21.0f;
                sprite->y = 61.0f;
                sprite->textAlign = 0;
                if (lbl_6_bss_C == 3 && (lbl_6_bss_2B != 0 || lbl_6_bss_F5D0[lbl_1_bss_176A] != 1))
                {
                    if (lbl_6_bss_2B != 0)
                        sprite->unk94 = 0.6666667f;
                    else if (lbl_1_bss_176A == (s8)lbl_6_bss_2A)
                        sprite->unk94 = 0.33333334f;
                    sprite->x -= 3.0f;
                    sprite->unk9C = 0.33333334f + sprite->unk94;
                    sprite->scaleY = 0.33333334f;
                    sprite->bmpId = 0x812;
                }
                else
                {
                    sprite->unk94 = 0.25f;
                    sprite->unk98 = 0.59090906f;
                    sprite->unk9C = 0.25f + sprite->unk94;
                    sprite->scaleX = 0.59090906f;
                    sprite->scaleY = 0.25f;
                    sprite->bmpId = 0x807;
                }
            }
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 32.0f;
            sprite->y = 22.0f;
            sprite->textAlign = 0;
            switch (lbl_1_bss_176A)
            {
            default:
            case 0:
                sprite->unk94 = 0.5f;
                break;
            case 1:
                if (swapCpu)
                    sprite->unk94 = 0.75f;
                else
                    sprite->unk94 = 0.25f;
                break;
            case 2:
                if (swapCpu)
                    sprite->unk94 = 0.25f;
                else
                    sprite->unk94 = 0.75f;
                break;
            case 3:
                sprite->unk94 = 0.0f;
                break;
            }
            if (lbl_6_bss_A80[lbl_1_bss_176A].unk3 != 0)
            {
                sprite->unk90 = 0.8f;
                sprite->scaleX = 0.2f;
            }
            else
            {
                switch (lbl_6_bss_A80[lbl_1_bss_176A].unk1)
                {
                default:
                case 0:
                    sprite->unk90 = 0.0f;
                    break;
                case 1:
                    sprite->unk90 = 0.2f;
                    break;
                case 2:
                    sprite->unk90 = 0.4f;
                    break;
                case 3:
                    sprite->unk90 = 0.6f;
                    break;
                }
                sprite->unk98 = 0.2f + sprite->unk90;
                sprite->scaleX = 0.2f;
            }
            sprite->unk9C = 0.25f + sprite->unk94;
            sprite->scaleY = 0.25f;
            sprite->bmpId = 0x80F;
        }
    }

    /* the shot power gauge */
    if (lbl_6_bss_D == 0x14 || lbl_6_bss_D == 0x12)
    {
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 284.0f;
            sprite->y = 19.0f;
            sprite->textAlign = 0;
            sprite->flags |= 0x01000000;
            sprite->widescreenArg = 36.0f + sprite->x;
            sprite->bmpId = 0x806;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 382.0f;
            sprite->y = 43.0f;
            sprite->textAlign = 0;
            sprite->bmpId = 0x80D;
            sprite->depth = 0.102f;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 388.0f;
            sprite->y = 49.0f;
            sprite->textAlign = 0;
            if (lbl_6_bss_5C != 0)
                sprite->bmpId = 0x80B;
            else
                sprite->bmpId = 0x80C;
            /* (tests the new sprite's own scaleX, not the power) */
            if (sprite->scaleX > 1.0f)
                sprite->unk98 = sprite->scaleX = 1.0f;
            else
                sprite->unk98 = sprite->scaleX = lbl_6_bss_4C;
            sprite->depth = 0.101f;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 564.0f;
            sprite->y = 23.0f;
            sprite->textAlign = 0;
            sprite->unk90 = 0.0f;
            sprite->unk94 = 0.75f;
            sprite->unk98 = 0.5681818f + sprite->unk90;
            sprite->unk9C = 0.25f + sprite->unk94;
            sprite->scaleX = 0.5681818f;
            sprite->scaleY = 0.25f;
            if (lbl_6_bss_5C != 0)
            {
                sprite->mulR = 0xF0;
                sprite->mulG = 0x84;
                sprite->mulB = 0x22;
            }
            else
            {
                sprite->mulR = 0xF0;
                sprite->mulG = 0xE4;
                sprite->mulB = 0x7C;
            }
            sprite->bmpId = 0x807;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->y = 23.0f;
            sprite->textAlign = 0;
            sprite->unk90 = 0.0f;
            if (lbl_6_bss_5C != 0)
            {
                sprite->x = 510.0f;
                sprite->unk94 = 0.5f;
                sprite->unk98 = 0.5681818f + sprite->unk90;
                sprite->scaleX = 0.5681818f;
                sprite->mulR = 0xF0;
                sprite->mulG = 0x84;
                sprite->mulB = 0x22;
            }
            else
            {
                sprite->x = 485.0f;
                sprite->unk94 = 0.0f;
                sprite->unk98 = 0.8636364f + sprite->unk90;
                sprite->scaleX = 0.8636364f;
                sprite->mulR = 0xF0;
                sprite->mulG = 0xE4;
                sprite->mulB = 0x7C;
            }
            sprite->unk9C = 0.25f + sprite->unk94;
            sprite->scaleY = 0.25f;
            sprite->bmpId = 0x807;
        }
        frac = lbl_6_bss_4C;
        if (frac > 1.0f)
            frac = 1.0f;
        for (i = 0; i < (int)(15.0f * frac); i++)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = i * 14 + 398;
                sprite->y = 54.0f;
                sprite->textAlign = 4;
                sprite->bmpId = 0x80A;
            }
        }
        frac = 15.0f * frac - (int)(15.0f * frac);
        if (frac >= 0.1f)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = i * 14 + 398;
                sprite->y = 54.0f;
                sprite->scaleX = frac;
                sprite->scaleY = frac;
                sprite->textAlign = 4;
                sprite->bmpId = 0x80A;
            }
        }
    }

    /* two-player break: both players' power gauges (per player) */
    if (lbl_6_bss_D == 9)
    {
        for (j = 0; j < 2; j++)
        {
            if ((s8)lbl_6_bss_EF10[j].unk1 != 0)
                continue;
            if (j == 0)
            {
                u = 8;
                gauge = lbl_6_bss_4C;
            }
            else
            {
                u = 324;
                gauge = lbl_6_bss_50;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = u;
                sprite->y = 19.0f;
                sprite->textAlign = 0;
                sprite->flags |= 0x01000000;
                sprite->widescreenArg = 36.0f + sprite->x;
                sprite->bmpId = 0x806;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = u + 76;
                sprite->y = 43.0f;
                sprite->textAlign = 0;
                sprite->bmpId = 0x80D;
                sprite->depth = 0.102f;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = u + 82;
                sprite->y = 49.0f;
                sprite->textAlign = 0;
                sprite->bmpId = 0x80C;
                sprite->scaleX = gauge;
                sprite->unk98 = gauge;
                sprite->depth = 0.101f;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = u + 258;
                sprite->y = 23.0f;
                sprite->textAlign = 0;
                sprite->unk90 = 0.0f;
                sprite->unk94 = 0.75f;
                sprite->unk98 = 0.5681818f + sprite->unk90;
                sprite->unk9C = 0.25f + sprite->unk94;
                sprite->scaleX = 0.5681818f;
                sprite->scaleY = 0.25f;
                sprite->mulR = 0xF0;
                sprite->mulG = 0xE4;
                sprite->mulB = 0x7C;
                sprite->bmpId = 0x807;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->y = 23.0f;
                sprite->textAlign = 0;
                sprite->unk90 = 0.0f;
                sprite->x = u + 179;
                sprite->unk94 = 0.0f;
                sprite->unk98 = 0.8636364f + sprite->unk90;
                sprite->scaleX = 0.8636364f;
                sprite->unk9C = 0.25f + sprite->unk94;
                sprite->scaleY = 0.25f;
                sprite->mulR = 0xF0;
                sprite->mulG = 0xE4;
                sprite->mulB = 0x7C;
                sprite->bmpId = 0x807;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = u + 76;
                sprite->y = 23.0f;
                sprite->textAlign = 0;
                if (lbl_6_bss_A80[j].unk3 != 0)
                {
                    sprite->unk90 = 0.8f;
                    sprite->unk94 = 0.25f;
                }
                else
                {
                    sprite->unk90 = 0.2f * j;
                    sprite->unk94 = 16.0f * (2 - j) / 64.0f;
                }
                sprite->unk98 = 0.2f + sprite->unk90;
                sprite->scaleX = 0.2f;
                sprite->unk9C = 0.25f + sprite->unk94;
                sprite->scaleY = 0.25f;
                sprite->bmpId = 0x80F;
            }
            for (i = 0; i < (int)(15.0f * gauge); i++)
            {
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->type = 1;
                    sprite->x = u + 92 + i * 14;
                    sprite->y = 54.0f;
                    sprite->textAlign = 4;
                    sprite->bmpId = 0x80A;
                }
            }
            frac = 15.0f * gauge - (int)(15.0f * gauge);
            if (frac >= 0.1f)
            {
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->type = 1;
                    sprite->x = u + 92 + i * 14;
                    sprite->y = 54.0f;
                    sprite->scaleX = frac;
                    sprite->scaleY = frac;
                    sprite->textAlign = 4;
                    sprite->bmpId = 0x80A;
                }
            }
        }
    }

    if (lbl_6_bss_7F == 4)
        lbl_6_bss_108B4 = 392.0f;
    else
        lbl_6_bss_108B4 = 408.0f;
    if (lbl_6_bss_C == 1)
        lbl_6_bss_108B4 -= 32.0f;

    /* debug: the safe-area frame */
    if (lbl_6_bss_108B1 != 0)
    {
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 0.0f;
            sprite->y = 0.0f;
            sprite->scaleX = 80.0f;
            sprite->scaleY = 5.0f;
            sprite->textAlign = 0;
            sprite->opacity = 0.5f;
            sprite->bmpId = 0x4B;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 0.0f;
            sprite->y = 480.0f;
            sprite->scaleX = 80.0f;
            sprite->scaleY = 5.0f;
            sprite->textAlign = 2;
            sprite->opacity = 0.5f;
            sprite->bmpId = 0x4B;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 0.0f;
            sprite->y = 0.0f;
            sprite->scaleX = 1.0f;
            sprite->scaleY = 60.0f;
            sprite->textAlign = 0;
            sprite->opacity = 0.5f;
            sprite->bmpId = 0x4B;
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 640.0f;
            sprite->y = 0.0f;
            sprite->scaleX = 1.0f;
            sprite->scaleY = 60.0f;
            sprite->textAlign = 6;
            sprite->opacity = 0.5f;
            sprite->bmpId = 0x4B;
        }
    }

    /* rotation / JPN 9-ball: per-player score panels (per player) */
    if ((lbl_6_bss_C == 2 || lbl_6_bss_C == 1)
     && (STATE_IN(0x14, 0x16) || STATE_IN(0xE, 0x12)
         || (lbl_6_bss_D == 0x1A && lbl_6_bss_C == 1 && lbl_6_bss_14 == (s8)lbl_6_bss_15)))
    {
        if (lbl_6_bss_C == 2)
            count = 2;
        else
            count = 4;
        if (lbl_6_bss_D == 0x1A)
            panelY = 144.0f;
        else
            panelY = 424.0f;
        for (j = 0; j < count; j++)
        {
            sprite = create_sprite();
            if (lbl_6_bss_C == 2)
                score = lbl_6_bss_A80[j].unk5;
            else
                score = lbl_6_bss_A80[j].unk6;
            if (score > 99)
                score = 99;
            if (sprite == NULL)
                continue;
            sprite->type = 1;
            if (count == 2)
                x = j * 244 + 140;
            else if (lbl_6_bss_D == 0x1A)
                x = j * 96 + 232;
            else
                x = j * 136 + 58;
            sprite->x = x;
            sprite->y = panelY;
            sprite->textAlign = 0;
            sprite->flags |= 0x01000000;
            sprite->widescreenArg = x + 24;
            sprite->scaleX = 0.375f;
            sprite->scaleY = 0.25f;
            sprite->depth = 0.1f;
            i = (lbl_6_bss_A80[0].unk5 - lbl_6_bss_A80[1].unk5) / 8;
            if (lbl_1_bss_176A == j)
            {
                if (i > 3)
                    i = 3;
                else if (i < 0)
                    i = 0;
                sprite->bmpId = winFaces[lbl_6_bss_A80[j].unk2][i];
            }
            else
            {
                i = -i;
                if (i > 3)
                    i = 3;
                else if (i < 0)
                    i = 0;
                sprite->bmpId = loseFaces[lbl_6_bss_A80[j].unk2][i];
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                sprite->x = x + 12;
                sprite->y = panelY - 16.0f;
                sprite->textAlign = 0;
                sprite->scaleX = 0.2f;
                sprite->scaleY = 0.25f;
                sprite->depth = 0.1f;
                if (lbl_6_bss_A80[j].unk3 != 0)
                    sprite->unk90 = 0.8f;
                else
                    sprite->unk90 = 0.2f * lbl_6_bss_A80[j].unk1;
                switch (j)
                {
                default:
                case 0:
                    sprite->unk94 = 0.5f;
                    break;
                case 1:
                    if (swapCpu)
                        sprite->unk94 = 0.75f;
                    else
                        sprite->unk94 = 0.25f;
                    break;
                case 2:
                    if (swapCpu)
                        sprite->unk94 = 0.25f;
                    else
                        sprite->unk94 = 0.75f;
                    break;
                case 3:
                    sprite->unk94 = 0.0f;
                    break;
                }
                sprite->unk98 = 0.2f + sprite->unk90;
                sprite->unk9C = 0.25f + sprite->unk94;
                sprite->bmpId = 0x80F;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                int digit;

                sprite->type = 1;
                if (lbl_6_bss_D == 0x1A)
                {
                    sprite->x = x;
                    sprite->y = 32.0f + (4.0f + panelY);
                }
                else
                {
                    sprite->x = x + 54;
                    sprite->y = 4.0f + panelY;
                }
                sprite->textAlign = 0;
                digit = score / 10;
                sprite->unk90 = 0.2f * (digit % 5);
                sprite->unk94 = 0.5f * (digit / 5);
                sprite->scaleX = 0.2f;
                sprite->scaleY = 0.5f;
                sprite->depth = 0.1f;
                sprite->unk98 = 0.2f + sprite->unk90;
                sprite->unk9C = 0.5f + sprite->unk94 - 0.008928572f;
                sprite->bmpId = 0x803;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                int digit;

                sprite->type = 1;
                if (lbl_6_bss_D == 0x1A)
                {
                    sprite->x = x + 20;
                    sprite->y = 32.0f + (4.0f + panelY);
                }
                else
                {
                    sprite->x = x + 74;
                    sprite->y = 4.0f + panelY;
                }
                sprite->textAlign = 0;
                digit = score % 10;
                sprite->unk90 = 0.2f * (digit % 5);
                sprite->unk94 = 0.5f * (digit / 5);
                sprite->scaleX = 0.2f;
                sprite->scaleY = 0.5f;
                sprite->depth = 0.11f;
                sprite->unk98 = 0.2f + sprite->unk90;
                sprite->unk9C = 0.5f + sprite->unk94 - 0.008928572f;
                sprite->bmpId = 0x803;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->type = 1;
                if (lbl_6_bss_D == 0x1A)
                {
                    sprite->x = x + 36;
                    sprite->y = 32.0f + (15.0f + panelY);
                }
                else
                {
                    sprite->x = x + 90;
                    sprite->y = 15.0f + panelY;
                }
                sprite->textAlign = 0;
                sprite->depth = 0.1f;
                sprite->bmpId = 0x802;
            }
        }
    }

    fn_6_244EC();
}
