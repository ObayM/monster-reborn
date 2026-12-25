#include "../decomp.h"

/* marks a startup flag and registers the callback function */
GAME_FN(0x4182a0, CDECLCALL, uint32_t, sub_4182a0, (void)) {
    if ((GAME_VAR(uint8_t, StaticInit_Guard) & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
