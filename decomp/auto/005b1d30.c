#include "../decomp.h"

/* tests whether the active-slot count for the side selected by bit 0 of byte +2 is positive */
GAME_FN(0x5b1d30, CDECLCALL, uint32_t, CheckSideCount_5b1d30, (uint8_t *self)) {
    uint32_t bit = FIELD(uint8_t, self, 2) & 1u;
    uint32_t side = 1u - bit;
    uint32_t r = CALL(CountActiveSlots_569d50, side);
    return (int32_t)r > 0 ? 1u : 0u;
}
