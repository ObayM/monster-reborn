#include "../decomp.h"

GAME_FN(0x578400, CDECLCALL, uint32_t, Event_ShowCard, (uint32_t param_1, uint32_t param_2)) {
    uint32_t id = CALL(Card_Kind, param_2);
    uint32_t event = (param_1 != 0) ? 0x8073u : 0x73u;
    return CALL(Event_Post, event, id, 1u, 0u);
}
