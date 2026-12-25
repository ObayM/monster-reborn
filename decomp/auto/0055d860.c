#include "../decomp.h"

/* one-time init: sets a flag bit and registers a callback */
GAME_FN(0x55d860, CDECLCALL, uint32_t, RegisterInitCallback_55d860, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
