#include "../types/battle.h"

/* only while the opponent's attack is aimed at this very monster */
GAME_FN(0x57f6f0, CDECLCALL, uint32_t, CanUse_LegendaryKnight, (Effect *effect)) {
    if (effect->index != 0xd) {
        return 0;
    }

    uint32_t player = effect->player;
    uint32_t place = effect->place;

    if (!PLACE_OF(player, place)->ready) {
        return 0;
    }

    if (BATTLE.attacker != 1 - player || BATTLE.defender != player) {
        return 0;
    }
    if (BATTLE.target_place != place) {
        return 0;
    }

    return CALL(Place_CanBeTargeted, BATTLE.attacker, BATTLE.attacker_place) != 0;
}
