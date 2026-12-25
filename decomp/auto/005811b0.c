#include "../decomp.h"

/* Checks whether a unit's flags match the current side and queries its availability */
GAME_FN(0x5811b0, CDECLCALL, uint32_t, sub_5811b0, (uint32_t param_1)) {
    uint16_t flags = *(const uint16_t *)(param_1 + 2);

    if ((flags & 0xfc0) == 0x480) {
        uint32_t global = GAME_VAR(uint32_t, Battle_State);
        uint32_t side = global & 1;

        if (side == 1 - (flags & 1)) {
            uint32_t idx = ((global & 0xffff) >> 8) & 7;
            if (CALL(Place_CanBeTargeted, side, idx) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
