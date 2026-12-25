#include "../decomp.h"

/* checks whether an entity has a valid/available pair of active slots */
GAME_FN(0x5b5d60, CDECLCALL, uint32_t, sub_5b5d60, (uint32_t param_1)) {
    uint32_t side = *(uint8_t *)(param_1 + 2) & 1;
    uint32_t r = CALL(sub_5a0dd0, side);
    if (r != 0) {
        r = CALL(CountActiveSlots_569d50, 1 - side);
        if (r == 0) {
            return 1;
        }
    }
    return 0;
}
