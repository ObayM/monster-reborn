#include "../decomp.h"

GAME_FN(0x58f7e0, CDECLCALL, uint32_t, Run_BiteShoes, (uint8_t *base)) {
    if (CALL(Effect_TargetIsThere, base, 0, 0) != 0) {
        uint32_t v = CALL(Effect_GetTarget, base, 0);
        uint32_t lo = v & 0xff;
        uint32_t hi = (v >> 8) & 0xff;
        uint32_t ret = CALL(Effect_SwitchPosition, base, lo, hi, 0, 0);
        return ret & 0xffff0000u;
    }
    return 0;
}
