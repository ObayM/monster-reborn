#include "../decomp.h"

/* sets a one-time init flag and registers a function pointer callback */
GAME_FN(0x48e490, CDECLCALL, uint32_t, InitOnce_48e490, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        flags |= 1;
        StaticInit_Guard = flags;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
