#include "../decomp.h"

/* marks a one-time init flag and registers a callback with the scheduler */
GAME_FN(0x5c0510, CDECLCALL, uint32_t, InitFlag_Set, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = flag | 1;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
