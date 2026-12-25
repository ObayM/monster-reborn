#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x54b740, CDECLCALL, uint32_t, sub_54b740, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
