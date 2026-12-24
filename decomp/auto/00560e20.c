#include "../decomp.h"

/* sets a one-time global flag and passes a callback to the registration routine */
GAME_FN(0x560e20, CDECLCALL, uint32_t, sub_560e20, (void)) {
    if ((GAME_VAR(uint8_t, 0xa585a8) & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) |= 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
