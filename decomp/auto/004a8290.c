#include "../decomp.h"

/* sets a one-time init flag byte, then registers a callback */
GAME_FN(0x4a8290, CDECLCALL, uint32_t, sub_4a8290, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
