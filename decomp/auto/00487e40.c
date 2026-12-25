#include "../decomp.h"

/* sets a one-time flag, then registers 0x4481f0 via sub_5c387c */
GAME_FN(0x487e40, CDECLCALL, uint32_t, sub_487e40, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
