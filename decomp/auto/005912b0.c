#include "../decomp.h"

GAME_FN(0x5912b0, CDECLCALL, uint32_t, Run_Spiritualism, (uint8_t *base)) {
    if (CALL(Effect_TargetIsThere, base, 0, 0) == 0) {
        return 0;
    }

    uint32_t v = CALL(Effect_GetTarget, base, 0);
    uint32_t lo = v & 0xff;
    uint32_t hi = (v >> 8) & 0xff;
    uint32_t result = CALL(Place_ReturnToHandBy, base, lo, hi);
    return result & 0xffff0000u;
}
