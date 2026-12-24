#include "../decomp.h"

/* sets a global init flag, then registers a callback */
GAME_FN(0x47fc50, CDECLCALL, uint32_t, InitFlagAndRegister_47fc50, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flag | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
