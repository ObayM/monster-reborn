#include "../decomp.h"

/* marks a one-time setup flag and forwards a callback registration to 0x5c387c */
GAME_FN(0x55c250, CDECLCALL, uint32_t, RegisterCallbackSetup_55c250, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flags | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
