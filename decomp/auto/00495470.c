#include "../decomp.h"

/* registers a callback once via a one-shot init flag */
GAME_FN(0x495470, CDECLCALL, uint32_t, sub_495470, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flags | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
