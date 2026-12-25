#include "../decomp.h"

/* Handles interpreter opcodes 0x62..0x80, updating the side's slot state and returning the next opcode */
GAME_FN(0x5921c0, CDECLCALL, uint16_t, ScriptOpcode_5921c0, (uint16_t *param_1, uint32_t param_2)) {
    uint32_t w = (uint32_t)param_1[1];
    uint32_t sel = ((w >> 14) & 1u) ^ (w & 1u);
    uint32_t side = sel ? 0x8000u : 0u;

    if ((((uint8_t *)param_1)[4] & 4u) != 0u)
        return 0;

    switch ((uint32_t)GAME_VAR(uint8_t, Ask_RunStep)) {
    case 0x62:
    case 0x63: {
        uint32_t v;
        uint32_t r;

        if ((GAME_VAR(uint32_t, Discard_Left) & 0x03000000u) == 0x03000000u)
            v = (uint32_t)(&GAME_VAR(uint16_t, 0xa55d40))[2];
        else
            v = 0;

        uint32_t third = CALL(Card_Kind, v);
        uint32_t second = CALL(Card_Kind, (uint32_t)(&GAME_VAR(uint16_t, 0xa55d40))[1]);
        uint32_t first = CALL(Card_Kind, (uint32_t)(&GAME_VAR(uint16_t, 0xa55d40))[0]);
        CALL(Event_Post, side | 0xe8u, first, second, third);

        r = CALL(Card_Kind, GAME_VAR(uint32_t, Discard_Left) >> 8);
        CALL(Event_Post, side | 0xe9u, r, 0u, 0u);

        r = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, sel, r, 1u, 1u, 0xcu, sel);
        return 0x61;
    }

    case 0x64: {
        uint32_t f0 = GAME_VAR(uint32_t, Discard_Left);

        if (((f0 >> 2) & 0x03000000u) == (f0 & 0x03000000u)) {
            uint32_t n = (f0 >> 24) & 3u;
            if (n != 0) {
                uint32_t k = n;
                do {
                    uint16_t st = (&GAME_VAR(uint16_t, 0xa55d46))[k - 1];
                    CALL(Event_Post,
                               side | 0x59u,
                               (st & 0x8000u) ? 0xbu : 0u,
                               (uint32_t)(st & 0xffu),
                               0u);
                    k--;
                } while (k != 0);
            }
        }

        if ((GAME_VAR(uint32_t, Discard_Left) & 0x0c000000u) == 0u)
            return 0x63;

        uint32_t f = GAME_VAR(uint32_t, Discard_Left);
        uint32_t nf = f ^ (((((f & 0xfc000000u) - 1u) ^ f)) & 0x0c000000u);
        uint32_t cur = (nf >> 26) & 3u;
        uint16_t st = (&GAME_VAR(uint16_t, 0xa55d46))[cur];

        GAME_VAR(uint32_t, Discard_Left) = nf;

        if ((st & 0x8000u) == 0u) {
            if ((st & 0x4000u) != 0u) {
                uint32_t item = (uint32_t)(st & 0xffu);
                uint32_t idx;

                CALL(Event_Post, side | 0x5au, 0u, item, 0u);

                idx = (GAME_VAR(uint32_t, Discard_Left) >> 26) & 3u;
                (&GAME_VAR(uint16_t, 0xa55d40))[idx] =
                    (uint16_t)((&GAME_VAR(uint32_t, Place_Card))[item * 0x24u + sel * 0x351u] & 0xfffu);

                if ((uint16_t)CALL(Card_Kind, (uint32_t)param_1[0]) != 0x60b) {
                    CALL(Place_UseAsMaterial, sel, item);
                    return 0x64;
                }
                CALL(Place_BanishBy, (uint32_t)(uintptr_t)param_1, sel, item, 0x10u);
            }
            return 0x64;
        } else {
            uint32_t item = (uint32_t)(st & 0xffu);
            uint32_t i;

            for (i = 0; i < cur; i++) {
                uint16_t st2 = (&GAME_VAR(uint16_t, 0xa55d46))[i];
                if (((st2 & 0x8000u) != 0u) && (item < (uint32_t)(st2 & 0xffu))) {
                    (&GAME_VAR(uint16_t, 0xa55d46))[i] = (uint16_t)(st2 - 1u);
                }
            }

            CALL(Event_Post, side | 0x5au, 0xbu, item, 0u);
            CALL(Player_PayChainEnergy, sel);

            {
                uint32_t idx = (GAME_VAR(uint32_t, Discard_Left) >> 26) & 3u;
                (&GAME_VAR(uint16_t, 0xa55d40))[idx] =
                    (uint16_t)((&GAME_VAR(uint32_t, Player_Hand))[item + sel * 0x351u] & 0xfffu);
            }

            if ((uint16_t)CALL(Card_Kind, (uint32_t)param_1[0]) == 0x60b) {
                uint32_t r = CALL(Card_At, sel, 0xbu, item);
                CALL(Card_Banish, sel, r, 0x10u);
            } else {
                uint32_t r = CALL(Card_At, sel, 0xbu, item);
                CALL(Hand_SendToGrave, sel, r, 0x20u);
            }
            return 0x64;
        }
    }

    case 0x7d: {
        int32_t r;
        uint32_t item;
        int32_t kind;
        int b;
        uint32_t u8, u7, u6;

        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0u) {
            CALL(sub_486d20);
            return 0x7e;
        }

        r = (int32_t)CALL(Pick_ClickedOn, 0xf1u);
        if (r == 0)
            return 0x7d;

        if (GAME_VAR(uint32_t, Cursor_Place) == 0u) {
            uint32_t idx = GAME_VAR(uint32_t, Cursor_Index) * 0x24u + sel * 0x351u;
            uint32_t e = (&GAME_VAR(uint32_t, Place_Card))[idx];
            item = (uint32_t)(uint16_t)e;
            kind = (int32_t)((e >> 12) & 1u) + (int32_t)(((e >> 24) & 0x7fu) * 2u);
        } else {
            uint32_t idx;
            uint32_t e;
            if (GAME_VAR(uint32_t, Cursor_Place) != 0xbu)
                return 0x7d;
            idx = GAME_VAR(uint32_t, Cursor_Index) + sel * 0x351u;
            e = (&GAME_VAR(uint32_t, Player_Hand))[idx];
            item = (uint32_t)(uint16_t)e;
            kind = (int32_t)((e >> 12) & 1u) + (int32_t)(((e >> 24) & 0x7fu) * 2u);
        }

        item &= 0xfffu;

        r = (int32_t)CALL(Card_IsProhibited, item, (uint32_t)kind);
        if (r != 0)
            return 0x7d;
        if (item == 0u)
            return 0x7d;

        r = (int32_t)CALL(Fusion_StillNeeds, item);
        b = (r != 0);

        r = (int32_t)CALL(Card_IsFusionSubstitute, item);
        if (r != 0)
            b = ((GAME_VAR(uint32_t, Discard_Left) & 0xf0000000u) == 0u);

        {
            uint32_t mode = GAME_VAR(uint32_t, Cursor_Place);
            uint32_t cur = (GAME_VAR(uint32_t, Discard_Left) >> 26) & 3u;
            if (mode == 0u) {
                (&GAME_VAR(uint16_t, 0xa55d46))[cur] =
                    (uint16_t)(GAME_VAR(uint32_t, Cursor_Index) | 0x4000u);
            } else if (mode == 0xbu) {
                (&GAME_VAR(uint16_t, 0xa55d46))[cur] =
                    (uint16_t)(GAME_VAR(uint32_t, Cursor_Index) | 0x8000u);
            }
        }

        u8 = (GAME_VAR(uint32_t, Discard_Left) >> 26) & 3u;
        u6 = u8 + 1u;
        u7 = (GAME_VAR(uint32_t, Discard_Left) >> 24) & 3u;

        if (u6 < u7) {
            uint32_t cnt = u7 - u6;
            uint32_t j = u6;
            do {
                if ((&GAME_VAR(uint16_t, 0xa55d46))[j] ==
                    (&GAME_VAR(uint16_t, 0xa55d46))[u8]) {
                    b = 0;
                }
                j++;
                cnt--;
            } while (cnt != 0);
        }

        r = (int32_t)CALL(Field_FindFreeZone, sel);
        {
            uint32_t fcur = GAME_VAR(uint32_t, Discard_Left);
            if ((r < 0) &&
                (((fcur >> 26) & 3u) == (((fcur >> 24) & 3u) - 1u))) {
                if (GAME_VAR(uint32_t, Cursor_Place) != 0u)
                    return 0x7d;
                r = (int32_t)CALL(Zone_IsUsable,
                                        GAME_VAR(uint32_t, Cursor_Player),
                                        GAME_VAR(uint32_t, Cursor_Index));
                if (r == 0)
                    return 0x7d;
            }
        }

        if (!b)
            return 0x7d;

        r = (int32_t)CALL(Pick_IsConfirmed);
        if (r == 0)
            return 0x7d;

        CALL(Fusion_CrossOff, item);

        r = (int32_t)CALL(Card_IsFusionSubstitute, item);
        if (r != 0) {
            uint32_t f2 = GAME_VAR(uint32_t, Discard_Left);
            GAME_VAR(uint32_t, Discard_Left) =
                ((f2 & 0xf0000000u) + 0x10000000u) ^ (f2 & 0x0fffffffu);
        }

        CALL(sub_486ce0, sel,
                   GAME_VAR(uint32_t, Cursor_Place),
                   GAME_VAR(uint32_t, Cursor_Index));

        if ((GAME_VAR(uint32_t, Discard_Left) & 0x0c000000u) == 0u) {
            uint32_t f3 = GAME_VAR(uint32_t, Discard_Left);
            GAME_VAR(uint32_t, Discard_Left) =
                ((f3 & 0x03000000u) << 2) | (f3 & 0xf3ffffffu);
            return 0x64;
        }
        goto common_decrement;
    }

    case 0x7e:
        break;

    case 0x7f: {
        uint32_t r = CALL(Card_Kind, (uint32_t)param_1[0]);
        CALL(Selection_Open, sel, 6u, (uint32_t)(uint16_t)r, 0u);
        return 0x7e;
    }

    case 0x80: {
        int32_t r = (int32_t)CALL(CanUse_Polymerization,
                                        (uint32_t)(uintptr_t)param_1,
                                        param_2, 0u);
        if (r == 0)
            return 0;

        if (((((GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3u) >> sel) & 1u) == 0u) {
            CALL(Dialog_SetText, 0x5bu);
            return 0x7f;
        }

        {
            uint32_t arg2 = ((uint32_t)r & 0xffff0000u) | (uint32_t)param_1[0];
            r = (int32_t)CALL(Cpu_PickCard, sel, arg2, 0u);
        }
        return (r < 0) ? 0u : 0x7eu;
    }

    default:
        return 0;
    }

    {
        uint32_t ptr = CALL(Table_GetEntry);
        uint32_t got = *(uint32_t *)(uintptr_t)ptr;
        uint32_t old = GAME_VAR(uint32_t, Discard_Left);

        GAME_VAR(uint32_t, Discard_Left) =
            ((got & 0xfffu) << 8) | (old & 0xff0000ffu);

        if ((int32_t)CALL(Fusion_CanMake, sel,
                                GAME_VAR(uint32_t, Discard_Left) >> 8,
                                0xa55d46u) == 0) {
            return 0;
        }

        {
            uint32_t n = CALL(Fusion_CountMaterials,
                                    GAME_VAR(uint32_t, Discard_Left) >> 8) & 3u;
            uint32_t old2 = GAME_VAR(uint32_t, Discard_Left);
            GAME_VAR(uint32_t, Discard_Left) =
                (n << 26) | (n << 24) | (old2 & 0x00ffffffu);

            if (((((GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3u) >> sel) & 1u) != 0u)
                return 0x64;

            if (n == 2u)
                CALL(Dialog_SetText, 0x5cu);
            else if (n == 3u)
                CALL(Dialog_SetText, 0x5du);

            {
                uint32_t cnt = (GAME_VAR(uint32_t, Discard_Left) >> 24) & 3u;
                uint32_t i;
                for (i = 0; i < cnt; i++) {
                    uint16_t st = (&GAME_VAR(uint16_t, 0xa55d46))[i];
                    uint16_t val = 0;

                    if ((st & 0x8000u) != 0u) {
                        val = (uint16_t)((&GAME_VAR(uint32_t, Player_Hand))[
                                  sel * 0x351u + (uint32_t)(st & 0xffu)] & 0xfffu);
                    }
                    if ((st & 0x4000u) != 0u) {
                        val = (uint16_t)((&GAME_VAR(uint32_t, Place_Card))[
                                  (uint32_t)(st & 0xffu) * 0x24u + sel * 0x351u] & 0xfffu);
                    }
                    (&GAME_VAR(uint16_t, 0xa55d40))[i] = val;
                }
            }
        }
    }

common_decrement:
    {
        uint32_t f = GAME_VAR(uint32_t, Discard_Left);
        GAME_VAR(uint32_t, Discard_Left) =
            f ^ (((((f & 0xfc000000u) - 1u) ^ f)) & 0x0c000000u);
    }
    return 0x7d;
}
