#include "../types/events.h"

GAME_FN(0x5a1200, CDECLCALL, uint32_t, BattleStep_Start, (int32_t player)) {
    CALL(Event_Post, EVENT_OF(player, EVENT_START_BATTLE), 1, 0, 0);
    CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_BATTLE_PHASE), 0, 0, 0);
    return 1;
}
