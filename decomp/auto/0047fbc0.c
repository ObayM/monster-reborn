#include "../decomp.h"

/* sets an initialization flag and registers a callback with the game runtime */
GAME_FN(0x47fbc0, CDECLCALL, uint32_t, sub_47fbc0, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
