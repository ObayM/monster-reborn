#include "../types/duel.h"

/* Inspection's lasting effect costs life points */
GAME_FN(0x57d8b0, CDECLCALL, uint32_t, Cost_Inspection, (Effect *effect)) {
    if (effect->part == 1) {
        uint32_t cost = CALL(Card_LifeCost, effect->player, effect->id);
        CALL(Player_PayLife, effect->player, cost);
    }
    return 1;
}
