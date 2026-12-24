#include "../decomp.h"

/* sets a one-time init flag, then invokes the callback registrar with a function pointer */
GAME_FN(0x546d40, CDECLCALL, uint32_t, sub_546d40, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flag | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
