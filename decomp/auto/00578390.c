#include "../decomp.h"

GAME_FN(0x578390, CDECLCALL, uint32_t, Event_ShowEffect, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t card_id = CALL(Card_Kind, param_2);
    uint32_t event_id = (param_1 != 0) ? 0x8072u : 0x72u;
    return CALL(Event_Post, event_id, card_id, param_3, 0);
}
