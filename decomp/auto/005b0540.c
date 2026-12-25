#include "../decomp.h"

/* whether the player has a card of this kind in the deck, hand or graveyard */
GAME_FN(0x5b0540, CDECLCALL, uint32_t, Player_HasKindAnywhere, (uint32_t player, int32_t kind)) {
    if (CALL(Deck_CountKind, player, kind) != 0) {
        return 1;
    }
    if (CALL(Hand_CountKind, player, kind) != 0) {
        return 1;
    }
    if (CALL(Grave_CountKind, player, kind) != 0) {
        return 1;
    }
    return CALL(Deck_CountKind, player, kind) != 0;
}
