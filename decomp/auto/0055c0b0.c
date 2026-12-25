#include "../decomp.h"

/* sets a one-time guard bit, then registers 0x4481f0 via 0x5c387c */
GAME_FN(0x55c0b0, THISCALL, uint32_t, sub_55c0b0, (void *self)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    (void)self;
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = flag | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
