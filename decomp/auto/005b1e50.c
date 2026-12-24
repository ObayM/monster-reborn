#include "../decomp.h"

/* checks a global state flag and object bit, then tests player/slot availability */
GAME_FN(0x5b1e50, CDECLCALL, uint32_t, sub_5b1e50_5b1e50, (uint8_t *param_1)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa577fa);
    uint32_t objBit = param_1[2] & 1;
    uint32_t globalBit = flags & 1;

    if (globalBit == 1 - objBit && (flags & 0xe) == 0) {
        if (!((int32_t)CALL_CDECL(0x5afe90, objBit) > 0)) {
            uint32_t newObjBit = param_1[2] & 1;
            uint32_t player = 1 - newObjBit;
            if (CALL_CDECL(0x569d90, player, 1, 1) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
