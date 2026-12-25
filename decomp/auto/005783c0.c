#include "../decomp.h"

GAME_FN(0x5783c0, CDECLCALL, uint32_t, Event_ShowEffectAt,
        (uint32_t param1, uint32_t param2, uint32_t param3, uint32_t param4)) {
    uint32_t combined = ((uint32_t)(uint8_t)param4 << 8) | (uint8_t)param2;
    uint32_t id = CALL(Card_Kind, param3, combined, 0);
    uint32_t event = (param1 != 0) ? 0x8072u : 0x72u;
    return CALL(Event_Post, event, id, combined, 0);
}
