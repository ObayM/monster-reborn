#include "../decomp.h"

/* sets a one-time initialization flag and registers callback 0x4481f0 */
GAME_FN(0x55c410, CDECLCALL, int32_t, sub_55c410, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = flags | 1;
    }
    return (int32_t)CALL(sub_5c387c, 0x4481f0);
}
