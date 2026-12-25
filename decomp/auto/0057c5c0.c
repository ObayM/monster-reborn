#include "../types/duel.h"

/* pays what using the card costs in life points */
GAME_FN(0x57c5c0, CDECLCALL, uint32_t, Cost_PayLife, (Effect *effect)) {
    uint32_t cost = CALL(Card_LifeCost, effect->player, effect->id);
    CALL(Player_PayLife, effect->player, cost);
    return 1;
}
