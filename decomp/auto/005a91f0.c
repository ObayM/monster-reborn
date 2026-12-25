#include "../decomp.h"

/* advances a 16-bit state machine field at 0xa57810, running mode-specific handlers at each step */
GAME_FN(0x5a91f0, CDECLCALL, uint32_t, sub_5a91f0, (uint32_t param1, uint32_t param2, uint32_t param3, uint32_t param4, uint32_t param5)) {
    uint32_t state = GAME_VAR(uint32_t, 0xa57810);
    uint32_t mode = (state & 0xffffu) >> 9;

    if (mode == 0) {
        uint32_t old = GAME_VAR(uint32_t, 0xa55d3c);
        uint32_t mask = (old ^ param2) & 0xffu;
        GAME_VAR(uint32_t, 0xa55d3c) = old ^ mask;
    } else if (mode == 1) {
        uint32_t v = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
        uint32_t bit = (v >> (param1 & 0x1fu)) & 1u;
        if (bit == 0) {
            CALL(sub_5bdbd0, param1, 0xb, 0);
            CALL(sub_5bf800, 0xeb);
            CALL(SetGlobalPair_5bf9a0, 8, 0);
            state = GAME_VAR(uint32_t, 0xa57810);
        } else if ((GAME_VAR(uint8_t, 0xa55d3c) & 0xffu) != 0) {
            uint32_t r = CALL(Field_FindFirstValid, param1, param3, param4, param5);
            CALL(sub_575a10, param1, r);
            uint32_t old = GAME_VAR(uint32_t, 0xa55d3c);
            uint32_t mask = ((old - 1u) ^ old) & 0xffu;
            GAME_VAR(uint32_t, 0xa55d3c) = old ^ mask;
            return 0;
        }
    } else {
        return 1;
    }

    GAME_VAR(uint16_t, 0xa57810) =
        (uint16_t)((((state & 0xfe00u) + 0x200u) ^ (state & 0x1ffu)));
    return 0;
}
