#include "../decomp.h"

/* gets a card id and posts an event whose code depends on the first argument */
GAME_FN(0x578400, CDECLCALL, uint32_t, sub_578400, (uint32_t param_1, uint32_t param_2)) {
    uint32_t id = CALL(Card_GetId, param_2);
    uint32_t event = (param_1 != 0) ? 0x8073u : 0x73u;
    return CALL(Event_Post_5b9170, event, id, 1u, 0u);
}
