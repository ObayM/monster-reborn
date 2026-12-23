#include "../decomp.h"

/* calls a callback unless either of two state checks is active */
GAME_FN(0x403bc0, CDECLCALL, uint32_t, sub_403bc0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t r = CALL_CDECL(0x44b9b0);
    if (r != 0) {
        return r;
    }
    r = CALL_CDECL(0x44b980);
    if (r != 0) {
        return r;
    }
    return CALL_CDECL(GAME_VAR(uint32_t, 0x5da3d8), param_1, param_2, 0);
}
