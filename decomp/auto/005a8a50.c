#include "../decomp.h"

/* Posts an event based on the high byte of the state word and advances that word. */
GAME_FN(0x5a8a50, CDECLCALL, uint32_t, sub_5a8a50, (void)) {
    uint32_t bit = GAME_VAR(uint8_t, 0xa577fa) & 1u;
    uint32_t hi = (uint32_t)(GAME_VAR(uint16_t, 0xa577fe) >> 8) & 0xffu;

    if (hi <= 1u) {
        uint32_t event_code = (bit ? 0x8000u : 0u) | (hi == 0u ? 2u : 3u);
        CALL(Event_Post_5b9170, event_code, 0u, 0u, 0u);

        uint32_t w = GAME_VAR(uint16_t, 0xa577fe);
        uint16_t nw = (uint16_t)((((w & 0xff00u) + 0x100u) ^ (w & 0xffu)) & 0xffffu);
        GAME_VAR(uint16_t, 0xa577fe) = nw;
    }

    return 0;
}
