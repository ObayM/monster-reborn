#include "../decomp.h"

/* checks whether bits 1-3 of the byte at Duel_Phase equal 4 */
GAME_FN(0x582080, CDECLCALL, uint32_t, sub_582080, (void)) {
    uint8_t al = GAME_VAR(uint8_t, Duel_Phase);
    al &= 0x0e;
    return (al == 0x04) ? 1u : 0u;
}
