#include "../decomp.h"

/* sets a one-time init flag, then registers a callback */
GAME_FN(0x55dab0, CDECLCALL, uint32_t, sub_55dab0, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
