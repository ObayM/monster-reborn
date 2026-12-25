#include "../decomp.h"

/* marks a global as initialized and registers a callback */
GAME_FN(0x55feb0, CDECLCALL, uint32_t, sub_55feb0, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
