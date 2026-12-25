#include "../decomp.h"

/* checks whether a card passes the condition flags in global Duel_Flags; returns 0 or 1 */
GAME_FN(0x598c40, CDECLCALL, uint32_t, sub_598c40, (uint32_t param_1, int32_t param_2, uint32_t param_3)) {
    uint32_t res = 0;
    uint32_t flags;

    if ((uint16_t)CALL(Card_Type, param_3) == 0x15) {
        if (GAME_VAR(uint32_t, Duel_Flags) & 8) res = 1;
    } else {
        if (param_2 <= 4) {
            if (CALL(Card_IsSpecial_567620, param_3, 0xffffffff) != 0 && (GAME_VAR(uint32_t, Duel_Flags) & 0x20)) {
                return 1;
            }
            return 0;
        }
        if (GAME_VAR(uint32_t, Duel_Flags) & 4) res = 1;
    }

    if ((uint16_t)CALL(Card_SpellIcon, param_3) == 3 ||
        CALL(sub_598b50, param_1, param_2, param_3) != 0) {
        flags = GAME_VAR(uint32_t, Duel_Flags);
        if ((flags & 0x10) || (flags & 0x10000)) res = 1;
    }

    if ((uint16_t)CALL(Card_Kind, param_3) == 0x409) {
        if (CALL(Field_CountActiveBoth, 0x2ef) == 0) res = 0;
    }

    {
        uint32_t t = (uint16_t)CALL(Card_SpellIcon, param_3);
        int set = 0;
        if (t == 2) {
            if (GAME_VAR(uint32_t, Duel_Flags) & 0x20000) set = 1;
        } else if (t == 4) {
            uint32_t u = (uint16_t)CALL(Card_Type, param_3);
            if (u == 0x15) {
                if (GAME_VAR(uint32_t, Duel_Flags) & 0x80000) set = 1;
            } else if (u == 0x16) {
                if (GAME_VAR(uint32_t, Duel_Flags) & 0x40000) set = 1;
            }
        }
        if (set) res = 1;
    }

    if ((uint16_t)CALL(Card_Kind, param_3) == 0x603) res = 0;
    return res;
}
