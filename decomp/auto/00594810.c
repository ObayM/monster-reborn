#include "../decomp.h"

/* dispatches based on a flag bit and forwards the 64-bit result */
GAME_FN(0x594810, CDECLCALL, uint64_t, sub_594810, (uint32_t arg1, uint32_t arg2)) {
    uint32_t selector = ((uint32_t)GAME_VAR(uint8_t, 0x00a54e5c) >> 1) & 3u;
    uint32_t shift = (uint32_t)*(uint8_t *)(arg1 + 2u) & 1u;

    if (((selector >> (shift & 31u)) & 1u) != 0) {
        return CALL_CDECL64(0x5b3fa0, arg1, arg2, 0x3ab);
    }
    return CALL_CDECL64(0x593440, arg1, arg2);
}
