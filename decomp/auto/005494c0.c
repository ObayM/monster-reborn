#include "../decomp.h"

/* sets a one-time-init flag and registers a callback */
GAME_FN(0x5494c0, CDECLCALL, uint32_t, sub_5494c0, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
