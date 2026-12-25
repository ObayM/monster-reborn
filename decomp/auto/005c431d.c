#include "../decomp.h"

/* tests bit 0x20 of a per-index attribute byte, or delegates to a resolver when the table is inactive */
GAME_FN(0x5c431d, CDECLCALL, uint32_t, sub_5c431d, (uint32_t param_1)) {
    if (GAME_VAR(int32_t, 0x5f11f4) > 1) {
        return CALL(Char_GetTypeMask, param_1, 0x20);
    }
    uint32_t table = GAME_VAR(uint32_t, 0x5f0fe8);
    uint8_t b = *(uint8_t *)(table + param_1 * 2);
    return (uint32_t)b & 0x20;
}
