#include "../types/duel.h"

/* what may be done with a hand card: 8 activate, 0x10 set, the others as in Monster_CheckSummon */
GAME_FN(0x5a02a0, CDECLCALL, uint32_t, Hand_GetActions, (uint32_t card, uint32_t player, uint32_t hand_index)) {
    uint32_t actions = 0;
    uint32_t id;
    uint32_t type;
    uint32_t phase;
    uint32_t hint;

    if (player == (uint32_t)((uint8_t)~Duel_Seats & 1)) {
        return 0;
    }
    id = card & 0xffff;
    if (CALL(Card_IsProhibited, id, 0xffffffff) != 0) {
        if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
            CALL(Hint_Set, 0x10);
        }
        return 0;
    }
    if (CALL(Player_CanPayChainEnergy, player, id) == 0) {
        if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
            CALL(Hint_Set, 0x17);
        }
        return 0;
    }
    phase = (Duel_Phase >> 1) & 7;
    if (phase == 3) {
        type = CALL(Card_Type, card) & 0xffff;
        if (type == TYPE_TRAP) {
            hint = 0xf;
        } else if (type == TYPE_SPELL) {
            if ((CALL(Card_SpellIcon, card) & 0xffff) == 5) goto L47a;
            hint = 5;
        } else {
            hint = 6;
        }
        CALL(Hint_Set, hint);
    } else if (phase == 2 || phase == 4) {
        type = CALL(Card_Type, card) & 0xffff;
        if (type == TYPE_TRAP) {
            if (CALL(Field_HasRoomForSpell, player, card) != 0) {
                actions = 0x10;
                goto L47a;
            }
            CALL(Hint_Set, 0xc);
        } else if (type == TYPE_SPELL) {
            if (CALL(Field_HasRoomForSpell, player, card) == 0) {
                CALL(Hint_Set, 0xc);
            } else {
                if (CALL(Hand_CanUseCard, player, hand_index, id) != 0) {
                    actions = 8;
                }
                actions |= 0x10;
                if (CALL(Card_IsUnplayable, id) != 0) {
                    actions &= 0xffef;
                }
            }
        } else {
            int hinted = 0;
            if (CALL(Card_IsSpecialSummonOnly, card) != 0) {
                hint = 0xd;
                hinted = 1;
            } else if ((GAME_VAR(uint32_t, ADDR(Player_State) + (player & 1) * 0xd44) & 0x20000) != 0) {
                hint = 2;
                hinted = 1;
            }
            if (hinted) {
                CALL(Hint_Set, hint);
                actions = CALL(Summon_CheckSpecial, player, card);
            } else {
                actions = CALL(Summon_CheckNormal, player, card);
                actions |= CALL(Summon_CheckSpecial, player, card);
            }
            if (CALL(Card_HasHandEffect, id) != 0) {
                if (CALL(Hand_CanUseCard, player, hand_index, id) != 0) {
                    actions |= 8;
                }
            }
        }
    }
L47a:
    if ((((Duel_Phase ^ Duel_Seats) & 1) == 0)
        && (CALL(Card_Type, card) & 0xffff) == TYPE_SPELL
        && (CALL(Card_SpellIcon, card) & 0xffff) == 5
        && CALL(Field_HasRoomForSpell, player, card) != 0
        && CALL(Hand_CanUseCard, player, hand_index, id) != 0) {
        actions |= 8;
    }
    if ((CALL(Card_Type, card) & 0xffff) == TYPE_SPELL && (actions & 8) != 0
        && CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE) != 0) {
        actions &= 0xfff7;
    }
    if (CALL(Card_IsMonster, card) == 0 && CALL(Player_HasMark, player, KIND_COLD_WAVE) != 0) {
        actions &= 0xffe7;
    }
    return actions & 0xffff;
}
