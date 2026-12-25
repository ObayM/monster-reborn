#include "../decomp.h"

/* one-time init: sets a flag then registers callback 0x4481f0 with 0x5c387c */
GAME_FN(0x545670, CDECLCALL, uint32_t, RegisterInit_545670, (void)) {
    uint8_t f = StaticInit_Guard;
    if ((f & 1) == 0) {
        StaticInit_Guard = (uint8_t)(f | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
