#include "../decomp.h"

/* sets a one-time init flag, then registers the callback 0x4481f0 */
GAME_FN(0x481aa0, CDECLCALL, uint32_t, RegisterInitCallback_481aa0, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
