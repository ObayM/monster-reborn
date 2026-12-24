#include "../decomp.h"

/* checks whether a card/selection is valid on the current side using several game state queries */
GAME_FN(0x5807f0, CDECLCALL, uint32_t, sub_5807f0_5807f0, (uint8_t *param_1)) {
    if (CALL_CDECL(0x570bb0, param_1[2] & 1) == 0)
        return 0;

    if (CALL_CDECL(0x5709d0, param_1[2] & 1, 0x60f) != 0) {
        uint32_t r = CALL_CDECL(0x569d50, param_1[2] & 1);
        return (int32_t)r > 0;
    }

    uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)param_1, 0);
    uint32_t r = CALL_CDECL(0x599e30, param_1[2] & 1, id, 0);
    return (int32_t)r > 0;
}
