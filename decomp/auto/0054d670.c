#include "../decomp.h"

/* sets an init flag and registers a callback */
GAME_FN(0x54d670, CDECLCALL, uint32_t, sub_54d670, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
