#include "../cards.h"

GAME_FN(0x58afe0, CDECLCALL, uint16_t, Run_PowerUpSelf, (Effect *effect))
{
    if (effect->negated) return 0;
    CALL(Event_AddLink, effect->player, effect->id, TABLE_SPOT(effect->player, effect->place), LINK_STATS_MARK);
    send_message(effect->from << 15 | EVENT_SET_EFFECT_READY, effect->place, 0, 0);
    return 0;
}
