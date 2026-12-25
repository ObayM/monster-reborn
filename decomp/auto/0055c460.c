#include "../decomp.h"

/* sets a one-time flag and calls the registration routine with 0x4481f0 */
GAME_FN(0x55c460, CDECLCALL, uint32_t, sub_55c460, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
