#include "../types/duel.h"

/* Jurrac Tyrannus' effect adds a link of kind 0xc at its own place */
GAME_FN(0x5844c0, CDECLCALL, uint32_t, Run_JurracTyrannus, (Effect *effect)) {
    uint32_t spot = TABLE_SPOT(effect->player, effect->place);
    uint32_t result = CALL(Event_AddLink, effect->player, effect->id, spot, LINK_STATS_MARK);
    return result & 0xffff0000u;
}
