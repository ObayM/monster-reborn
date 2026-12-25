#include "../decomp.h"

/* one-time init: sets a guard flag and registers a callback */
GAME_FN(0x449d20, CDECLCALL, uint32_t, InitCallback_449d20, (void)) {
    uint8_t cl = *(uint8_t *)ADDR(StaticInit_Guard);
    if ((cl & 1) == 0) {
        *(uint8_t *)ADDR(StaticInit_Guard) = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
