/* fragment of billiards_3.c, see the TU: fn_6_244EC, fn_6_29BE4, fn_6_29DC8, fn_6_2A274,
 * fn_6_2A670, fn_6_2A68C (0x244EC-0x2A880) */

void fn_6_2A880(int idx, int arg1);
void fn_1_B2250(void);
void fn_1_B2270(void);
float fn_1_B2290(int index);
void textdraw_printf_and_fit_to_width(float width, char *format, ...);
void textdraw_reset(void);
void textdraw_set_font(int fontId);
void textdraw_set_mul_color(u32 color);
void textdraw_set_alignment(s8 alignment);
void textdraw_set_flags(u32 flags);
void textdraw_set_spacing(float x, float y);
void textdraw_set_scale(float x, float y);
void textdraw_set_pos(float x, float y);
float textdraw_get_pixel_width_of_string(char *str);
extern s8 lbl_1_bss_87FE0;  /* bg_guest.c: the hanging lamp's matrix is valid this frame */
extern Mtx lbl_1_bss_87FE4;  /* bg_guest.c: view of the hanging lamp */
extern s32 locale;
extern u32 lbl_1_data_2E490[];  /* ball.c: player colours */
s8 fn_6_12C10(s8 ball, s8 player);
void textdraw_print(char *str);
void textdraw_printf(char *fmt, ...);
void textdraw_put_char(char chr);

/* Text HUD: FOUL / REPLAY / free drop / pocketed-ball list / special shot names, the set
 * result scores and statistics table, the break result, the match title, the shot
 * announcements, the per-shot statistics panel, CALL SHOT, 9BALL BREAK, the endless-mode total
 * result screen with the player's level, PRESS A BUTTON; then the rule texts (fn_6_2A274). */
void fn_6_244EC(void)
{
    struct Sprite *sprite;
    float x;
    int y2;
    int j2;
    int col2;
    int i;
    int j;
    int y;
    s16 yOff;
    int col;
    int row;
    int t;
    int b;
    int ratio;
    int level;
    u16 c;
    s8 align;

    if (lbl_6_bss_D == 0x17)
    {
        textdraw_reset();
        textdraw_set_font(9);
        textdraw_set_mul_color(0xFFFF00);
        textdraw_set_pos(176.0f, 300.0f);
        textdraw_print("FOUL");
    }
    if (lbl_6_bss_D == 0x18 && (frame_counter & 0x1F) < 0x10)
    {
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->x = 608.0f;
            sprite->y = 32.0f;
            sprite->textAlign = 6;
            sprite->fontId = 9;
            sprite->scaleX = 0.4f;
            sprite->scaleY = 0.4f;
            sprite->mulR = 0;
            sprite->mulG = 0xFF;
            sprite->mulB = 0xFF;
            sprintf(sprite->text, "REPLAY");
        }
    }
    if (lbl_6_bss_D == 0xE)
    {
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->x = 320.0f;
            sprite->y = 448.0f;
            if (lbl_6_bss_C == 1 || lbl_6_bss_C == 2)
                sprite->y -= 32.0f;
            sprite->textAlign = 5;
            sprite->fontId = 9;
            sprite->scaleX = 0.5f;
            sprite->scaleY = 0.5f;
            sprite->mulR = 0x40;
            sprite->mulG = 0xFF;
            sprite->mulB = 0x80;
            if (lbl_6_bss_A80[lbl_1_bss_176A].unk3 != 0)
                sprintf(sprite->text, "COM FREE DROP");
            else
                sprintf(sprite->text, "%dP FREE DROP", lbl_6_bss_A80[lbl_1_bss_176A].unk1 + 1);
        }
    }

    /* FOUL after the shot */
    if (lbl_6_bss_D == 0x15
     && (lbl_6_bss_EF10[0].flags != 1
         || (lbl_6_bss_C != 3 && lbl_6_bss_11 != lbl_6_bss_5D && lbl_6_bss_11 != 0)
         || (lbl_6_bss_C == 3 && lbl_6_bss_11 > 0 && lbl_6_bss_2B == 0 && lbl_6_bss_F5D0[lbl_1_bss_176A] == 0
             && fn_6_12C10(lbl_6_bss_11, lbl_1_bss_176A) == 0)))
    {
        lbl_6_bss_19 = 0;
        lbl_6_bss_1A = 0;
        if ((frame_counter & 0x1F) < 15)
        {
            textdraw_reset();
            textdraw_set_font(9);
            textdraw_set_mul_color(0xFF8080);
            textdraw_set_scale(0.5f, 0.5f);
            if (lbl_6_bss_C == 1 || lbl_6_bss_C == 2)
                textdraw_set_pos(460.0f, 384.0f);
            else
                textdraw_set_pos(460.0f, 416.0f);
            textdraw_print("FOUL");
        }
    }

    /* the balls pocketed by the shot ("POCKET" + ball icon, per ball) and the special shot */
    if (lbl_6_bss_D == 0x15 || lbl_6_bss_D == 0x16)
    {
        if (lbl_6_bss_D == 0x15 && lbl_6_bss_30 == 0)
        {
            for (i = 0; i < lbl_6_bss_20; i++)
            {
                lbl_6_bss_108B8[i].unk0 = 0;
                lbl_6_bss_108B8[i].unk1 = 0;
                lbl_6_bss_108B8[i].unk2 = 0;
            }
        }
        for (i = 1; i < lbl_6_bss_20; i++)
        {
            if (lbl_6_bss_108B8[i].unk0 != 0)
            {
                lbl_6_bss_108B8[i].unk2++;
                if (lbl_6_bss_108B8[i].unk2 > 150)
                    lbl_6_bss_108B8[i].unk0 = 0;
            }
            else if (lbl_6_bss_EF10[i].flags < 0)
            {
                lbl_6_bss_108B8[i].unk0 = 1;
                lbl_6_bss_108B8[i].unk2 = 0;
                y = 0;
                for (j = 1; j < lbl_6_bss_20; j++)
                {
                    if (i != j && lbl_6_bss_108B8[j].unk0 != 0 && lbl_6_bss_108B8[j].unk1 >= y)
                        y = lbl_6_bss_108B8[j].unk1 + 1;
                }
                lbl_6_bss_108B8[i].unk1 = y;
            }
            if (lbl_6_bss_108B8[i].unk0 != 0)
            {
                textdraw_reset();
                textdraw_set_font(9);
                textdraw_set_mul_color(0xFFFF00);
                textdraw_set_scale(0.5f, 0.5f);
                y = 384 - lbl_6_bss_108B8[i].unk1 * 40;
                textdraw_set_pos(88.0f, y);
                textdraw_print("POCKET");
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    col2 = (i - 1) % 5;
                    row = (i - 1) / 5;
                    sprite->type = 1;
                    sprite->x = 32.0f;
                    sprite->y = y - 5;
                    sprite->textAlign = 0;
                    sprite->flags |= 0x01000000;
                    sprite->widescreenArg = 20.0f + sprite->x;
                    sprite->unk90 = 0.2f * col2;
                    sprite->unk94 = 0.33333334f * row;
                    sprite->unk98 = 0.2f + sprite->unk90;
                    sprite->unk9C = 0.33333334f + sprite->unk94;
                    sprite->scaleX = 0.2f;
                    sprite->scaleY = 0.33333334f;
                    sprite->depth = 0.101f;
                    sprite->bmpId = 0x809;
                }
            }
        }
        if ((s8)lbl_6_bss_19 != 0 && (frame_counter & 0xF) < 8)
        {
            lbl_6_bss_1A++;
            if (lbl_6_bss_1A > 180)
                lbl_6_bss_19 = 0;
            else
            {
                j = 144;
                for (i = 1; i <= 4; i *= 2)
                {
                    if (!(i & (s8)lbl_6_bss_19))
                        continue;
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    if (modeCtrl.wideMode)
                        sprite->x = 592.0f;
                    else
                        sprite->x = 616.0f;
                    sprite->y = j;
                    j += 16;
                    sprite->textAlign = 6;
                    sprite->fontId = 4;
                    sprite->flags = 0x80000000;
                    sprite->mulR = 0xC0;
                    sprite->mulG = 0xAF;
                    sprite->mulB = 0xFF;
                    switch (i)
                    {
                    case 1:
                        sprintf(sprite->text, "COMBINATION SHOT");
                        break;
                    case 2:
                        sprintf(sprite->text, "CANNON SHOT");
                        break;
                    case 4:
                        sprintf(sprite->text, "KISS SHOT");
                        break;
                    }
                }
            }
        }
    }

    /* the 9-ball / 8-ball dropped on the break */
    if (lbl_6_bss_D == 0x19 && ((u8)lbl_6_bss_C <= 1 || lbl_6_bss_C == 3))
    {
        textdraw_reset();
        textdraw_set_font(9);
        textdraw_set_mul_color(0xFFFF00);
        textdraw_set_scale(0.5f, 0.5f);
        textdraw_set_pos(284.0f, 384.0f);
        textdraw_print("POCKET");
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->type = 1;
            sprite->x = 212.0f;
            sprite->y = 379.0f;
            sprite->textAlign = 0;
            sprite->flags |= 0x01000000;
            sprite->widescreenArg = 20.0f + sprite->x;
            if (lbl_6_bss_C == 3)
                sprite->unk90 = 0.4f;
            else
                sprite->unk90 = 0.6f;
            sprite->unk94 = 0.33333334f;
            sprite->unk98 = 0.2f + sprite->unk90;
            sprite->unk9C = 0.33333334f + sprite->unk94;
            sprite->scaleX = 0.2f;
            sprite->scaleY = 0.33333334f;
            sprite->depth = 0.101f;
            sprite->bmpId = 0x809;
        }
    }

    /* set result: names and set counts */
    if (lbl_6_bss_D == 0x1A && (lbl_6_bss_C == 0 || lbl_6_bss_C == 2 || lbl_6_bss_C == 3))
    {
        if (lbl_6_bss_A80[0].unk6 < lbl_6_bss_14 / 2 + 1 && lbl_6_bss_A80[1].unk6 < lbl_6_bss_14 / 2 + 1)
            yOff = 0;
        else
            yOff = -80;
        textdraw_reset();
        textdraw_set_font(9);
        textdraw_set_mul_color(lbl_1_data_2E490[0]);
        textdraw_set_scale(0.5f, 0.5f);
        if (lbl_6_bss_A80[0].unk3 != 0)
        {
            textdraw_set_pos(146.0f, yOff + 144);
            textdraw_print("COM");
        }
        else
        {
            textdraw_set_pos(164.0f, yOff + 144);
            textdraw_print("1P");
        }
        textdraw_set_mul_color(lbl_1_data_2E490[1]);
        if (lbl_6_bss_A80[1].unk3 != 0)
        {
            textdraw_set_pos(386.0f, yOff + 144);
            textdraw_print("COM");
        }
        else
        {
            textdraw_set_pos(404.0f, yOff + 144);
            textdraw_print("2P");
        }
        textdraw_reset();
        textdraw_set_font(9);
        if ((s8)lbl_6_bss_61 != 0 || (frame_counter & 0x1F) < 0x10)
        {
            textdraw_set_mul_color(lbl_1_data_2E490[0]);
            if (lbl_6_bss_A80[0].unk6 > 9)
                textdraw_set_pos(128.0f, yOff + 240);
            else
                textdraw_set_pos(164.0f, yOff + 240);
            textdraw_printf("%d", lbl_6_bss_A80[0].unk6);
        }
        if ((s8)lbl_6_bss_61 != 1 || (frame_counter & 0x1F) < 0x10)
        {
            textdraw_set_mul_color(lbl_1_data_2E490[1]);
            if (lbl_6_bss_A80[1].unk6 > 9)
                textdraw_set_pos(368.0f, yOff + 240);
            else
                textdraw_set_pos(404.0f, yOff + 240);
            textdraw_printf("%d", lbl_6_bss_A80[1].unk6);
        }
        textdraw_reset();
        textdraw_set_font(9);
        textdraw_set_mul_color(0x80C0C0);
        textdraw_set_pos(284.0f, yOff + 240);
        textdraw_put_char(']');
    }

    /* set result: the match title, or the statistics table at the end of the match */
    if (lbl_6_bss_D == 0x1A)
    {
        if (((lbl_6_bss_C == 0 || lbl_6_bss_C == 2 || lbl_6_bss_C == 3)
             && (lbl_6_bss_A80[0].unk6 >= lbl_6_bss_14 / 2 + 1 || lbl_6_bss_A80[1].unk6 >= lbl_6_bss_14 / 2 + 1))
         || (lbl_6_bss_C == 1 && lbl_6_bss_14 == (s8)lbl_6_bss_15))
        {
            y2 = 240;
            if (lbl_6_bss_C == 1)
            {
                x = 212.0f;
                align = 7;
            }
            else
            {
                x = 320.0f;
                align = 4;
            }
            if (lbl_6_bss_C == 0)
            {
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = x;
                    sprite->y = y2;
                    sprite->textAlign = align;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->mulR = 0x80;
                    sprite->mulG = 0xFF;
                    sprite->mulB = 0xFF;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "Break Ace");
                }
                for (i = 0; i < lbl_6_bss_7F; i++)
                {
                    if (lbl_6_bss_C == 1)
                        col = i * 96 + 256;
                    else
                        col = i * 240 + 200;
                    sprite = create_sprite();
                    if (sprite != NULL)
                    {
                        sprite->x = col;
                        sprite->y = y2;
                        sprite->textAlign = 4;
                        sprite->fontId = 3;
                        sprite->scaleX = 0.625f;
                        sprite->scaleY = 0.625f;
                        sprite->flags |= 0x80200000;
                        sprintf(sprite->text, "%d/%d", lbl_6_bss_EBA0[lbl_6_bss_28][i].aces,
                                lbl_6_bss_EBA0[lbl_6_bss_28][i].breakAces);
                    }
                }
                y2 += 18;
            }
            if (lbl_6_bss_C == 0 || lbl_6_bss_C == 1)
            {
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = x;
                    sprite->y = y2;
                    sprite->textAlign = align;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->mulR = 0x80;
                    sprite->mulG = 0xFF;
                    sprite->mulB = 0xFF;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "Break & Run-out");
                }
                for (i = 0; i < lbl_6_bss_7F; i++)
                {
                    if (lbl_6_bss_C == 1)
                        col = i * 96 + 256;
                    else
                        col = i * 240 + 200;
                    sprite = create_sprite();
                    if (sprite != NULL)
                    {
                        sprite->x = col;
                        sprite->y = y2;
                        sprite->textAlign = 4;
                        sprite->fontId = 3;
                        sprite->scaleX = 0.625f;
                        sprite->scaleY = 0.625f;
                        sprite->flags |= 0x80200000;
                        sprintf(sprite->text, "%d", lbl_6_bss_EBA0[lbl_6_bss_28][i].runOuts);
                    }
                }
                y2 += 18;
            }
            if (lbl_6_bss_C == 1)
            {
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = x;
                    sprite->y = y2;
                    sprite->textAlign = align;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->mulR = 0x80;
                    sprite->mulG = 0xFF;
                    sprite->mulB = 0xFF;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "9-ball Break");
                }
                for (i = 0; i < lbl_6_bss_7F; i++)
                {
                    if (lbl_6_bss_C == 1)
                        col = i * 96 + 256;
                    else
                        col = i * 240 + 200;
                    sprite = create_sprite();
                    if (sprite != NULL)
                    {
                        sprite->x = col;
                        sprite->y = y2;
                        sprite->textAlign = 4;
                        sprite->fontId = 3;
                        sprite->scaleX = 0.625f;
                        sprite->scaleY = 0.625f;
                        sprite->flags |= 0x80200000;
                        sprintf(sprite->text, "%d", lbl_6_bss_EBA0[lbl_6_bss_28][i].twoDas);
                    }
                }
                y2 += 18;
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = x;
                sprite->y = y2;
                sprite->textAlign = align;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->mulR = 0x80;
                sprite->mulG = 0xFF;
                sprite->mulB = 0xFF;
                sprite->flags |= 0x80200000;
                sprintf(sprite->text, "Shot");
            }
            for (i = 0; i < lbl_6_bss_7F; i++)
            {
                if (lbl_6_bss_C == 1)
                    col = i * 96 + 256;
                else
                    col = i * 240 + 200;
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = col;
                    sprite->y = y2;
                    sprite->textAlign = 4;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "%d", lbl_6_bss_EBA0[lbl_6_bss_28][i].shots);
                }
            }
            y2 += 18;
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = x;
                sprite->y = y2;
                sprite->textAlign = align;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->mulR = 0x80;
                sprite->mulG = 0xFF;
                sprite->mulB = 0xFF;
                sprite->flags |= 0x80200000;
                sprintf(sprite->text, "Foul");
            }
            for (i = 0; i < lbl_6_bss_7F; i++)
            {
                if (lbl_6_bss_C == 1)
                    col = i * 96 + 256;
                else
                    col = i * 240 + 200;
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = col;
                    sprite->y = y2;
                    sprite->textAlign = 4;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "%d", lbl_6_bss_EBA0[lbl_6_bss_28][i].fouls);
                }
            }
            y2 += 18;
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = x;
                sprite->y = y2;
                sprite->textAlign = align;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->mulR = 0x80;
                sprite->mulG = 0xFF;
                sprite->mulB = 0xFF;
                sprite->flags |= 0x80200000;
                sprintf(sprite->text, "Combinations");
            }
            for (i = 0; i < lbl_6_bss_7F; i++)
            {
                if (lbl_6_bss_C == 1)
                    col = i * 96 + 256;
                else
                    col = i * 240 + 200;
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = col;
                    sprite->y = y2;
                    sprite->textAlign = 4;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "%d", lbl_6_bss_EBA0[lbl_6_bss_28][i].combos
                                                + lbl_6_bss_EBA0[lbl_6_bss_28][i].cannons
                                                + lbl_6_bss_EBA0[lbl_6_bss_28][i].kisses);
                }
            }
            y2 += 18;
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = x;
                sprite->y = y2;
                sprite->textAlign = align;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->mulR = 0x80;
                sprite->mulG = 0xFF;
                sprite->mulB = 0xFF;
                sprite->flags |= 0x80200000;
                sprintf(sprite->text, "Pocket Ratio");
            }
            for (i = 0; i < lbl_6_bss_7F; i++)
            {
                if (lbl_6_bss_C == 1)
                    col = i * 96 + 256;
                else
                    col = i * 240 + 200;
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = col;
                    sprite->y = y2;
                    sprite->textAlign = 4;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "%d%%",
                            lbl_6_bss_EBA0[lbl_6_bss_28][i].shots == 0
                                ? 0
                                : (int)(100.0f * (1.0f - (float)(lbl_6_bss_EBA0[lbl_6_bss_28][i].chng + lbl_6_bss_EBA0[lbl_6_bss_28][i].fouls)
                                                             / lbl_6_bss_EBA0[lbl_6_bss_28][i].shots)));
                }
            }
        }
        else
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 320.0f;
                sprite->y = 80.0f;
                sprite->textAlign = 3;
                sprite->fontId = 9;
                sprite->scaleX = 0.4f;
                sprite->scaleY = 0.4f;
                sprite->mulR = 0x80;
                sprite->mulG = 0xFF;
                sprite->mulB = 0xFF;
                sprintf(sprite->text, "%d SETS MATCH", lbl_6_bss_14);
            }
        }
    }

    /* the break result: who breaks next */
    if (lbl_6_bss_D == 0xC || lbl_6_bss_D == 0xD)
    {
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->x = 320.0f;
            if (lbl_6_bss_C == 1 || lbl_6_bss_C == 2)
                sprite->y = 384.0f;
            else
                sprite->y = 416.0f;
            sprite->textAlign = 3;
            sprite->fontId = 9;
            sprite->scaleX = 0.5f;
            sprite->scaleY = 0.5f;
            sprite->mulR = 0x40;
            sprite->mulG = 0xDF;
            sprite->mulB = 0xFF;
            if (lbl_6_bss_D == 0xD || fabs(lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[1].pos.x) > 0.125)
            {
                if (lbl_6_bss_D == 0xD)
                    i = lbl_1_bss_176A;
                else if (lbl_6_bss_EF10[0].pos.x < lbl_6_bss_EF10[1].pos.x)
                    i = 0;
                else
                    i = 1;
                if (lbl_6_bss_A80[i].unk3 != 0)
                    sprintf(sprite->text, "COM BREAK SHOT");
                else
                    sprintf(sprite->text, "%dP BREAK SHOT", lbl_6_bss_A80[i].unk1 + 1);
            }
            else if (lbl_6_bss_D == 0xC && fabs(lbl_6_bss_EF10[0].pos.x - lbl_6_bss_EF10[1].pos.x) <= 0.125)
            {
                sprintf(sprite->text, "DRAW");
            }
        }
    }

    /* match title */
    if (lbl_6_bss_D == 8)
    {
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->x = 320.0f;
            sprite->y = 32.0f;
            sprite->textAlign = 3;
            sprite->fontId = 9;
            sprite->scaleX = 0.75f;
            sprite->scaleY = 0.75f;
            sprite->mulR = 0;
            sprite->mulG = 0xC0;
            sprite->mulB = 0xFF;
            if (lbl_6_bss_6 != 0)
            {
                sprintf(sprite->text, "SPECIAL MATCH");
            }
            else
            {
                switch (lbl_6_bss_28)
                {
                default:
                case 1:
                    sprintf(sprite->text, "FIRST MATCH");
                    break;
                case 2:
                    sprintf(sprite->text, "SECOND MATCH");
                    break;
                case 3:
                    sprintf(sprite->text, "THIRD MATCH");
                    break;
                case 4:
                    sprintf(sprite->text, "FINAL MATCH");
                    break;
                }
            }
        }
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->x = 320.0f;
            sprite->y = 400.0f;
            sprite->textAlign = 3;
            sprite->fontId = 3;
            sprite->mulR = 0x40;
            sprite->mulG = 0xFF;
            sprite->mulB = 0x40;
            switch (lbl_6_bss_28)
            {
            default:
            case 1:
                sprintf(sprite->text, "Eight-ball");
                break;
            case 2:
                sprintf(sprite->text, "JAPAN Nine-ball");
                break;
            case 3:
                sprintf(sprite->text, "US Nine-ball");
                break;
            case 4:
                sprintf(sprite->text, "Rotation");
                break;
            }
        }
    }

    /* whose shot it is */
    if ((s8)lbl_6_bss_12 == 0 && lbl_6_bss_24 > 0 && lbl_6_bss_40 < 180 && (STATE_IN(0xF, 0x11) || lbl_6_bss_D == 0x12))
    {
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->x = 320.0f;
            if (lbl_6_bss_C == 1 || lbl_6_bss_C == 2)
                sprite->y = 384.0f;
            else
                sprite->y = 448.0f;
            sprite->textAlign = 5;
            sprite->fontId = 9;
            sprite->scaleX = 0.5f;
            sprite->scaleY = 0.5f;
            sprite->mulR = 0xC0;
            sprite->mulG = 0xFF;
            sprite->mulB = 0x80;
            if (lbl_6_bss_A80[lbl_1_bss_176A].unk3 != 0)
                sprintf(sprite->text, "COM SHOT");
            else
                sprintf(sprite->text, "%dP SHOT", lbl_6_bss_A80[lbl_1_bss_176A].unk1 + 1);
        }
    }

    /* replay: BREAK ACE / BREAK AND RUN-OUT, pulsing */
    if (lbl_6_bss_D == 0x18)
    {
        c = (u8)(frame_counter * 16) + 0x80;
        if (c > 0xFF)
            c = 0x1FF - c;
        if (lbl_6_bss_26 == 1)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 576.0f;
                sprite->y = 448.0f;
                sprite->textAlign = 8;
                sprite->fontId = 9;
                sprite->scaleX = 0.75f;
                sprite->scaleY = 0.75f;
                sprite->mulR = c;
                sprite->mulG = (int)c >> 1;
                sprite->mulB = (int)c >> 2;
                sprintf(sprite->text, "BREAK ACE");
            }
        }
        else if ((s8)lbl_6_bss_16 != 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 576.0f;
                sprite->y = 448.0f;
                sprite->textAlign = 8;
                sprite->fontId = 9;
                sprite->scaleX = 0.4f;
                sprite->scaleY = 0.4f;
                sprite->mulR = c;
                sprite->mulG = (int)c >> 2;
                sprite->mulB = (int)c >> 4;
                sprintf(sprite->text, "BREAK AND RUN]OUT");
            }
        }
    }

    /* the statistics panel of the current game (lbl_6_bss_EBA0[mode][0].unk0 picks the page) */
    if ((STATE_IN(0xD, 0x14) || lbl_6_bss_D == 0x15) && lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 != 0
     && (lbl_6_bss_F5E4.unk0 == 0 || lbl_6_bss_F5E4.unk1 == 0))
    {
        if ((STATE_IN(0xE, 0xF) || lbl_6_bss_D == 0xD) && lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 == 1)
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 = 2;
        if (!(g_some_other_flags & 0xA) && lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 == 2)
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk8++;
        if ((lbl_6_bss_D == 0x15 && lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 == 2) || lbl_6_bss_EBA0[lbl_6_bss_28][0].unk8 > 360)
        {
            lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 = 0;
        }
        else if (lbl_6_bss_EBA0[lbl_6_bss_28][0].unk1 == 2 && lbl_6_bss_EBA0[lbl_6_bss_28][0].unk8 > 10)
        {
            switch ((s8)lbl_6_bss_EBA0[lbl_6_bss_28][0].unk0)
            {
            case 0:
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 32.0f;
                    sprite->textAlign = 5;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "Break Ace");
                }
                for (j2 = 0; j2 < lbl_6_bss_7F; j2++)
                {
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 16.0f + j2 * 16;
                    sprite->textAlign = 5;
                    sprite->fontId = 0x8E;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x200000;
                    i = lbl_6_bss_EBA0[lbl_6_bss_28][j2].breakAces;
                    if (lbl_1_bss_176A == 0)
                        i--;
                    if (lbl_6_bss_A80[j2].unk3 != 0)
                        sprintf(sprite->text, "COM:%2d/%2d", lbl_6_bss_EBA0[lbl_6_bss_28][j2].aces, i);
                    else
                        sprintf(sprite->text, " %dP:%2d/%2d", lbl_6_bss_A80[j2].unk1 + 1,
                                lbl_6_bss_EBA0[lbl_6_bss_28][j2].aces, i);
                }
                break;
            case 1:
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 32.0f;
                    sprite->textAlign = 5;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "Break&Run-out");
                }
                for (j2 = 0; j2 < lbl_6_bss_7F; j2++)
                {
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 16.0f + j2 * 16;
                    sprite->textAlign = 5;
                    sprite->fontId = 0x8E;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x200000;
                    i = lbl_6_bss_EBA0[lbl_6_bss_28][j2].breakRuns;
                    if (lbl_1_bss_176A == j2)
                        i--;
                    if (lbl_6_bss_A80[j2].unk3 != 0)
                        sprintf(sprite->text, "COM:%d/%d", lbl_6_bss_EBA0[lbl_6_bss_28][j2].runOuts, i);
                    else
                        sprintf(sprite->text, " %dP:%d/%d", lbl_6_bss_A80[j2].unk1 + 1,
                                lbl_6_bss_EBA0[lbl_6_bss_28][j2].runOuts, i);
                }
                break;
            case 2:
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 32.0f;
                    sprite->textAlign = 5;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "Foul/Shot");
                }
                for (j2 = 0; j2 < lbl_6_bss_7F; j2++)
                {
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 16.0f + j2 * 16;
                    sprite->textAlign = 5;
                    sprite->fontId = 0x8E;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x200000;
                    i = lbl_6_bss_EBA0[lbl_6_bss_28][j2].shots;
                    if (lbl_6_bss_D == 0x14 && lbl_1_bss_176A == j2)
                        i--;
                    if (lbl_6_bss_A80[j2].unk3 != 0)
                        sprintf(sprite->text, "COM:%2d/%2d", lbl_6_bss_EBA0[lbl_6_bss_28][j2].fouls, i);
                    else
                        sprintf(sprite->text, " %dP:%2d/%2d", lbl_6_bss_A80[j2].unk1 + 1,
                                lbl_6_bss_EBA0[lbl_6_bss_28][j2].fouls, i);
                }
                break;
            case 13:
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 32.0f;
                    sprite->textAlign = 5;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "Pocket Ratio");
                }
                for (j2 = 0; j2 < lbl_6_bss_7F; j2++)
                {
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 16.0f + j2 * 16;
                    sprite->textAlign = 5;
                    sprite->fontId = 0x8E;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x200000;
                    i = lbl_6_bss_EBA0[lbl_6_bss_28][j2].shots;
                    if (lbl_6_bss_D == 0x14 && lbl_1_bss_176A == j2)
                        i--;
                    if (i <= 0)
                        i = 0;
                    else
                        i = 100.0f * (1.0f - (float)(lbl_6_bss_EBA0[lbl_6_bss_28][j2].chng + lbl_6_bss_EBA0[lbl_6_bss_28][j2].fouls) / i);
                    if (lbl_6_bss_A80[j2].unk3 != 0)
                        sprintf(sprite->text, "COM:%3d%%", i);
                    else
                        sprintf(sprite->text, " %dP:%3d%%", lbl_6_bss_A80[j2].unk1 + 1, i);
                }
                break;
            case 6:
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 32.0f;
                    sprite->textAlign = 5;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "Combination Shot");
                }
                for (j2 = 0; j2 < lbl_6_bss_7F; j2++)
                {
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 16.0f + j2 * 16;
                    sprite->textAlign = 5;
                    sprite->fontId = 0x8E;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x200000;
                    if (lbl_6_bss_A80[j2].unk3 != 0)
                        sprintf(sprite->text, "COM:%3d", lbl_6_bss_EBA0[lbl_6_bss_28][j2].combos);
                    else
                        sprintf(sprite->text, " %dP:%3d", lbl_6_bss_A80[j2].unk1 + 1, lbl_6_bss_EBA0[lbl_6_bss_28][j2].combos);
                }
                break;
            case 7:
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 32.0f;
                    sprite->textAlign = 5;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "Cannon Shot");
                }
                for (j2 = 0; j2 < lbl_6_bss_7F; j2++)
                {
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 16.0f + j2 * 16;
                    sprite->textAlign = 5;
                    sprite->fontId = 0x8E;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x200000;
                    if (lbl_6_bss_A80[j2].unk3 != 0)
                        sprintf(sprite->text, "COM:%3d", lbl_6_bss_EBA0[lbl_6_bss_28][j2].cannons);
                    else
                        sprintf(sprite->text, " %dP:%3d", lbl_6_bss_A80[j2].unk1 + 1, lbl_6_bss_EBA0[lbl_6_bss_28][j2].cannons);
                }
                break;
            case 8:
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 32.0f;
                    sprite->textAlign = 5;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "Kiss Shot");
                }
                for (j2 = 0; j2 < lbl_6_bss_7F; j2++)
                {
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 16.0f + j2 * 16;
                    sprite->textAlign = 5;
                    sprite->fontId = 0x8E;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x200000;
                    if (lbl_6_bss_A80[j2].unk3 != 0)
                        sprintf(sprite->text, "COM:%3d", lbl_6_bss_EBA0[lbl_6_bss_28][j2].kisses);
                    else
                        sprintf(sprite->text, " %dP:%3d", lbl_6_bss_A80[j2].unk1 + 1, lbl_6_bss_EBA0[lbl_6_bss_28][j2].kisses);
                }
                break;
            case 15:
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 32.0f;
                    sprite->textAlign = 5;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "9-ball Break");
                }
                for (j2 = 0; j2 < lbl_6_bss_7F; j2++)
                {
                    sprite = create_sprite();
                    if (sprite == NULL)
                        continue;
                    sprite->x = 544.0f;
                    sprite->y = lbl_6_bss_108B4 - 16.0f + j2 * 16;
                    sprite->textAlign = 5;
                    sprite->fontId = 0x8E;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->depth = 0.105f;
                    sprite->flags |= 0x200000;
                    if (lbl_6_bss_A80[j2].unk3 != 0)
                        sprintf(sprite->text, "COM:%2d/%2d", lbl_6_bss_EBA0[lbl_6_bss_28][j2].twoDas,
                                lbl_6_bss_EBA0[lbl_6_bss_28][j2].twoDtm);
                    else
                        sprintf(sprite->text, " %dP:%2d/%2d", lbl_6_bss_A80[j2].unk1 + 1,
                                lbl_6_bss_EBA0[lbl_6_bss_28][j2].twoDas, lbl_6_bss_EBA0[lbl_6_bss_28][j2].twoDtm);
                }
                break;
            }
        }
    }

    /* 8-ball: CALL SHOT */
    if (lbl_6_bss_C == 3 && lbl_6_bss_F5D0[lbl_1_bss_176A] != 0 && lbl_6_bss_D == 0x13)
    {
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->x = 320.0f;
            sprite->y = 416.0f;
            sprite->textAlign = 3;
            sprite->fontId = 9;
            sprite->scaleX = 0.5f;
            sprite->scaleY = 0.5f;
            sprite->mulR = 0x40;
            sprite->mulG = 0xDF;
            sprite->mulB = 0xFF;
            sprintf(sprite->text, "CALL SHOT");
        }
    }

    /* JPN 9-ball: the cue ball is behind the head string and no ball is left in front of it */
    if (lbl_6_bss_C == 1 && lbl_6_bss_EF10[0].flags == 1 && lbl_6_bss_EF10[0].pos.x < -11.120899981689455
     && lbl_6_bss_D == 0x16 && lbl_6_bss_EF10[1].flags != 1 && lbl_6_bss_EF10[2].flags != 1
     && lbl_6_bss_EF10[3].flags != 1 && lbl_6_bss_EF10[4].flags != 1 && lbl_6_bss_EF10[5].flags != 1
     && lbl_6_bss_EF10[6].flags != 1 && lbl_6_bss_EF10[7].flags != 1 && lbl_6_bss_EF10[8].flags != 1
     && lbl_6_bss_EF10[9].flags != 1)
    {
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->x = 320.0f;
            sprite->y = 288.0f;
            sprite->textAlign = 3;
            sprite->fontId = 9;
            sprite->scaleX = 0.5f;
            sprite->scaleY = 0.5f;
            sprite->mulR = 0x40;
            sprite->mulG = 0xDF;
            sprite->mulB = 0xFF;
            sprintf(sprite->text, "9BALL BREAK");
        }
    }

    /* endless mode: the total result screen, one line every 90 frames, and the player's level */
    if (lbl_6_bss_D == 0x1B && lbl_6_bss_28 == 5 && lbl_6_bss_30 > 240)
    {
        level = lbl_6_bss_7D * 30;
        t = lbl_6_bss_30 - 240;
        sprite = create_sprite();
        if (sprite != NULL)
        {
            sprite->x = 320.0f;
            sprite->y = 40.0f;
            sprite->textAlign = 3;
            sprite->fontId = 3;
            sprite->flags |= 0x80200000;
            if (t < 10)
                sprite->opacity = 0.1f * t;
            sprintf(sprite->text, "Total Result");
        }
        t -= 90;
        if (t > 0)
        {
            i = lbl_6_bss_EBA0[1][0].wins + lbl_6_bss_EBA0[3][0].wins + lbl_6_bss_EBA0[4][0].wins;
            j = lbl_6_bss_EBA0[1][1].wins + lbl_6_bss_EBA0[3][1].wins + lbl_6_bss_EBA0[4][1].wins;
            if (i + j == 0)
                ratio = 0;
            else
                ratio = 1000.0f * ((float)i / (i + j));
            level += ratio / 50 - 10;
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 200.0f;
                sprite->y = 69.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Win:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 208.0f;
                sprite->y = 69.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d", i);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 200.0f;
                sprite->y = 89.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Lose:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 208.0f;
                sprite->y = 89.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d", j);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 200.0f;
                sprite->y = 109.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Win Ratio:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 208.0f;
                sprite->y = 109.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                if (ratio == 1000)
                    sprintf(sprite->text, "1.000");
                else
                    sprintf(sprite->text, ".%03d", ratio);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 200.0f;
                sprite->y = 129.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Japan9Ball:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 208.0f;
                sprite->y = 129.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                i = lbl_6_bss_EBA0[1][0].unk28 + lbl_6_bss_EBA0[2][0].unk28 + lbl_6_bss_EBA0[3][0].unk28 + lbl_6_bss_EBA0[4][0].unk28;
                b = i / 7;
                if (b > 10)
                    b = 10;
                level += b;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%dPts", i);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 200.0f;
                sprite->y = 149.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Pocket Ratio:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 208.0f;
                sprite->y = 149.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                i = lbl_6_bss_EBA0[1][0].shots + lbl_6_bss_EBA0[2][0].shots + lbl_6_bss_EBA0[3][0].shots + lbl_6_bss_EBA0[4][0].shots;
                j = lbl_6_bss_EBA0[1][0].chng + lbl_6_bss_EBA0[2][0].chng + lbl_6_bss_EBA0[3][0].chng + lbl_6_bss_EBA0[4][0].chng
                                                 + lbl_6_bss_EBA0[1][0].fouls + lbl_6_bss_EBA0[2][0].fouls
                                                 + lbl_6_bss_EBA0[3][0].fouls + lbl_6_bss_EBA0[4][0].fouls;
                if (i == 0)
                    ratio = 0;
                else
                    ratio = 100.0f * ((float)(i - j) / i);
                level += ratio / 50;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d%%", ratio);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 200.0f;
                sprite->y = 169.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Break Ace:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 208.0f;
                sprite->y = 169.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                i = lbl_6_bss_EBA0[1][0].aces + lbl_6_bss_EBA0[2][0].aces + lbl_6_bss_EBA0[3][0].aces + lbl_6_bss_EBA0[4][0].aces;
                j = lbl_6_bss_EBA0[1][0].breakAces + lbl_6_bss_EBA0[2][0].breakAces + lbl_6_bss_EBA0[3][0].breakAces + lbl_6_bss_EBA0[4][0].breakAces;
                if (j == 0)
                    b = 0;
                else
                    b = i * 100 / j;
                if (b > 10)
                    b = 10;
                level += b;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d/%d", i, j);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 200.0f;
                sprite->y = 189.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Break and Run-out:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 208.0f;
                sprite->y = 189.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                i = lbl_6_bss_EBA0[1][0].runOuts + lbl_6_bss_EBA0[2][0].runOuts + lbl_6_bss_EBA0[3][0].runOuts + lbl_6_bss_EBA0[4][0].runOuts;
                j = lbl_6_bss_EBA0[1][0].breakRuns + lbl_6_bss_EBA0[2][0].breakRuns + lbl_6_bss_EBA0[3][0].breakRuns + lbl_6_bss_EBA0[4][0].breakRuns;
                if (j == 0)
                    b = 0;
                else
                    b = i * 20 / j;
                if (b > 10)
                    b = 10;
                level += b;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d", i);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 520.0f;
                sprite->y = 69.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "9-ball Break:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 528.0f;
                sprite->y = 69.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                i = lbl_6_bss_EBA0[1][0].twoDas + lbl_6_bss_EBA0[2][0].twoDas + lbl_6_bss_EBA0[3][0].twoDas + lbl_6_bss_EBA0[4][0].twoDas;
                j = lbl_6_bss_EBA0[1][0].twoDtm + lbl_6_bss_EBA0[2][0].twoDtm + lbl_6_bss_EBA0[3][0].twoDtm + lbl_6_bss_EBA0[4][0].twoDtm;
                if (j == 0)
                    b = 0;
                else
                    b = i * 20 / j;
                if (b > 10)
                    b = 10;
                level += b;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d", i);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 520.0f;
                sprite->y = 89.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Foul/Shot:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 528.0f;
                sprite->y = 89.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                j = lbl_6_bss_EBA0[1][0].shots + lbl_6_bss_EBA0[2][0].shots + lbl_6_bss_EBA0[3][0].shots + lbl_6_bss_EBA0[4][0].shots;
                i = lbl_6_bss_EBA0[1][0].fouls + lbl_6_bss_EBA0[2][0].fouls + lbl_6_bss_EBA0[3][0].fouls + lbl_6_bss_EBA0[4][0].fouls;
                if (j == 0)
                    b = 0;
                else
                    b = i * 100 / j;
                if (b > 10)
                    b = 10;
                level -= b;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d/%d", i, j);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 520.0f;
                sprite->y = 109.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Kiss Shot:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 528.0f;
                sprite->y = 109.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                i = lbl_6_bss_EBA0[1][0].kisses + lbl_6_bss_EBA0[2][0].kisses + lbl_6_bss_EBA0[3][0].kisses + lbl_6_bss_EBA0[4][0].kisses;
                if (j == 0)
                    b = 0;
                else
                    b = i * 100 / j;
                if (b > 10)
                    b = 10;
                level += b;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d", i);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 520.0f;
                sprite->y = 129.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Cannon Shot:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 528.0f;
                sprite->y = 129.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                i = lbl_6_bss_EBA0[1][0].cannons + lbl_6_bss_EBA0[2][0].cannons + lbl_6_bss_EBA0[3][0].cannons + lbl_6_bss_EBA0[4][0].cannons;
                if (j == 0)
                    b = 0;
                else
                    b = i * 100 / j;
                if (b > 10)
                    b = 10;
                level += b;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d", i);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 520.0f;
                sprite->y = 149.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Combination Shot:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 528.0f;
                sprite->y = 149.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                i = lbl_6_bss_EBA0[1][0].combos + lbl_6_bss_EBA0[2][0].combos + lbl_6_bss_EBA0[3][0].combos + lbl_6_bss_EBA0[4][0].combos;
                if (j == 0)
                    b = 0;
                else
                    b = i * 100 / j;
                if (b > 10)
                    b = 10;
                level += b;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d", i);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 520.0f;
                sprite->y = 169.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Number of Pocket:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 528.0f;
                sprite->y = 169.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                i = lbl_6_bss_EBA0[1][0].drops + lbl_6_bss_EBA0[2][0].drops + lbl_6_bss_EBA0[3][0].drops + lbl_6_bss_EBA0[4][0].drops;
                if (j == 0)
                    b = 0;
                else
                    b = i * 10 / j;
                if (b > 10)
                    b = 10;
                level += b;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "%d", i);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 520.0f;
                sprite->y = 189.0f;
                sprite->textAlign = 6;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Play Time:");
            }
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 528.0f;
                sprite->y = 189.0f;
                sprite->textAlign = 0;
                sprite->fontId = 3;
                sprite->scaleX = 0.625f;
                sprite->scaleY = 0.625f;
                sprite->flags |= 0x80200000;
                i = (u32)lbl_6_bss_34 / 60 % 60;
                j = (u32)lbl_6_bss_34 / 3600 % 60;
                ratio = (u32)lbl_6_bss_34 / 216000 % 24;
                j2 = (u32)lbl_6_bss_34 / 5184000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                if (j2 == 0)
                {
                    if (ratio == 0)
                    {
                        if (j == 0)
                            sprintf(sprite->text, "%ds", i);
                        else
                            sprintf(sprite->text, "%dm %ds", j, i);
                    }
                    else
                        sprintf(sprite->text, "%dh %dm", ratio, j);
                }
                else
                    sprintf(sprite->text, "%dd %dh", j2, ratio);
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 392.0f;
                sprite->y = 440.0f;
                sprite->textAlign = 8;
                sprite->fontId = 3;
                sprite->flags |= 0x80200000;
                if (t < 10)
                    sprite->opacity = 0.1f * t;
                sprintf(sprite->text, "Your LEVEL:");
            }
        }
        t -= 90;
        if (t > 0)
        {
            sprite = create_sprite();
            if (sprite != NULL)
            {
                sprite->x = 393.0f;
                sprite->y = 440.0f;
                sprite->textAlign = 2;
                sprite->fontId = 3;
                sprite->flags |= 0x80200000;
                if (level < 0)
                {
                    sprite->mulR = 0xFF;
                    sprite->mulG = 0x40;
                    sprite->mulB = 0x80;
                }
                if (level > t / 8)
                    sprintf(sprite->text, "%d", t / 8);
                else
                {
                    sprintf(sprite->text, "%d", level);
                    lbl_6_bss_1C = 1;
                }
            }
        }
    }

    /* end of the match: PRESS A BUTTON for each player that has not pressed it yet */
    if (lbl_6_bss_D == 0x1A && lbl_6_bss_30 > 180
     && ((lbl_6_bss_C != 1 && (lbl_6_bss_A80[0].unk6 >= lbl_6_bss_14 / 2 + 1 || lbl_6_bss_A80[1].unk6 >= lbl_6_bss_14 / 2 + 1))
         || (lbl_6_bss_C == 1 && lbl_6_bss_14 == (s8)lbl_6_bss_15))
     && (frame_counter & 0x3F) < 0x20)
    {
        if (lbl_6_bss_7F == 2)
        {
            if (!((s8)lbl_6_bss_1B & 1))
            {
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 8.0f;
                    sprite->y = 440.0f;
                    sprite->textAlign = 2;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "PRESS A BUTTON");
                }
            }
            if (player_pad_map[0] != player_pad_map[1] && !((s8)lbl_6_bss_1B & 2) && lbl_6_bss_A80[1].unk3 == 0)
            {
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 632.0f;
                    sprite->y = 440.0f;
                    sprite->textAlign = 8;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.625f;
                    sprite->scaleY = 0.625f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "PRESS A BUTTON");
                }
            }
        }
        else
        {
            for (i = 0; i < lbl_6_bss_7F; i++)
            {
                if ((s8)lbl_6_bss_1B & (1 << i))
                    continue;
                sprite = create_sprite();
                if (sprite != NULL)
                {
                    sprite->x = 8.0f + 156.0f * i;
                    sprite->y = 440.0f;
                    sprite->textAlign = 2;
                    sprite->fontId = 3;
                    sprite->scaleX = 0.5f;
                    sprite->scaleY = 0.625f;
                    sprite->flags |= 0x80200000;
                    sprintf(sprite->text, "PRESS A BUTTON");
                }
            }
        }
    }

    fn_6_2A274();
}


/* Ord-tbl draw of one ball (queued by fn_6_1CC80): the ball model, retextured with this ball's
 * texture, and (9-ball: the 9-ball, 8-ball: the 8-ball) the highlight ring. Per ball. */
void fn_6_29BE4(struct OrdTblNode *node)
{
    struct BilliardsBallNode *ballNode = (struct BilliardsBallNode *)node;
    int ball;

    GXInitTexObjData(minigameGma->modelEntries[0x3F].model->texObjs,
                     GXGetTexObjData(minigameGma->modelEntries[ballNode->modelId].model->texObjs));
    if ((lbl_6_bss_C != 3 && lbl_6_bss_EF10[lbl_6_bss_20 - 1].flags != 0)
     || (lbl_6_bss_C == 3 && lbl_6_bss_EF10[8].flags != 0))
    {
        if (lbl_6_bss_C == 3)
            ball = 8;
        else
            ball = lbl_6_bss_20 - 1;
        mtxa_from_mtxb();
        mtxa_translate_xyz(lbl_6_bss_EF10[ball].pos.x, lbl_6_bss_EF10[ball].pos.y, lbl_6_bss_EF10[ball].pos.z);
        GXLoadPosMtxImm(mtxa->mtxA, 0);
        GXLoadNrmMtxImm(mtxa->mtxA, 0);
        avdisp_draw_model_unculled_sort_never(minigameGma->modelEntries[0x3D].model);
    }
    mtxa_from_mtx(ballNode->mtx);
    GXLoadPosMtxImm(mtxa->mtxA, 0);
    GXLoadNrmMtxImm(mtxa->mtxA, 0);
    avdisp_draw_model_unculled_sort_never(minigameGma->modelEntries[0x3F].model);
}


/* Draws the lamp over the table, swinging: its two points follow the background lamp's
 * position (bg_guest.c) with springy damped motion, and the tilt picks one of 33 models. */
void fn_6_29DC8(void)
{
    s16 models[33] = {
        0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64,
        0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74,
    };
    float cosines[33] = {
        0.997564f, 0.994522f, 0.990268f, 0.984808f, 0.978148f, 0.970296f, 0.961262f, 0.951057f,
        0.939693f, 0.927184f, 0.913545f, 0.898794f, 0.882948f, 0.866025f, 0.848048f, 0.829038f,
        0.809017f, 0.788011f, 0.766044f, 0.743145f, 0.71934f, 0.694658f, 0.669131f, 0.642788f,
        0.615661f, 0.587785f, 0.559193f, 0.529919f, 0.5f, 0.469472f, 0.438371f, 0.406737f, 0.374607f,
    };
    Vec top;
    Vec bottom;
    Vec dir;
    /* the hanging lamp's two points (top, bottom) and their velocities, in table space;
     * y < -100 means not set yet */
    static Vec lampTop = { 0.0f, -1000.0f, 0.0f };
    static Vec lampBottom = { 0.0f, -1000.0f, 0.0f };
    static Vec lampTopVel = { 0.0f, 0.0f, 0.0f };
    static Vec lampBottomVel = { 0.0f, 0.0f, 0.0f };

    float dx;
    float dy;
    float dz;
    float lenSq;
    int i;
    short model;

    if (lbl_1_bss_87FE0 == 0)
        return;
    lbl_1_bss_87FE0 = 0;
    if (!(g_some_other_flags & 0xA))
    {
        mtxa_from_mtxb();
        mtxa_invert();
        mtxa_mult_right(lbl_1_bss_87FE4);
        mtxa_tf_point_xyz(0.0f, 1.88f, 0.0f, &top);
        mtxa_tf_point_xyz(0.0f, -4.1f, 0.0f, &bottom);
        if (lampTop.y < -100.0f)
        {
            lampTop = top;
            lampBottom = bottom;
        }
        else
        {
            dx = top.x - lampTop.x;
            dy = top.y - lampTop.y;
            dz = top.z - lampTop.z;
            lenSq = dx * dx + dy * dy + dz * dz;
            if (lenSq > 9e-06f)
            {
                lenSq = 0.003f * math_rsqrt(lenSq);
                dx *= lenSq;
                dy *= lenSq;
                dz *= lenSq;
            }
            lampTopVel.x += dx;
            lampTopVel.y += dy;
            lampTopVel.z += dz;
            dx = bottom.x - lampBottom.x;
            dy = bottom.y - lampBottom.y;
            dz = bottom.z - lampBottom.z;
            lenSq = dx * dx + dy * dy + dz * dz;
            if (lenSq > 9e-06f)
            {
                lenSq = 0.003f * math_rsqrt(lenSq);
                dx *= lenSq;
                dy *= lenSq;
                dz *= lenSq;
            }
            lampBottomVel.x += dx;
            lampBottomVel.y += dy;
            lampBottomVel.z += dz;
            lampTopVel.x *= 0.99f;
            lampTopVel.y *= 0.99f;
            lampTopVel.z *= 0.99f;
            lampBottomVel.x *= 0.99f;
            lampBottomVel.y *= 0.99f;
            lampBottomVel.z *= 0.99f;
            lampTop.x += lampTopVel.x;
            lampTop.y += lampTopVel.y;
            lampTop.z += lampTopVel.z;
            lampBottom.x += lampBottomVel.x;
            lampBottom.y += lampBottomVel.y;
            lampBottom.z += lampBottomVel.z;
        }
    }
    dir.x = lampTop.x - lampBottom.x;
    dir.y = lampTop.y - lampBottom.y;
    dir.z = lampTop.z - lampBottom.z;
    vec_normalize_len(&dir);
    model = 0x74;
    for (i = 0; i < 32; i++)
    {
        if (dir.y > cosines[i])
        {
            model = (s16)models[i];
            break;
        }
    }
    mtxa_from_mtx(lbl_1_bss_87FE4);
    if (dir.y < 0.9999999f)
    {
        dir.y = 0.0f;
        vec_normalize_len(&dir);
        mtxa_rotate_y_sin_cos(-dir.x, -dir.z);
    }
    GXLoadPosMtxImm(mtxa->mtxA, 0);
    GXLoadNrmMtxImm(mtxa->mtxA, 0);
    avdisp_draw_model_unculled_sort_never(minigameGma->modelEntries[model].model);
}

/* Draws the rule explanation text of the current game (lbl_6_bss_F5E4.unk2) in a dark box,
 * zooming in and out (lbl_6_bss_F5E4.unk4). Japanese or English by locale. */
void fn_6_2A274(void)
{
    char *jpTexts[16] = {
        "\x83{\x81[\x83\x8B\x82\xF0\x82\xC2\x82\xA2\x82\xC4\x81" "A\x82\xC5\x82\xAB\x82\xE9\x82\xBE\x82\xAF\n\x82\xC4\x82\xDC\x82\xA6\x82\xAA\x82\xED\x82\xCC\x83N\x83" "b\x83V\x83\x87\x83\x93\x82\xC9 \x82\xBF\x82\xA9\x82\xC3\x82\xAF\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B\n\x82\xBF\x82\xA9\x82\xA2\x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xAA \x82\xB3\x82\xAB\x82\xC9\n\x83Q\x81[\x83\x80\x82\xF0 \x82\xCD\x82\xB6\x82\xDF\x82\xE7\x82\xEA\x82\xDC\x82\xB7\x81" "B",
        "\x82P\x82\xCE\x82\xF1\x82\xCC \x83{\x81[\x83\x8B\x82\xF0\x82\xCB\x82\xE7\x82\xC1\x82\xC4\x81" "A\n\x82\xA8\x82\xE0\x82\xA2\x82\xAB\x82\xE8 \x82\xC2\x82\xAB\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B",
        "\x82\xA2\x82\xBF\x82\xCE\x82\xF1 \x82\xBF\x82\xA2\x82\xB3\x82\xA2 \x83i\x83\x93\x83o\x81[\x82\xCC \x83{\x81[\x83\x8B\x82\xF0\x82\xCB\x82\xE7\x82\xC1\x82\xC4\x81" "A\n\x83{\x81[\x83\x8B\x82\xF0 \x83|\x83P\x83" "b\x83g\x82\xC9 \x82\xA8\x82\xC6\x82\xB5\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B\n\x82X\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0\x83|\x83P\x83" "b\x83g\x82\xB7\x82\xE9\x82\xC6 \x82\xA9\x82\xBF\x82\xC5\x82\xB7\x81" "B",
        "\x83" "e\x81[\x83u\x83\x8B\x82\xCC\x82\xA4\x82\xA6\x82\xCC \x82\xB7\x82\xAB\x82\xC8\x82\xC6\x82\xB1\x82\xEB\x82\xC9\n\x82\xB6\x82\xD4\x82\xF1\x82\xCC\x83{\x81[\x83\x8B\x82\xF0 \x82\xA8\x82\xAF\x82\xDC\x82\xB7\x81" "B\n\x82\xA2\x82\xBF\x82\xCE\x82\xF1\x82\xBF\x82\xA2\x82\xB3\x82\xA2 \x83i\x83\x93\x83o\x81[\x82\xCC \x83{\x81[\x83\x8B\x82\xF0\n\x82\xC2\x82\xAB\x82\xE2\x82\xB7\x82\xA2 \x82\xA2\x82\xBF\x82\xC9 \x82\xA8\x82\xAB\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B",
        "\x82\xC5\x82\xAB\x82\xE9\x82\xBE\x82\xAF\x83{\x81[\x83\x8B\x82\xF0\x82\xBD\x82\xAD\x82\xB3\x82\xF1\x83|\x83P\x83" "b\x83g\x82\xB7\x82\xE9\x82\xE6\x82\xA4\x82\xC9\n\x82\xBF\x82\xA9\x82\xE7\x82\xC3\x82\xE6\x82\xAD\x82\xC2\x82\xAB\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B\n\x83u\x83\x8C\x83" "C\x83N\x83V\x83\x87\x83" "b\x83g\x82\xC9\x82\xA9\x82\xAC\x82\xE8\x81" "A\n\x82W\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xAA\x83|\x83P\x83" "b\x83g\x82\xB3\x82\xEA\x82\xC4\x82\xE0\x81" "A\x82\xDC\x82\xAF\x82\xC9\x82\xC8\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81" "B",
        "\x82W\x82\xCE\x82\xF1\x82\xA2\x82\xAA\x82\xA2\x82\xCC\x83{\x81[\x83\x8B\x82\xF0 \x83|\x83P\x83" "b\x83g\x82\xB5\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B\n\x82P\x81`\x82V\x82\xCE\x82\xF1\x82\xCC\x83{\x81[\x83\x8B\x82\xF0\x83|\x83P\x83" "b\x83g\x82\xB7\x82\xEA\x82\xCE\x81" "A\n\x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xCC\x83O\x83\x8B\x81[\x83v\x82\xAA\x83\x8D\x81[\x83{\x81[\x83\x8B\x82\xC9\x82\xC8\x82\xE8\x82\xDC\x82\xB7\x81" "B\n\x82X\x81`15\x82\xCE\x82\xF1\x82\xCC\x83{\x81[\x83\x8B\x82\xF0\x83|\x83P\x83" "b\x83g\x82\xB7\x82\xEA\x82\xCE\x81" "A\n\x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xCC\x83O\x83\x8B\x81[\x83v\x82\xAA\x83n\x83" "C\x83{\x81[\x83\x8B\x82\xC9\x82\xC8\x82\xE8\x82\xDC\x82\xB7\x81" "B\n\x82W\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0\x82\xA8\x82\xC6\x82\xB7\x82\xC6\x81" "A\x82\xDC\x82\xAF\x82\xC5\x82\xB7\x81" "B",
        "\x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xCC\x83O\x83\x8B\x81[\x83v\x82\xCD\x83\x8D\x81[\x83{\x81[\x83\x8B\x82\xC8\x82\xCC\x82\xC5\x81" "A\n\x83" "e\x81[\x83u\x83\x8B\x82\xCC\x82\xA4\x82\xA6\x82\xC9\x82\xA0\x82\xE9 \x82P\x81`\x82V\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0\n\x83|\x83P\x83" "b\x83g\x82\xB5\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B\n\x82W\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0\x82\xA8\x82\xC6\x82\xB7\x82\xC6\x81" "A\x82\xDC\x82\xAF\x82\xC5\x82\xB7\x81" "B",
        "\x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xCC\x83O\x83\x8B\x81[\x83v\x82\xCD\x83n\x83" "C\x83{\x81[\x83\x8B\x82\xC8\x82\xCC\x82\xC5\x81" "A\n\x83" "e\x81[\x83u\x83\x8B\x82\xCC\x82\xA4\x82\xA6\x82\xC9\x82\xA0\x82\xE9 \x82X\x81`15\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0\n\x83|\x83P\x83" "b\x83g\x82\xB5\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B\n\x82W\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0\x82\xA8\x82\xC6\x82\xB7\x82\xC6\x81" "A\x82\xDC\x82\xAF\x82\xC5\x82\xB7\x81" "B",
        "\x83u\x83\x8C\x83" "C\x83N\x83G\x83\x8A\x83" "A\x82\xCC\x82\xB7\x82\xAB\x82\xC8\x82\xC6\x82\xB1\x82\xEB\x82\xC9\n\x82\xB6\x82\xD4\x82\xF1\x82\xCC\x83{\x81[\x83\x8B\x82\xF0 \x82\xA8\x82\xAF\x82\xDC\x82\xB7\x81" "B\n\x82W\x82\xCE\x82\xF1\x82\xA2\x82\xAA\x82\xA2\x82\xCC \x83{\x81[\x83\x8B\x82\xF0\n\x82\xC2\x82\xAB\x82\xE2\x82\xB7\x82\xA2 \x82\xA2\x82\xBF\x82\xC9 \x82\xA8\x82\xAB\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B",
        "\x83" "e\x81[\x83u\x83\x8B\x82\xCC\x82\xA4\x82\xA6\x82\xCC\x82\xB7\x82\xAB\x82\xC8\x82\xC6\x82\xB1\x82\xEB\x82\xC9\n\x82\xB6\x82\xD4\x82\xF1\x82\xCC\x83{\x81[\x83\x8B\x82\xF0 \x82\xA8\x82\xAF\x82\xDC\x82\xB7\x81" "B\n\x82W\x82\xCE\x82\xF1\x82\xA2\x82\xAA\x82\xA2\x82\xCC \x83{\x81[\x83\x8B\x82\xF0\n\x82\xC2\x82\xAB\x82\xE2\x82\xB7\x82\xA2 \x82\xA2\x82\xBF\x82\xC9 \x82\xA8\x82\xAB\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B",
        "\x83" "e\x81[\x83u\x83\x8B\x82\xCC\x82\xA4\x82\xA6\x82\xCC \x82\xB7\x82\xAB\x82\xC8\x82\xC6\x82\xB1\x82\xEB\x82\xC9\n\x82\xB6\x82\xD4\x82\xF1\x82\xCC\x83{\x81[\x83\x8B\x82\xF0 \x82\xA8\x82\xAF\x82\xDC\x82\xB7\x81" "B\n\x82\xB6\x82\xD4\x82\xF1\x82\xCC\x83O\x83\x8B\x81[\x83v\x82\xCC \x83{\x81[\x83\x8B\x82\xF0\n\x82\xC2\x82\xAB\x82\xE2\x82\xB7\x82\xA2\x82\xA2\x82\xBF\x82\xC9 \x82\xA8\x82\xAB\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B",
        "\x83" "e\x81[\x83u\x83\x8B\x82\xCC\x82\xA4\x82\xA6\x82\xCC \x82\xB7\x82\xAB\x82\xC8\x82\xC6\x82\xB1\x82\xEB\x82\xC9\n\x82\xB6\x82\xD4\x82\xF1\x82\xCC\x83{\x81[\x83\x8B\x82\xF0 \x82\xA8\x82\xAF\x82\xDC\x82\xB7\x81" "B\n\x82W\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0\x82\xA8\x82\xC6\x82\xB9\x82\xCE\x81" "A\x82\xA9\x82\xBF\x82\xC5\x82\xB7\x81" "B\n\x82W\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0 \x83|\x83P\x83" "b\x83g\x82\xB5\x82\xE2\x82\xB7\x82\xA2\n\x82\xA2\x82\xBF\x82\xC9 \x82\xA8\x82\xAB\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B",
        "\x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xCD \x82W\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0\n\x82\xC7\x82\xCC\x83|\x83P\x83" "b\x83g\x82\xC9\x82\xA8\x82\xC6\x82\xB7\x82\xA9\x82\xF0 \x82\xAB\x82\xDF\x82\xDC\x82\xB7\x81" "B\n\x82\xBB\x82\xCC\x83|\x83P\x83" "b\x83g\x82\xC9 \x82W\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0\n\x82\xA8\x82\xC6\x82\xB9\x82\xCE\x81" "A\x82\xA9\x82\xBF\x82\xC5\x82\xB7\x81" "B",
        "\x82\xA2\x82\xBF\x82\xCE\x82\xF1 \x82\xBF\x82\xA2\x82\xB3\x82\xA2 \x83i\x83\x93\x83o\x81[\x82\xCC\x83{\x81[\x83\x8B\x82\xF0 \x82\xCB\x82\xE7\x82\xC1\x82\xC4\x81" "A\n\x83{\x81[\x83\x8B\x82\xF0 \x83|\x83P\x83" "b\x83g\x82\xC9 \x82\xA8\x82\xC6\x82\xB5\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B\n\x82R\x81" "E\x82T\x81" "E\x82V\x82\xCE\x82\xF1\x82\xCC\x83{\x81[\x83\x8B\x82\xF0\x83|\x83P\x83" "b\x83g\x82\xB7\x82\xE9\x82\xC6\x81" "A\n\x82\xD9\x82\xA9\x82\xCC\x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xA9\x82\xE7 \x82P\x82\xC4\x82\xF1\x82\xB8\x82\xC2\x82\xE0\x82\xE7\x82\xA6\x82\xDC\x82\xB7\x81" "B\n\x82X\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0 \x83|\x83P\x83" "b\x83g\x82\xB7\x82\xE9\x82\xC6\x81" "A\n\x82Q\x82\xC4\x82\xF1\x82\xB8\x82\xC2 \x82\xE0\x82\xE7\x82\xA6\x82\xDC\x82\xB7\x81" "B\n\x83T\x83" "C\x83h\x83|\x83P\x83" "b\x83g\x82\xC9 \x82\xA8\x82\xC6\x82\xB9\x82\xCE\x81" "A\x82\xE0\x82\xE7\x82\xA6\x82\xE9 \x82\xC4\x82\xF1\x82\xB7\x82\xA4\x82\xAA\n\x82Q\x82\xCE\x82\xA2\x82\xC9\x82\xC8\x82\xE8\x82\xDC\x82\xB7\x81" "B",
        "\x82X\x82\xCE\x82\xF1\x83{\x81[\x83\x8B\x82\xF0 \x82\xA8\x82\xC6\x82\xB5\x82\xBD\x82\xA0\x82\xC6\x82\xC9 \x82\xB6\x82\xD4\x82\xF1\x82\xCC\x83{\x81[\x83\x8B\x82\xF0\n\x83u\x83\x8C\x83" "C\x83N\x83G\x83\x8A\x83" "A\x82\xC8\x82\xA2\x82\xC9\x82\xC6\x82\xDF\x82\xE7\x82\xEA\x82\xEA\x82\xCE\x81" "A\n\x82\xC2\x82\xAC\x82\xCC\x83Q\x81[\x83\x80\x82\xC5\x82\xE0\x81" "A\x82\xBB\x82\xCC\x82\xA2\x82\xBF\x82\xA9\x82\xE7\n\x83u\x83\x8C\x83" "C\x83N\x83V\x83\x87\x83" "b\x83g\x82\xF0 \x82\xC2\x82\xAF\x82\xDC\x82\xB7\x81" "B",
        "\x82\xA2\x82\xBF\x82\xCE\x82\xF1 \x82\xBF\x82\xA2\x82\xB3\x82\xA2 \x83i\x83\x93\x83o\x81[\x82\xCC\x83{\x81[\x83\x8B\x82\xF0 \x82\xCB\x82\xE7\x82\xC1\x82\xC4\x81" "A\n\x83{\x81[\x83\x8B\x82\xF0 \x83|\x83P\x83" "b\x83g\x82\xC9 \x82\xA8\x82\xC6\x82\xB5\x82\xDC\x82\xB5\x82\xE5\x82\xA4\x81" "B\n\x82\xA8\x82\xC6\x82\xB5\x82\xBD\x83{\x81[\x83\x8B\x82\xCC\x83i\x83\x93\x83o\x81[\x82\xAA\x81" "A\n\x82\xBB\x82\xCC\x82\xDC\x82\xDC\x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xCC\x83|\x83" "C\x83\x93\x83g\x82\xC6 \x82\xC8\x82\xE8\x82\xDC\x82\xB7\x81" "B\n\x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xCC \x82\xB2\x82\xA4\x82\xAF\x82\xA2\x83|\x83" "C\x83\x93\x83g\x82\xAA\n60\x82\xC4\x82\xF1\x82\xF0 \x82\xB1\x82\xA6\x82\xE9\x82\xC6\x81" "A\x82\xA9\x82\xBF\x82\xC5\x82\xB7\x81" "B",
    };
    char *enTexts[16] = {
        "Shoot the ball and get it as close as possible to the\ncushion at your side.  The player who gets the\nclosest can start the game.",
        "Shoot toward the 1-ball.",
        "Hit the smallest-numbered ball and pocket any ball.\nYou will win if you pocket the 9-ball.",
        "You can place your ball wherever you like on the\ntable.  Why don't you put it where you can easily hit\nthe smallest-numbered ball?",
        "Shoot hard so that you can pocket many balls.  On\nthe break shot, you won't lose if you pocket the 8-\nball.",
        "Pocket any ball except the 8-ball.\nIf you pocket a ball between 1 and 7, your group\nbecomes Solids.\nIf you pocket a ball between 9 and 15, your group\nbecomes Stripes.\nYou will lose if you pocket the 8-ball.",
        "Your group is Solids.  You have to pocket balls\n1-7.  You will lose if you pocket the 8-ball.",
        "Your group is Stripes.  You have to pocket balls\n9-15.  You will lose if you pocket the 8-ball.",
        "You can place your ball wherever you like in the\nbreak area.  Why don't you put it where you can\neasily avoid the 8-ball?",
        "You can place your ball wherever you like on the\ntable.  Why don't you put it where you can easily\navoid the 8-ball?",
        "You can place your ball wherever you like on the\ntable.  Why don't you put it where you can easily hit\none of your balls?",
        "You can place your ball wherever you like on the\ntable.  You will win if you pocket the 8-ball.  Why\ndon't you put it where you can easily pocket the 8-\nball?",
        "You must decide which pocket to shoot the ball\ninto.  You will win if you shoot the 8-ball into the\ncalled pocket.",
        "Hit the smallest-numbered ball and pocket balls.\nYou will get 1 point from each player if you\npocket the 3-, 5-, or 7-ball.\nYou will get 2 points from each player if you\npocket the 9-ball.\nYou will get double points if you score in the\nside pockets.",
        "If you can get your Cue Ball to stop in the break\narea after sinking the 9-ball, you can break the\nballs in the next game from that point.",
        "Hit the smallest-numbered ball and pocket balls.\nYou will get the same points as the ball number you\npocket.\nYou will win if you score more than 60 points.",
    };
    struct BilliardsF5E4 *info;
    char *text;
    float s;
    float left;
    float right;
    float bottom;
    float top;
    struct Sprite *sprite;

    info = &lbl_6_bss_F5E4;
    if (info->unk0 == 0 || (info->unk1 == 0 && info->unk4 == 0))
        return;
    textdraw_reset();
    textdraw_set_font(3);
    textdraw_set_mul_color(0xFFFFFF);
    textdraw_set_alignment(1);
    textdraw_set_flags(0x80000000);
    textdraw_set_spacing(0.0f, 3.0f);
    textdraw_set_scale(0.8333333f, 0.8333333f);
    if (info->unk4 != 0)
    {
        if (info->unk4 > 20)
        {
            s = 0.8333333f * (0.1f * (30 - info->unk4));
            textdraw_set_scale(s, s);
        }
        else if (info->unk4 < 0)
        {
            s = 0.8333333f * (0.1f * -info->unk4);
            textdraw_set_scale(s, s);
        }
    }
    if (locale == 5)
        text = jpTexts[info->unk2];
    else
        text = enTexts[info->unk2];
    textdraw_set_pos(320.0f - textdraw_get_pixel_width_of_string(text) / 2.0f, 240.0f);
    fn_1_B2250();
    if (locale == 5)
        textdraw_printf_and_fit_to_width(600.0f, "%s", text);
    else
        textdraw_printf_and_fit_to_width(600.0f, "%s", text);
    fn_1_B2270();
    left = fn_1_B2290(0);
    right = fn_1_B2290(1);
    top = fn_1_B2290(2);
    bottom = fn_1_B2290(3);
    sprite = create_sprite();
    if (sprite != NULL)
    {
        sprite->type = 1;
        sprite->x = 320.0f;
        sprite->y = 240.0f;
        sprite->depth = 0.2f;
        sprite->scaleX = 0.125f * (32.0f + (right - left));
        sprite->scaleY = 0.125f * (32.0f + (bottom - top));
        sprite->textAlign = 4;
        sprite->opacity = 0.75f;
        sprite->mulR = 0;
        sprite->mulG = 0;
        sprite->mulB = 0;
        sprite->bmpId = 0x4B;
    }
}

/* Empty (a stripped debug hook): tests the pause flags only. */
void fn_6_2A670(void)
{
    if (g_some_other_flags & 0xA)
        return;
}

/* Per-ball sound/update pass (fn_6_2A880 for every ball) unless the game is decided: the 9-ball
 * (9-ball, JPN 9-ball) or 8-ball (8-ball) has just dropped, or (rotation) a player reached 60
 * and the deciding ball dropped. */
void fn_6_2A68C(void)
{
    s8 i;
    s8 points;

    switch (lbl_6_bss_C)
    {
    case 0:
    case 1:
        if (lbl_6_bss_EF10[9].flags <= 0 && lbl_6_bss_EF10[9].flags > -24)
            return;
        break;
    case 2:
        points = lbl_6_bss_38 + lbl_6_bss_A80[lbl_1_bss_176A].unk5;
        if (points > 60 || (points == 60 && lbl_6_bss_A80[(lbl_1_bss_176A + 1) % lbl_6_bss_7F].unk5 == 60))
        {
            if (lbl_6_bss_2D == 0)
                lbl_6_bss_2D = lbl_6_bss_2C;
            if (lbl_6_bss_EF10[lbl_6_bss_2D].flags > -24)
                return;
        }
        break;
    case 3:
        if (lbl_6_bss_EF10[8].flags <= 0 && lbl_6_bss_EF10[8].flags > -24)
            return;
        break;
    }
    for (i = 0; i < lbl_6_bss_20; i++)
        fn_6_2A880(i, lbl_6_bss_30);
}
