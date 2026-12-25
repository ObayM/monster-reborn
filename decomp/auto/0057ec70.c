#include "../types/duel.h"

GAME_FN(0x57ec70, CDECLCALL, uint32_t, Place_CanUseFaceUp, (uint32_t player, uint32_t place, uint32_t card)) {
    uint16_t answer[10] = {0};

    answer[0] = (uint16_t)card;
    answer[1] = (uint16_t)((player & 1 | (place & 0x1f) << 1) & 0xf03f);
    answer[2] = (uint16_t)(Card_Serial(PLACE_OF(player, place)->card.word) << 5 & 0x1fe0);
    return CALL(Effect_CanUseFaceUp, answer, 0);
}
