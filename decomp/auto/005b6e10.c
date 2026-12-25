#include "../decomp.h"

/* posts event 0x52, with bit 0 of a global word shifted into bit 15 */
GAME_FN(0x5b6e10, CDECLCALL, uint32_t, PostFlagEvent_5b6e10, (void)) {
    uint16_t v = GAME_VAR(uint16_t, 0xa577fa);
    uint16_t event = (uint16_t)((uint16_t)(v << 15) | 0x52);
    (void)CALL(Event_Post_5b9170, (uint32_t)event, 0, 0, 0);
    return 1;
}
