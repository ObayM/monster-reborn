#include "../types/cursor.h"
#include "../types/events.h"

/* counts down the two-bit number of materials still to pick, in bits 26-27 of Discard_Left */
static uint32_t Fusion_CountDown(uint32_t word)
{
    return word ^ ((((word & 0xfc000000) - 1) ^ word) & 0x0c000000);
}

/* reads Duel_Seats as a whole word */
static uint32_t Computer_Plays(uint32_t player)
{
    return ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> player & 1;
}

/* Fusion Gate too */
GAME_FN(0x5921c0, CDECLCALL, uint16_t, Run_Polymerization, (Effect *effect, uint32_t cause)) {
    uint32_t w = effect->from;
    uint32_t player = ((w >> 14) & 1u) ^ (w & 1u);
    uint32_t side = player ? 0x8000u : 0u;

    if (effect->negated)
        return 0;

    switch ((uint32_t)Ask_RunStep) {
    case 0x62:
    case 0x63: {
        uint32_t third = (Discard_Left & 0x03000000) == 0x03000000 ? (&Fusion_Needed)[2] : 0;
        uint32_t third_kind = CALL(Card_Kind, third);
        uint32_t second_kind = CALL(Card_Kind, (&Fusion_Needed)[1]);
        uint32_t first_kind = CALL(Card_Kind, (&Fusion_Needed)[0]);
        CALL(Event_Post, side | EVENT_FUSION_CARDS, first_kind, second_kind, third_kind);

        uint32_t fusion_kind = CALL(Card_Kind, Discard_Left >> 8);
        CALL(Event_Post, side | EVENT_SHOW_FUSION, fusion_kind, 0, 0);

        uint32_t entry = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, player, entry, 1, 1, 0xc, player);
        return 0x61;
    }

    case 0x64: {
        uint32_t left = Discard_Left;
        if (((left >> 2) & 0x03000000) == (left & 0x03000000)) {
            for (uint32_t i = (left >> 24) & 3; i != 0; i--) {
                uint16_t picked = (&Fusion_Chosen)[i - 1];
                uint32_t from = (picked & 0x8000) ? PLACE_HAND : PLACE_MONSTER;
                CALL(Event_Post, side | 0x59, from, picked & 0xff, 0);
            }
        }

        if ((Discard_Left & 0x0c000000) == 0)
            return 0x63;

        uint32_t word = Discard_Left;
        uint32_t next = Fusion_CountDown(word);
        uint32_t cur = (next >> 26) & 3;
        uint16_t picked = (&Fusion_Chosen)[cur];
        Discard_Left = next;

        if ((picked & 0x8000) == 0) {
            if (picked & 0x4000) {
                uint32_t index = picked & 0xff;
                CALL(Event_Post, side | 0x5a, PLACE_MONSTER, index, 0);

                uint32_t spot = (Discard_Left >> 26) & 3;
                (&Fusion_Needed)[spot] = PLACE_OF(player, index)->card.id;

                if ((uint16_t)CALL(Card_Kind, effect->id) != KIND_FUSION_GATE) {
                    CALL(Place_UseAsMaterial, player, index);
                    return 0x64;
                }
                CALL(Place_BanishBy, effect, player, index, 0x10);
            }
            return 0x64;
        }

        uint32_t index = picked & 0xff;
        for (uint32_t i = 0; i < cur; i++) {
            uint16_t other = (&Fusion_Chosen)[i];
            if ((other & 0x8000) != 0 && index < (other & 0xff))
                (&Fusion_Chosen)[i] = other - 1;
        }

        CALL(Event_Post, side | 0x5a, PLACE_HAND, index, 0);
        CALL(Player_PayChainEnergy, player);

        uint32_t spot = (Discard_Left >> 26) & 3;
        (&Fusion_Needed)[spot] = PLAYER_OF(player)->hand[index].id;

        if ((uint16_t)CALL(Card_Kind, effect->id) == KIND_FUSION_GATE) {
            uint32_t card = CALL(Card_At, player, PLACE_HAND, index);
            CALL(Card_Banish, player, card, 0x10);
        } else {
            uint32_t card = CALL(Card_At, player, PLACE_HAND, index);
            CALL(Hand_SendToGrave, player, card, 0x20);
        }
        return 0x64;
    }

    case 0x7d: {
        if (Input_Pressed & INPUT_CANCEL) {
            CALL(PlaceMarks_ClearBusy);
            return 0x7e;
        }

        uint32_t pickable = PICK_HAND | PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE;
        if (CALL(Pick_ClickedOn, pickable) == 0)
            return 0x7d;

        uint32_t word;
        if (Cursor_Place == PLACE_MONSTER) {
            word = (&Place_Card)[Cursor_Index * 0x24 + player * 0x351];
        } else {
            if (Cursor_Place != PLACE_HAND)
                return 0x7d;
            word = (&Player_Hand)[Cursor_Index + player * 0x351];
        }
        uint32_t id = word & 0xfff;
        uint32_t serial = ((word >> 24 & 0x7f) * 2) + (word >> 12 & 1);

        if (CALL(Card_IsProhibited, id, serial) != 0)
            return 0x7d;
        if (id == 0)
            return 0x7d;

        int32_t r;
        int b;
        uint32_t u8, u7, u6;
        uint32_t item = id;

        r = (int32_t)CALL(Fusion_StillNeeds, item);
        b = (r != 0);

        r = (int32_t)CALL(Card_IsFusionSubstitute, item);
        if (r != 0)
            b = ((Discard_Left & 0xf0000000u) == 0u);

        {
            uint32_t mode = Cursor_Place;
            uint32_t cur = (Discard_Left >> 26) & 3u;
            if (mode == 0u) {
                (&Fusion_Chosen)[cur] =
                    (uint16_t)(Cursor_Index | 0x4000u);
            } else if (mode == 0xbu) {
                (&Fusion_Chosen)[cur] =
                    (uint16_t)(Cursor_Index | 0x8000u);
            }
        }

        u8 = (Discard_Left >> 26) & 3u;
        u6 = u8 + 1u;
        u7 = (Discard_Left >> 24) & 3u;

        if (u6 < u7) {
            uint32_t cnt = u7 - u6;
            uint32_t j = u6;
            do {
                if ((&Fusion_Chosen)[j] ==
                    (&Fusion_Chosen)[u8]) {
                    b = 0;
                }
                j++;
                cnt--;
            } while (cnt != 0);
        }

        r = (int32_t)CALL(Field_FindFreeZone, player);
        {
            uint32_t fcur = Discard_Left;
            if ((r < 0) &&
                (((fcur >> 26) & 3u) == (((fcur >> 24) & 3u) - 1u))) {
                if (Cursor_Place != 0u)
                    return 0x7d;
                r = (int32_t)CALL(Zone_IsUsable,
                                        Cursor_Player,
                                        Cursor_Index);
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
            uint32_t f2 = Discard_Left;
            Discard_Left =
                ((f2 & 0xf0000000u) + 0x10000000u) ^ (f2 & 0x0fffffffu);
        }

        CALL(PlaceMarks_AddFusion, player,
                   Cursor_Place,
                   Cursor_Index);

        if ((Discard_Left & 0x0c000000u) == 0u) {
            uint32_t f3 = Discard_Left;
            Discard_Left =
                ((f3 & 0x03000000u) << 2) | (f3 & 0xf3ffffffu);
            return 0x64;
        }
        goto common_decrement;
    }

    case 0x7e:
        break;

    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, effect->id);
        CALL(Selection_Open, player, 6, (uint16_t)kind, 0);
        return 0x7e;
    }

    case 0x80: {
        int32_t can = (int32_t)CALL(CanUse_Polymerization, effect, cause, 0);
        if (can == 0)
            return 0;

        if (!Computer_Plays(player)) {
            CALL(Dialog_SetText, 0x5b);
            return 0x7f;
        }

        uint32_t pick = ((uint32_t)can & 0xffff0000) | effect->id;
        return (int32_t)CALL(Cpu_PickCard, player, pick, 0) < 0 ? 0 : 0x7e;
    }

    default:
        return 0;
    }

    {
        uint32_t ptr = CALL(Table_GetEntry);
        uint32_t got = *(uint32_t *)(uintptr_t)ptr;
        uint32_t old = Discard_Left;

        Discard_Left =
            ((got & 0xfffu) << 8) | (old & 0xff0000ffu);

        if ((int32_t)CALL(Fusion_CanMake, player,
                                Discard_Left >> 8,
                                ADDR(Fusion_Chosen)) == 0) {
            return 0;
        }

        {
            uint32_t n = CALL(Fusion_CountMaterials,
                                    Discard_Left >> 8) & 3u;
            uint32_t old2 = Discard_Left;
            Discard_Left =
                (n << 26) | (n << 24) | (old2 & 0x00ffffffu);

            if (((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3u) >> player) & 1u) != 0u)
                return 0x64;

            if (n == 2u)
                CALL(Dialog_SetText, 0x5cu);
            else if (n == 3u)
                CALL(Dialog_SetText, 0x5du);

            {
                uint32_t cnt = (Discard_Left >> 24) & 3u;
                uint32_t i;
                for (i = 0; i < cnt; i++) {
                    uint16_t st = (&Fusion_Chosen)[i];
                    uint16_t val = 0;

                    if ((st & 0x8000u) != 0u) {
                        val = (uint16_t)((&Player_Hand)[
                                  player * 0x351u + (uint32_t)(st & 0xffu)] & 0xfffu);
                    }
                    if ((st & 0x4000u) != 0u) {
                        val = (uint16_t)((&Place_Card)[
                                  (uint32_t)(st & 0xffu) * 0x24u + player * 0x351u] & 0xfffu);
                    }
                    (&Fusion_Needed)[i] = val;
                }
            }
        }
    }

common_decrement:
    {
        uint32_t f = Discard_Left;
        Discard_Left =
            f ^ (((((f & 0xfc000000u) - 1u) ^ f)) & 0x0c000000u);
    }
    return 0x7d;
}
