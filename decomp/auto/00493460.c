#include "../decomp.h"

/* sets a one-time flag byte and registers a callback */
GAME_FN(0x493460, CDECLCALL, uint32_t, sub_493460, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, (uint32_t)0x4481f0);
}
