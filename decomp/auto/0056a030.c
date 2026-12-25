#include "../types/battle.h"

/* a free zone, but while a fight is worked out not one a fighting monster stands in */
GAME_FN(0x56a030, CDECLCALL, uint32_t, Field_FindFreeZone, (uint32_t side)) {
    if (DUEL.flags & (1 << DUEL_FLAG_IN_DAMAGE)) {
        for (int32_t zone = 0; zone < 5; zone++) {
            if (CALL(Zone_IsFree, side, zone) == 0)
                continue;
            if (side == BATTLE.attacker && zone == BATTLE.attacker_place && BATTLE.attacker_copy.card.id != 0)
                continue;
            if (side == BATTLE.defender && zone == BATTLE.target_place && BATTLE.target_copy.card.id != 0)
                continue;
            return zone;
        }
    }
    for (int32_t zone = 0; zone < 5; zone++) {
        if (CALL(Zone_IsFree, side, zone) != 0)
            return zone;
    }
    return 0xffffffff;
}
