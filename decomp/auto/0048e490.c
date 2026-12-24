#include "../decomp.h"

/* sets a one-time init flag and registers a function pointer callback */
GAME_FN(0x48e490, CDECLCALL, uint32_t, InitOnce_48e490, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        flags |= 1;
        GAME_VAR(uint8_t, 0xa585a8) = flags;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
