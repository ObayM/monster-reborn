#include "../decomp.h"

/* one-time initialization flag plus registration call */
GAME_FN(0x5475e0, CDECLCALL, uint32_t, sub_5475e0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    uint8_t al = 1;
    if ((al & cl) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | al;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
