#include "../decomp.h"

/* one-time initializer: sets bit 0 of a global flag, then registers/calls a handler via sub_5c387c */
GAME_FN(0x40c910, CDECLCALL, uint32_t, InitFlag_40c910, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        flag = (uint8_t)(flag | 1);
        GAME_VAR(uint8_t, StaticInit_Guard) = flag;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
