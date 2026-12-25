#include "../decomp.h"

/* Advances a per-side state and posts the corresponding event */
GAME_FN(0x5a59b0, CDECLCALL, uint32_t, State_Process, (void)) {
    uint32_t side = GAME_VAR(uint8_t, 0xa577fa) & 1;
    uint32_t state = GAME_VAR(uint16_t, 0xa577fe) >> 8;

    if (state != 0) {
        if (state == 1) {
            if (CALL(Player_HasMark, side, 0x517) != 0) {
                CALL(Player_SetFlagBit_579930, side, 0x17, 1);
            }
        }
        return 1;
    }

    CALL(Event_Post_5b9170, side ? 0x8001u : 1u, 0, 0, 0);

    {
        uint32_t word = GAME_VAR(uint16_t, 0xa577fe);
        uint32_t low = GAME_VAR(uint8_t, 0xa577fe);
        word = ((word & 0xff00u) + 0x100u) ^ (low & 0xffu);
        GAME_VAR(uint16_t, 0xa577fe) = (uint16_t)word;
    }
    return 0;
}
