#include "../decomp.h"

/* marks a one-time init flag, then registers the callback 0x4481f0 */
GAME_FN(0x492540, CDECLCALL, uint32_t, sub_492540, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
