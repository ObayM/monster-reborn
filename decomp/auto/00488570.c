#include "../decomp.h"

/* Sets a one-time initialization flag and registers a callback routine */
GAME_FN(0x488570, CDECLCALL, uint32_t, sub_488570, (void)) {
    if ((GAME_VAR(uint8_t, 0x00A585A8) & 1) == 0) {
        GAME_VAR(uint8_t, 0x00A585A8) |= 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
