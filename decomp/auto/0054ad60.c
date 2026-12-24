#include "../decomp.h"

/* sets a one-time init flag and registers a callback */
GAME_FN(0x54ad60, CDECLCALL, uint32_t, InitFlag_SetAndRegister_54ad60, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = flag | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
