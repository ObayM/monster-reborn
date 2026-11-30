#include "../decomp.h"

/* Update a game state flag word (0xa57804/0xa57808) depending on the result of a status check; returns 1 if active, 0 otherwise */
GAME_FN(0x5a0cd0, CDECLCALL, uint32_t, sub_5a0cd0, (void)) {
    if (CALL_CDECL(0x5beed0) != 0 && (GAME_VAR(uint8_t, 0xa54e54) & 2) == 0) {
        if (CALL_CDECL(0x5b88d0) != 0 || (GAME_VAR(uint8_t, 0xa57804) & 1) == 0) {
            GAME_VAR(uint16_t, 0xa57808) = GAME_VAR(uint16_t, 0xa57808) & 0xff00;
            CALL_CDECL(0x5bf4b0);
            CALL_CDECL(0x5a0090);
        }
        CALL_CDECL(0x5b88a0);
        if ((GAME_VAR(uint8_t, 0xa57804) & 1) != 0) {
            if (CALL_CDECL(0x5b8910) != 0) {
                GAME_VAR(uint8_t, 0xa57804) = GAME_VAR(uint8_t, 0xa57804) | 4;
                return 1;
            }
        } else {
            GAME_VAR(uint16_t, 0xa57808) = GAME_VAR(uint16_t, 0xa57808) & 0xff00;
            CALL_CDECL(0x5bf4b0);
        }
        return 1;
    }
    GAME_VAR(uint16_t, 0xa57804) = GAME_VAR(uint16_t, 0xa57804) & 0xfffe;
    GAME_VAR(uint16_t, 0xa57808) = GAME_VAR(uint16_t, 0xa57808) & 0xff00;
    CALL_CDECL(0x5bf4b0);
    return 0;
}
