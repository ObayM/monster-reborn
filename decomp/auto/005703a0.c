#include "../types/battle.h"

GAME_FN(0x5703a0, CDECLCALL, uint32_t, Card_IsInDefense, (uint32_t player, int32_t place, int32_t idx)) {
    if (place >= PLACE_HAND && place <= PLACE_BANISHED)
        return 0;
    int32_t spot = place + idx;
    if (spot > PLACE_FIELD) {
        if (player == (BATTLE.state & 1) && place == ((BATTLE.state >> 8) & 7))
            return BATTLE.attacker_copy.defense;
        return BATTLE.target_copy.defense;
    }
    return PLACE_OF(player, spot)->defense;
}
