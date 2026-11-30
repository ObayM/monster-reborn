#include "../decomp.h"

/* compares values from two helper calls; returns 2, 0 or -2 (0xfffffffe) */
GAME_FN(0x5afe90, CDECLCALL, uint32_t, sub_5afe90_5afe90, (int32_t param_1)) {
    int32_t orig = param_1;
    int32_t local_c, local_8, local_4;
    int32_t m;
    CALL_CDECL(0x5aff10, 1 - orig, &param_1, &local_c, 1);
    CALL_CDECL(0x5aff10, orig, &local_8, &local_4, 0);
    if (local_c < param_1) {
        local_c = param_1;
    }
    if (local_8 > local_c) {
        return 2;
    }
    m = (local_8 > local_4) ? local_8 : local_4;
    return (uint32_t)(((param_1 <= m) ? 1 : 0) - 1) & 0xfffffffeu;
}
