#include "../decomp.h"

/* shutdown: calls cleanup, frees the global buffer, clears state, returns 1 in AL */
GAME_FN(0x5c1280, CDECLCALL, uint32_t, sub_5c1280, (void)) {
    uint32_t eax;
    CALL_CDECL(0x5c1a00);
    eax = GAME_VAR(uint32_t, 0xa538c0);
    if (eax != 0) {
        eax = CALL_CDECL(0x54a2d0, eax);
        GAME_VAR(uint32_t, 0xa538c0) = 0;
    }
    GAME_VAR(uint8_t, 0xa538c4) = 0;
    return (eax & 0xffffff00u) | 1;
}
