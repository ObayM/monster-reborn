#include "../decomp.h"

/* calls an optional registered callback with param; returns whether it returned nonzero */
GAME_FN(0x5cadc4, CDECLCALL, uint32_t, sub_5cadc4, (uint32_t param)) {
    uint32_t fn = GAME_VAR(uint32_t, 0xa53b48);
    if (fn != 0) {
        if (CALL_CDECL(fn, param) != 0) {
            return 1;
        }
    }
    return 0;
}
