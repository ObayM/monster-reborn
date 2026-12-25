#include "../decomp.h"

/* state handler driven by bits 8-15 of global 0xa55c8c; on step 0 either raises a flag or displays a formatted message */
GAME_FN(0x57cb80, CDECLCALL, uint32_t, sub_57cb80, (uint32_t param_1)) {
    uint32_t edx = GAME_VAR(uint32_t, 0xa55c8c);
    uint32_t state = (edx & 0xffffu) >> 8;

    if (state != 0) {
        if (state != 1)
            return 1;
        if (GAME_VAR(uint16_t, 0xa558b4) == 0)
            return 0xffffffffu;
        CALL(sub_578460, (uint32_t)(*(uint8_t *)(param_1 + 2) & 1), 500);
        return 1;
    }

    {
        uint32_t shift = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
        uint32_t s = (uint32_t)(*(uint8_t *)(param_1 + 2) & 1);
        uint32_t bit = (uint32_t)(uint16_t)shift >> (s & 31u);
        if ((bit & 1u) != 0) {
            GAME_VAR(uint16_t, 0xa558b4) = 1;
        } else {
            uint32_t id = CALL(Card_GetIntID, 0x228);
            uint32_t v = CALL(sub_402290, id);
            CALL(Format_ExpandString, (uint8_t *)guest_frame(), 0xe4, v);
            CALL(sub_5bf800, (uint8_t *)guest_frame());
            CALL(SetGlobalPair_5bf9a0, 1, 0);
            edx = GAME_VAR(uint32_t, 0xa55c8c);
        }
        {
            uint32_t r = ((edx & 0xff00u) + 0x100u) ^ (uint32_t)GAME_VAR(uint8_t, 0xa55c8c);
            GAME_VAR(uint16_t, 0xa55c8c) = (uint16_t)r;
        }
    }
    return 0;
}
