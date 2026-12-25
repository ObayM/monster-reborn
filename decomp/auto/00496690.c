#include "../decomp.h"

/* sets a one-time init flag, then registers a callback */
GAME_FN(0x496690, CDECLCALL, uint32_t, RegisterInitCallback_496690, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
