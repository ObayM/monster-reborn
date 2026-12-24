#include "../decomp.h"

/* sets a global initialization flag and registers a callback */
GAME_FN(0x55D830, THISCALL, uint32_t, sub_55d830, (void *self)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xA585A8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xA585A8) = (uint8_t)(flags | 1);
    }
    return CALL_CDECL(0x5C387C, 0x4481F0);
}
