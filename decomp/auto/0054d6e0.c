#include "../decomp.h"

/* sets a one-time initialization flag, then invokes 0x4481f0 through 0x5c387c */
GAME_FN(0x54d6e0, CDECLCALL, uint32_t, sub_54d6e0, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
