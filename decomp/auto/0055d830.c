#include "../decomp.h"

/* sets a global initialization flag and registers a callback */
GAME_FN(0x55D830, THISCALL, uint32_t, sub_55d830, (void *self)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flags | 1);
    }
    return CALL(sub_5c387c, 0x4481F0);
}
