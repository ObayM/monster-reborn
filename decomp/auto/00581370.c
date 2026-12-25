#include "../decomp.h"

/* Returns whether the selected side is active for the required game state. */
GAME_FN(0x581370, CDECLCALL, uint32_t, sub_581370, (uint8_t *param1, uint32_t param2, uint32_t param3)) {
    uint32_t side;
    uint32_t count;

    (void)param2;
    if (param3 != 0) {
        return 0;
    }
    if ((GAME_VAR(uint8_t, 0xa577fa) & 0x0e) != 2) {
        return 0;
    }

    side = param1[2] & 1;
    count = CALL(CountActiveSlots_569d50, side);
    if ((int32_t)count > 0) {
        return 1;
    }

    side = 1 - (param1[2] & 1);
    count = CALL(CountActiveSlots_569d50, side);
    return ((int32_t)count > 0) ? 1 : 0;
}
