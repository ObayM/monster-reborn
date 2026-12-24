#include "../decomp.h"

/* runs a callback with (a, b, 0) unless one of two global state checks is active */
GAME_FN(0x403d40, CDECLCALL, void, sub_403d40, (uint32_t a, uint32_t b)) {
    if (CALL_CDECL(0x44b9b0) != 0) {
        return;
    }
    if (CALL_CDECL(0x44b980) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f8), a, b, 0);
}
