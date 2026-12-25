#include "../decomp.h"

/* one-time initialization flag and registration of a callback */
GAME_FN(0x4a5f80, CDECLCALL, uint32_t, sub_4a5f80, (void)) {
    if ((GAME_VAR(uint8_t, StaticInit_Guard) & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
