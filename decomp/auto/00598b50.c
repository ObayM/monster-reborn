#include "../decomp.h"

/* checks whether card param_3 qualifies for zone param_2 on side param_1 (flag test on per-side zone table) */
GAME_FN(0x598b50, CDECLCALL, uint32_t, sub_598b50, (uint32_t param_1, int32_t param_2, int32_t param_3)) {
    uint32_t id;
    uint32_t off;
    if (param_3 == 0) return 0;
    if (param_2 >= 5 && param_2 < 10) {
        if (CALL(Card_IsMonster, param_3) != 0) return 1;
    }
    off = (param_1 & 1) * 0xd44 + (uint32_t)param_2 * 0x90;
    if ((CALL(Card_SpellIcon, param_3) & 0xffff) == 3) {
        if (param_2 <= 4) return 0;
        if (param_2 > 10) return 1;
        return (GAME_VAR(uint8_t, Place_Flags + off) >> 1) & 1;
    }
    id = CALL(Card_Kind, param_3) & 0xffff;
    if (id == 0x28a || id == 0x291 || id == 0x4ea) {
        if (param_2 >= 5 && param_2 < 10) {
            if ((GAME_VAR(uint8_t, Place_Flags + off) & 2) != 0 &&
                (GAME_VAR(uint8_t, Place_State + off) & 2) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
