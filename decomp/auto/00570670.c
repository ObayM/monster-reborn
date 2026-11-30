#include "../decomp.h"

/* set or clear bit n in a global flag word */
GAME_FN(0x570670, CDECLCALL, void, Flags_SetBit_570670, (uint32_t bit, int32_t on)) {
    if (on != 0) {
        GAME_VAR(uint32_t, 0xa577ec) |= 1u << (bit & 31);
        return;
    }
    GAME_VAR(uint32_t, 0xa577ec) &= ~(1u << (bit & 31));
}
