#include "../decomp.h"

/* sets a one-time init flag, then registers the callback 0x4481f0 */
GAME_FN(0x481aa0, CDECLCALL, uint32_t, RegisterInitCallback_481aa0, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flag | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
