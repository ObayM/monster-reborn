#include "../decomp.h"

/* checks several card/player conditions for the given player and card id */
GAME_FN(0x5b0540, CDECLCALL, uint32_t, Player_CheckCardConditions, (uint32_t player, int32_t id)) {
    if (CALL(sub_569300, player, id) != 0) {
        return 1;
    }
    if (CALL(Player_CountCardsWithId_56d2c0, player, id) != 0) {
        return 1;
    }
    if (CALL(Player_CountCardsWithId_56cbd0, player, id) != 0) {
        return 1;
    }
    return CALL(sub_569300, player, id) != 0;
}
