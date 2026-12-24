#include "../decomp.h"

/* posts a card-related event, with an extra flag derived from the first parameter */
GAME_FN(0x5783c0, CDECLCALL, uint32_t, Event_PostCardEvent_5783c0,
        (uint32_t param1, uint32_t param2, uint32_t param3, uint32_t param4)) {
    uint32_t combined = ((uint32_t)(uint8_t)param4 << 8) | (uint8_t)param2;
    uint32_t id = CALL_CDECL(0x4022e0, param3, combined, 0);
    uint32_t event = (param1 != 0) ? 0x8072u : 0x72u;
    return CALL_CDECL(0x5b9170, event, id, combined, 0);
}
