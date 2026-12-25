#include "../decomp.h"

/* marks a one-time initialization flag, then registers the callback at 0x4481f0 */
GAME_FN(0x44b8b0, CDECLCALL, uint32_t, sub_44b8b0, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
