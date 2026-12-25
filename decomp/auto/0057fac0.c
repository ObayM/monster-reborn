#include "../decomp.h"

/* true unless bits 1..3 of the byte at Duel_Phase equal 6 */
GAME_FN(0x57fac0, CDECLCALL, uint32_t, sub_57fac0, (void)) {
    uint8_t al = GAME_VAR(uint8_t, Duel_Phase);
    al &= 0x0e;
    return (al != 0x06) ? 1u : 0u;
}
