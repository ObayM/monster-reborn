#include "../decomp.h"

GAME_FN(0x5b0540, CDECLCALL, uint32_t, Player_HasKindAnywhere, (uint32_t player, int32_t id)) {
    if (CALL(Deck_CountKind, player, id) != 0) {
        return 1;
    }
    if (CALL(Hand_CountKind, player, id) != 0) {
        return 1;
    }
    if (CALL(Grave_CountKind, player, id) != 0) {
        return 1;
    }
    return CALL(Deck_CountKind, player, id) != 0;
}
