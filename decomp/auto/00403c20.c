#include "../decomp.h"

/* calls the function pointer at 0x5da3e0 with three args unless either state check returns nonzero */
GAME_FN(0x403c20, CDECLCALL, void, sub_403c20, (uint32_t a, uint32_t b, uint32_t c)) {
    if (CALL_CDECL(0x44b9b0) != 0) {
        return;
    }
    if (CALL_CDECL(0x44b980) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3e0), a, b, c);
}
