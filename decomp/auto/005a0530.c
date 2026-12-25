#include "../types/duel.h"

/* 2 flip summon, 4 attack, 8 use its effect, 0x20 to defense position, 0x40 to attack position */
GAME_FN(0x5a0530, CDECLCALL, uint32_t, Monster_GetActions, (uint32_t card_word, uint32_t player, uint32_t place)) {
    uint32_t ret = 0;
    uint32_t side = player & 1;
    uint32_t off = place * 0x90 + side * 0xd44;

    if (player == (((uint8_t)~Duel_Seats) & 1)) {
        uint16_t buf[10];
        uint32_t card, serial;
        if (CALL(Card_IsMonster, card_word) == 0) return 0;
        if ((FIELD(uint8_t, ADDR(Place_Flags), off) & 2) == 0) return 0;
        if (CALL(Card_IsInSet, card_word & 0xffff) == 0) return 0;
        buf[0] = (uint16_t)card_word;
        buf[1] = 0; buf[2] = 0; buf[3] = 0; buf[4] = 0;
        buf[5] = 0; buf[6] = 0; buf[7] = 0; buf[8] = 0; buf[9] = 0;
        card = FIELD(uint32_t, ADDR(Place_Card), off);
        serial = ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
        buf[1] = (uint16_t)((player & 1) | ((0x2800 | (place & 0x1f)) << 1));
        buf[2] = (uint16_t)((serial << 5) & 0x1fe0);
        CALL(Hint_Set, 4);
        if (CALL(Effect_CanUseFaceUp, buf, 0) != 0) return 8;
        return 0;
    }

    switch ((Duel_Phase >> 1) & 7) {
    case PHASE_STANDBY: {
        uint32_t kind;
        if ((FIELD(uint8_t, ADDR(Place_Flags), off) & 2) == 0) return 0;
        kind = CALL(Card_Kind, card_word) & 0xffff;
        if (kind != KIND_BLAST_JUGGLER && kind != KIND_MILLA_THE_TEMPORAL_MAGICIAN) return 0;
        if (CALL(Place_CanUseFaceUp, player, place, card_word & 0xffff) != 0) return 8;
        return 0;
    }
    case PHASE_MAIN1:
    case PHASE_MAIN2: {
        uint32_t card = FIELD(uint32_t, ADDR(Place_Card), off);
        uint32_t serial = ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
        if (CALL(Card_IsProhibited, card_word & 0xffff, serial) != 0) {
            if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
                CALL(Hint_Set, 0x10);
            }
        } else if (CALL(Monster_CanChangePosition, player, place) != 0) {
            uint32_t flags = FIELD(uint16_t, ADDR(Place_Flags), off);
            if (flags & 2) {
                ret = (flags & 1) ? 0x40 : 0x20;
            } else {
                if ((flags & 1) == 0) ret = 0x20;
                if (CALL(Player_CanNormalSummon, player) != 0) {
                    ret |= 2;
                    if (CALL(Card_IsToon, card_word) != 0) {
                        if (CALL(Player_CanSpecialSummon, player) == 0 || CALL(Player_HasToonWorld, player) == 0) {
                            ret &= 0xfffd;
                        }
                    }
                }
            }
        }
        if ((FIELD(uint8_t, ADDR(Place_Flags), off) & 2) != 0) {
            if (CALL(Monster_CanUseEffect, card_word, player, place) != 0) {
                return ret | 8;
            }
        }
        return ret;
    }
    case PHASE_BATTLE: {
        uint32_t attacked = FIELD(uint16_t, ADDR(Player_Attacked), side * 0xd44);
        if (((1u << (place & 31)) & attacked) == 0) {
            CALL(Hint_Set, 7);
            if (CALL(Monster_CanAttack, player, place, 1) != 0) return 4;
        } else {
            CALL(Hint_Set, 8);
        }
        return 0;
    }
    }
    return 0;
}
