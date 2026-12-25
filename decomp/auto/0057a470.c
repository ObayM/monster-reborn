#include "../decomp.h"

/* checks two conditions on a paired value; returns whether the low/high bytes pass a lookup */
GAME_FN(0x57a470, CDECLCALL, uint32_t, Pair_Check, (uint32_t param_1, uint32_t param_2)) {
    if (CALL(Equip_FitsMonster, param_1, param_2) == 0) {
        return 0;
    }
    uint32_t low = param_2 & 0xff;
    uint32_t high = (param_2 >> 8) & 0xff;
    uint32_t result = CALL(Place_CanBeTargeted, low, high);
    return result != 0;
}
