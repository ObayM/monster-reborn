#include "../decomp.h"

/* validates a candidate key against an object's state and returns a derived code */
GAME_FN(0x57bca0, CDECLCALL, uint32_t, sub_57bca0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t hi = (param_2 >> 8) & 0xff;
    uint32_t lo = param_2 & 0xff;
    if (hi > 4) {
        return 0;
    }
    if (((uint32_t)param_1[2] & 1) != lo) {
        return 0;
    }
    if (CALL(Place_CanBeTargeted, lo, hi) == 0) {
        return 0;
    }
    if ((uint16_t)param_2 == *(uint16_t *)(param_1 + 0x12)) {
        return 0;
    }
    return CALL(Monster_CanFight,
                      (uint32_t)param_1[0x10],
                      (uint32_t)param_1[0x11],
                      (uint32_t)param_1[0x12],
                      (uint32_t)(*(uint16_t *)(param_1 + 0x12) >> 8) & 0xff);
}
