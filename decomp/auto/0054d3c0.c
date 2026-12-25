#include "../decomp.h"

/* sets a one-time init flag, then registers a function with the engine */
GAME_FN(0x54d3c0, CDECLCALL, uint32_t, sub_54d3c0, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        v |= 1;
        StaticInit_Guard = v;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
