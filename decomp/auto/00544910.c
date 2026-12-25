#include "../decomp.h"

/* sets a one-time flag then invokes sub_5c387c with function pointer 0x4481f0 */
GAME_FN(0x544910, CDECLCALL, uint32_t, sub_544910, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flags | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
