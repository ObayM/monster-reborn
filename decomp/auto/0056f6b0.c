#include "../decomp.h"

/* computes a card's duel value and returns the third evaluation word */
GAME_FN(0x56f6b0, CDECLCALL, uint32_t, Duel_GetCardValue_56f6b0, (uint32_t player, int32_t idx)) {
    uint32_t out[3] = { 0, 0, 0 };

    CALL_CDECL(0x56dd30, player, idx, out);
    return out[2];
}
