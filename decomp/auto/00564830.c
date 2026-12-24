#include "../decomp.h"

/* lazily sets an init flag, then registers a callback */
GAME_FN(0x564830, CDECLCALL, uint32_t, sub_564830, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = flag | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
