#include "../types/duel.h"

GAME_FN(0x579690, CDECLCALL, uint32_t, Fusion_DestroyCard, (uint32_t player, uint32_t idx, uint32_t extra)) {
    Card *card = (Card *)CALL(Card_At, player, PLACE_FUSION, idx);
    return CALL(Pile_DestroyCard, player, PLACE_FUSION, idx, card, extra);
}
