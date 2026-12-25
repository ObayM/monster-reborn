#include "../decomp.h"

GAME_FN(0x59dc50, CDECLCALL, uint32_t, Effect_IsTarget, (uint16_t *card, uint32_t param_2, uint32_t param_3)) {
    uint32_t fn;
    uint32_t packed;
    int32_t idx;

    if (card == 0) {
        return 0;
    }
    idx = (int32_t)CALL(Effect_Find, (uint32_t)*card);
    if (idx < 0) {
        return 1;
    }
    fn = FIELD(uint32_t, (void *)ADDR(Effect_TargetFn), (uint32_t)idx * 0x18u);
    if (fn == 0) {
        return 1;
    }
    packed = ((param_3 & 0xffu) << 8) | (param_2 & 0xffu);
    return CALL_CDECL(fn, (uint32_t)card, packed);
}
