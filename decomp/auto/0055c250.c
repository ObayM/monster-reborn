#include "../decomp.h"

/* marks a one-time setup flag and forwards a callback registration to 0x5c387c */
GAME_FN(0x55c250, CDECLCALL, uint32_t, RegisterCallbackSetup_55c250, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flags | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
