#include "../decomp.h"

/* sets a one-time flag and registers the handler at 0x4481f0 */
GAME_FN(0x41f500, CDECLCALL, uint32_t, sub_41f500, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
