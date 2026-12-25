#include "../decomp.h"

/* sets an "initialized" flag bit and registers a callback with the timer/scheduler */
GAME_FN(0x548f40, CDECLCALL, uint32_t, sub_548f40, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
