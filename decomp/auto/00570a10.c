#include "../decomp.h"

/* returns true if the value at table[(p&1)] exceeds 500 * Func_5699c0(0x436), unless 0x56b440 returns nonzero */
GAME_FN(0x570a10, CDECLCALL, uint32_t, sub_570a10, (uint32_t param_1, uint32_t param_2)) {
    int32_t r = (int32_t)CALL_CDECL(0x56b440, param_2, 0xffffffff);
    if (r != 0) {
        return 0;
    }
    int32_t v = (int32_t)CALL_CDECL(0x5699c0, 0x436);
    int32_t limit = v * 500;
    uint32_t idx = (param_1 & 1) * 849;
    int32_t val = (int32_t)(uint32_t)*(uint16_t *)(0xa55d64 + idx * 4);
    return val > limit ? 1 : 0;
}
