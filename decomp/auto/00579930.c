#include "../types/events.h"

GAME_FN(0x579930, CDECLCALL, void, Player_ChangeFlag, (uint32_t player, uint32_t flag, uint32_t on)) {
    uint32_t state = PLAYER_OF(player)->places[PLACE_ITSELF].state;
    if (((state >> (flag & 31)) & 1) != on) {
        CALL(Player_SetFlag, player, flag, on);
        CALL(Event_Post, EVENT_OF(player, EVENT_SET_PLAYER_FLAG), flag, on, 0);
    }
}
