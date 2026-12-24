#include "../decomp.h"

/* sets a one-time initialization bit and invokes a registration routine */
GAME_FN(0x496530, CDECLCALL, uint32_t, sub_496530, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xA585A8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xA585A8) = (uint8_t)(flags | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
