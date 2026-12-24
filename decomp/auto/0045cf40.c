#include "../decomp.h"

/* one-time cleanup: calls sub_54a2d0 with the global at 0x5f3304, then clears three globals */
GAME_FN(0x45cf40, CDECLCALL, void, CleanupGlobals_45cf40, (void)) {
    if ((GAME_VAR(uint8_t, 0x5f32f9) & 1) == 0) {
        uint32_t value = GAME_VAR(uint32_t, 0x5f3304);
        GAME_VAR(uint8_t, 0x5f32f9) |= 1;
        CALL_CDECL(0x54a2d0, value);
        GAME_VAR(uint32_t, 0x5f3304) = 0;
        GAME_VAR(uint32_t, 0x5f3308) = 0;
        GAME_VAR(uint32_t, 0x5f330c) = 0;
    }
}
