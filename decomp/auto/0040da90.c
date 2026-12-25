#include "../decomp.h"

/* Marks the module initialized and registers a callback with the runtime */
GAME_FN(0x40da90, CDECLCALL, uint32_t, sub_40da90, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
