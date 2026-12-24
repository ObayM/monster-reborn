#include "../decomp.h"

/* one-time initialization flag and registration of a callback */
GAME_FN(0x4a5f80, CDECLCALL, uint32_t, sub_4a5f80, (void)) {
    if ((GAME_VAR(uint8_t, 0xa585a8) & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) |= 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
