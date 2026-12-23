#include "../decomp.h"

/* if neither of two state checks is active, forwards (a, b, 0) to the callback stored at 0x5da3ec */
GAME_FN(0x403cb0, CDECLCALL, uint32_t, sub_403cb0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t r;

    r = CALL_CDECL(0x44b9b0);
    if (r != 0) {
        return r;
    }
    r = CALL_CDECL(0x44b980);
    if (r != 0) {
        return r;
    }
    return CALL_CDECL(GAME_VAR(uint32_t, 0x5da3ec), param_1, param_2, 0);
}
