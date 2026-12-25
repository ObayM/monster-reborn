#include "../types/duel.h"

GAME_FN(0x590640, CDECLCALL, uint16_t, Run_Bazoo, (Effect *effect)) {
    if (PLACE_OF(effect->player, effect->place)->card.id == effect->id) {
        CALL(Event_AddLink, effect->player, effect->id, TABLE_SPOT(effect->player, effect->place),
             ((effect->targets[0] & 0xff) << 8) | LINK_STATS_MARK | (1 << 4));
    }
    return 0;
}
