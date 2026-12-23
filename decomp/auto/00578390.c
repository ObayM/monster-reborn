#include "../decomp.h"

/* Posts the event for a card id, using event 0x8072 when the first flag is set and 0x72 otherwise */
GAME_FN(0x578390, CDECLCALL, uint32_t, sub_578390, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t card_id = CALL_CDECL(0x4022e0, param_2);
    uint32_t event_id = (param_1 != 0) ? 0x8072u : 0x72u;
    return CALL_CDECL(0x5b9170, event_id, card_id, param_3, 0);
}
