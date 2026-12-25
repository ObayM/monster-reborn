#include "../decomp.h"

/* sets a "done" flag once, then forwards a handler address to sub_5c387c */
GAME_FN(0x486c70, CDECLCALL, uint32_t, InitFlag_RegisterHandler, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
