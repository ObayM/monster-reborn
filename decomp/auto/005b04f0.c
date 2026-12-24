#include "../decomp.h"

/* Checks a computed state; when that returns -1, returns a random value using a byte from one of two table entries. */
GAME_FN(0x5b04f0, CDECLCALL, int32_t, sub_5b04f0, (uint32_t param_1)) {
    uint32_t r = CALL_CDECL(0x5b0420, 0x1u - param_1);
    if (r == 0xffffffffu) {
        uint32_t idx = (0xffffffffu - param_1) & 1u;
        uint32_t n = *(uint8_t *)(0x00a55d68u + idx * 0x0d44u);
        return (int32_t)CALL_CDECL(0x5bddb0, n);
    }
    return (int32_t)r;
}
