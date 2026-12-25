#include "../decomp.h"

/* Computes a bitmask of allowed actions (0x8/0x10 flags) for card p1 on side p2, logging a reason code via sub_45e240 when blocked */
GAME_FN(0x5a02a0, CDECLCALL, uint32_t, sub_5a02a0, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t ebx = 0;
    uint32_t ebp;
    uint32_t t;
    uint32_t mode;
    uint32_t arg;

    if (p2 == (uint32_t)((uint8_t)~GAME_VAR(uint8_t, Duel_Seats) & 1)) {
        return 0;
    }
    ebp = p1 & 0xffff;
    if (CALL(Card_IsProhibited, ebp, 0xffffffff) != 0) {
        if (p2 == (GAME_VAR(uint32_t, Duel_Seats) & 1)) {
            CALL(sub_45e240, 0x10);
        }
        return 0;
    }
    if (CALL(Player_CanPayChainEnergy, p2, ebp) == 0) {
        if (p2 == (GAME_VAR(uint32_t, Duel_Seats) & 1)) {
            CALL(sub_45e240, 0x17);
        }
        return 0;
    }
    mode = (GAME_VAR(uint8_t, 0xa577fa) >> 1) & 7;
    if (mode == 3) {
        t = CALL(Card_Type, p1) & 0xffff;
        if (t == 0x15) {
            arg = 0xf;
        } else if (t == 0x16) {
            if ((CALL(Card_SpellIcon, p1) & 0xffff) == 5) goto L47a;
            arg = 5;
        } else {
            arg = 6;
        }
        CALL(sub_45e240, arg);
    } else if (mode == 2 || mode == 4) {
        t = CALL(Card_Type, p1) & 0xffff;
        if (t == 0x15) {
            if (CALL(Field_HasRoomForSpell, p2, p1) != 0) {
                ebx = 0x10;
                goto L47a;
            }
            CALL(sub_45e240, 0xc);
        } else if (t == 0x16) {
            if (CALL(Field_HasRoomForSpell, p2, p1) == 0) {
                CALL(sub_45e240, 0xc);
            } else {
                if (CALL(sub_57edd0, p2, p3, ebp) != 0) {
                    ebx = 8;
                }
                ebx |= 0x10;
                if (CALL(sub_5685c0, ebp) != 0) {
                    ebx &= 0xffef;
                }
            }
        } else {
            int log = 0;
            if (CALL(Card_IsSpecialSummonOnly, p1) != 0) {
                arg = 0xd;
                log = 1;
            } else if ((GAME_VAR(uint32_t, Player_State + (p2 & 1) * 0xd44) & 0x20000) != 0) {
                arg = 2;
                log = 1;
            }
            if (log) {
                CALL(sub_45e240, arg);
                ebx = CALL(CanActivate_5aae00, p2, p1);
            } else {
                ebx = CALL(Card_CheckPlayable_5aab90, p2, p1);
                ebx |= CALL(CanActivate_5aae00, p2, p1);
            }
            if (CALL(Card_IsSpecialId_5682d0, ebp) != 0) {
                if (CALL(sub_57edd0, p2, p3, ebp) != 0) {
                    ebx |= 8;
                }
            }
        }
    }
L47a:
    if ((((GAME_VAR(uint8_t, 0xa577fa) ^ GAME_VAR(uint8_t, Duel_Seats)) & 1) == 0)
        && (CALL(Card_Type, p1) & 0xffff) == 0x16
        && (CALL(Card_SpellIcon, p1) & 0xffff) == 5
        && CALL(Field_HasRoomForSpell, p2, p1) != 0
        && CALL(sub_57edd0, p2, p3, ebp) != 0) {
        ebx |= 8;
    }
    if ((CALL(Card_Type, p1) & 0xffff) == 0x16 && (ebx & 8) != 0
        && CALL(Field_CountActiveBoth, 0x49c) != 0) {
        ebx &= 0xfff7;
    }
    if (CALL(Card_IsMonster, p1) == 0 && CALL(Player_HasMark, p2, 0x520) != 0) {
        ebx &= 0xffe7;
    }
    return ebx & 0xffff;
}
