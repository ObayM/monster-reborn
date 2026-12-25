#include "../decomp.h"

GAME_FN(0x5691d0, CDECLCALL, void, Deck_DrawToHand, (uint32_t player)) {
    uint32_t card = player;
    if (CALL(Deck_TakeAt, player, 0, &card) != 0) {
        CALL(Hand_AddCard, player, &card);
    }
}
