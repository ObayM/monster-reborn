#include "../decomp.h"

GAME_FN(0x592b50, CDECLCALL, uint32_t, Effect_HasTarget, (uint32_t list, uint32_t lo, uint32_t hi)) {
    uint16_t w = *(const uint16_t *)(list + 4);
    if ((w & 0xe000) == 0) {
        return 0;
    }
    uint32_t target = ((hi & 0xff) << 8) | (lo & 0xff);
    for (int32_t i = 0; i < *(const uint16_t *)(list + 4) >> 13; i++) {
        if (CALL(Effect_GetTarget, list, (uint32_t)i) == target) {
            return 1;
        }
    }
    return 0;
}
