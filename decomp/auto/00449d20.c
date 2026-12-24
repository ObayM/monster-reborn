#include "../decomp.h"

/* one-time init: sets a guard flag and registers a callback */
GAME_FN(0x449d20, CDECLCALL, uint32_t, InitCallback_449d20, (void)) {
    uint8_t cl = *(uint8_t *)0xa585a8;
    if ((cl & 1) == 0) {
        *(uint8_t *)0xa585a8 = (uint8_t)(cl | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
