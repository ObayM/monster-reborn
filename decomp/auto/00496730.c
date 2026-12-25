#include "../decomp.h"

/* one-time init: sets a global flag and registers a callback */
GAME_FN(0x496730, CDECLCALL, uint32_t, Init_496730, (void)) {
    if ((GAME_VAR(uint8_t, StaticInit_Guard) & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
