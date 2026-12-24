#include "../decomp.h"

/* one-time initializer that registers the callback at 0x4481f0 */
GAME_FN(0x45ce00, CDECLCALL, uint32_t, sub_45ce00, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(cl | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
