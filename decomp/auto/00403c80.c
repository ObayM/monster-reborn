#include "../decomp.h"

/* dispatches to a function pointer only when both state checks report idle */
GAME_FN(0x403c80, CDECLCALL, uint32_t, sub_403c80, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t r = CALL_CDECL(0x44b9b0);
    if (r == 0) {
        r = CALL_CDECL(0x44b980);
        if (r == 0) {
            r = CALL_CDECL(GAME_VAR(uint32_t, 0x5da3e8), a, b, c);
        }
    }
    return r;
}
