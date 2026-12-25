#include "../decomp.h"

/* sets a one-time flag, then passes callback 0x4481f0 to 0x5c387c */
GAME_FN(0x48c180, CDECLCALL, uint32_t, sub_48c180, (void)) {
    if ((GAME_VAR(uint8_t, StaticInit_Guard) & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
