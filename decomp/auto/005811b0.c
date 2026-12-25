#include "../types/battle.h"

/* Usable by the defending player while the attacking monster can be targeted. */
GAME_FN(0x5811b0, CDECLCALL, uint32_t, CanUse_WhenAttacked, (Effect *effect)) {
    if ((effect->from & 0xfc0) != 0x480)
        return 0;
    uint32_t attacker = BATTLE.attacker;
    if (attacker == effect->player)
        return 0;
    return CALL(Place_CanBeTargeted, attacker, BATTLE.attacker_place) != 0;
}
