#include "../decomp.h"

/* sets a one-time flag and registers callback 0x4481f0, then invokes 0x5c387c */
GAME_FN(0x546280, CDECLCALL, uint32_t, sub_546280, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
