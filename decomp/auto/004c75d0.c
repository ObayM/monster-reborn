#include "../decomp.h"

/* registers a callback once, guarded by a global init flag */
GAME_FN(0x4c75d0, CDECLCALL, uint32_t, sub_4c75d0, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
