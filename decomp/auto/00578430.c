#include "../decomp.h"

GAME_FN(0x578430, CDECLCALL, uint32_t, Event_ShowFlip, (uint32_t param_1, uint32_t param_2)) {
    uint32_t id = CALL(Card_Kind, param_2, 1, 0);
    uint32_t code = (param_1 != 0 ? 0x8000u : 0u) | 0x75u;
    return CALL(Event_Post, code, id, 1, 0);
}
