#include "../decomp.h"

/* sets a one-time flag and registers callback 0x4481f0 */
GAME_FN(0x4834d0, CDECLCALL, uint32_t, sub_4834d0, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        flags |= 1;
        StaticInit_Guard = flags;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
