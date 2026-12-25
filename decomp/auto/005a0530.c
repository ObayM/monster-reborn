#include "../decomp.h"

/* 2 flip summon, 4 attack, 8 use its effect, 0x20 to defense position, 0x40 to attack position */
GAME_FN(0x5a0530, CDECLCALL, uint32_t, Monster_GetActions, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t ret = 0;
    uint32_t side = param_2 & 1;
    uint32_t off = param_3 * 0x90 + side * 0xd44;

    if (param_2 == (((uint8_t)~Duel_Seats) & 1)) {
        uint16_t buf[10];
        uint32_t d, v, r;
        if (CALL(Card_IsMonster, param_1) == 0) return 0;
        if ((FIELD(uint8_t, ADDR(Place_Flags), off) & 2) == 0) return 0;
        if (CALL(Card_IsInSet, param_1 & 0xffff) == 0) return 0;
        buf[0] = (uint16_t)param_1;
        buf[1] = 0; buf[2] = 0; buf[3] = 0; buf[4] = 0;
        buf[5] = 0; buf[6] = 0; buf[7] = 0; buf[8] = 0; buf[9] = 0;
        d = FIELD(uint32_t, ADDR(Place_Card), off);
        v = ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2;
        buf[1] = (uint16_t)((param_2 & 1) | ((0x2800 | (param_3 & 0x1f)) << 1));
        buf[2] = (uint16_t)((v << 5) & 0x1fe0);
        CALL(Hint_Set, 4);
        r = CALL(Effect_CanUseFaceUp, buf, 0);
        if (r != 0) return 8;
        return 0;
    }

    switch ((Duel_Phase >> 1) & 7) {
    case 1: {
        uint32_t id;
        if ((FIELD(uint8_t, ADDR(Place_Flags), off) & 2) == 0) return 0;
        id = CALL(Card_Kind, param_1) & 0xffff;
        if (id != 0x1a0 && id != 0x243) return 0;
        if (CALL(Place_CanUseFaceUp, param_2, param_3, param_1 & 0xffff) != 0) return 8;
        return 0;
    }
    case 2:
    case 4: {
        uint32_t d = FIELD(uint32_t, ADDR(Place_Card), off);
        uint32_t v = ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2;
        if (CALL(Card_IsProhibited, param_1 & 0xffff, v) != 0) {
            if (param_2 == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
                CALL(Hint_Set, 0x10);
            }
        } else if (CALL(Monster_CanChangePosition, param_2, param_3) != 0) {
            uint32_t w = FIELD(uint16_t, ADDR(Place_Flags), off);
            if (w & 2) {
                ret = (w & 1) ? 0x40 : 0x20;
            } else {
                if ((w & 1) == 0) ret = 0x20;
                if (CALL(Player_CanNormalSummon, param_2) != 0) {
                    ret |= 2;
                    if (CALL(Card_IsToon, param_1) != 0) {
                        if (CALL(Player_CanSpecialSummon, param_2) == 0 || CALL(Player_HasToonWorld, param_2) == 0) {
                            ret &= 0xfffd;
                        }
                    }
                }
            }
        }
        if ((FIELD(uint8_t, ADDR(Place_Flags), off) & 2) != 0) {
            if (CALL(Monster_CanUseEffect, param_1, param_2, param_3) != 0) {
                return ret | 8;
            }
        }
        return ret;
    }
    case 3: {
        uint32_t mask = FIELD(uint16_t, ADDR(Player_Attacked), side * 0xd44);
        if (((1u << (param_3 & 31)) & mask) == 0) {
            CALL(Hint_Set, 7);
            if (CALL(Monster_CanAttack, param_2, param_3, 1) != 0) return 4;
        } else {
            CALL(Hint_Set, 8);
        }
        return 0;
    }
    }
    return 0;
}
