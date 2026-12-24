#include "../decomp.h"

/* ensures the one-time flag at 0xa585a8 is set, then registers the handler 0x4481f0 */
GAME_FN(0x54d6b0, CDECLCALL, uint32_t, sub_54d6b0, (void)) {
    uint8_t v = GAME_VAR(uint8_t, 0xa585a8);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = v | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0u);
}
