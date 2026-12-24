#include "../decomp.h"

/* compares two 16-bit globals, optionally calls 0x40bff0, then clears bit 14 of a status dword */
GAME_FN(0x40bfc0, CDECLCALL, uint32_t, sub_40bfc0, (void)) {
    if (GAME_VAR(uint16_t, 0xa558b4) == GAME_VAR(uint16_t, 0xa550a4)) {
        CALL_CDECL(0x40bff0);
    }
    uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
    v &= ~0x4000u;
    GAME_VAR(uint32_t, 0xa558ac) = v;
    return v;
}
