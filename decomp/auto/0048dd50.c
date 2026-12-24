#include "../decomp.h"

/* Sets bit 0 of a global flag byte and registers a callback function. */
GAME_FN(0x48dd50, CDECLCALL, uint32_t, sub_48dd50, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        flags |= 1;
        GAME_VAR(uint8_t, 0xa585a8) = flags;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0u);
}
