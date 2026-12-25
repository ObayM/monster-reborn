#include "../types/duel.h"

/* Kuriboh is discarded from the hand on the other player's turn */
GAME_FN(0x57f2c0, CDECLCALL, uint32_t, CanUse_Kuriboh, (Effect *effect)) {
    uint16_t from = effect->from;
    uint8_t phase = Duel_Phase;
    if (((from ^ phase) & 1) == 0)
        return 0;
    return (from & 0xfc0u) == 0x340u;
}
