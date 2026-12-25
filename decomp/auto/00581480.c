#include "../decomp.h"

/* Returns whether the selection/check succeeds, failing early if game state 0x47f is active */
GAME_FN(0x581480, CDECLCALL, uint32_t, sub_581480, (uint8_t *param_1, uint32_t param_2, uint32_t param_3)) {
    (void)param_2;
    if (CALL(Field_CountActiveBoth, 0x47f) != 0) {
        return 0;
    }

    uint32_t target = 0;
    if (param_3 != 0) {
        target = *(uint16_t *)param_1;
    }

    uint32_t side = param_1[2] & 1;
    uint32_t result = CALL(Hand_HasEnough, side, 2, target, 0, 0);
    return result != 0;
}
