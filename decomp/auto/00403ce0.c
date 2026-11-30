#include "../decomp.h"

/* calls function pointer at 0x5da3f0 with (arg1, 0, arg2) unless one of two state checks is set */
GAME_FN(0x403ce0, CDECLCALL, void, sub_403ce0, (uint32_t a, uint32_t b)) {
    if (CALL_CDECL(0x44b9b0)) {
        return;
    }
    if (CALL_CDECL(0x44b980)) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f0), a, 0, b);
}
