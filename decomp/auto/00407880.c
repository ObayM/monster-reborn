#include "../decomp.h"

/* updates the Battle_State state word and Command_State counter from the Event_Current-0xa550a7 globals, then polls 0x413b80 */
GAME_FN(0x407880, CDECLCALL, uint32_t, sub_407880, (void)) {
    uint32_t b15 = (GAME_VAR(uint32_t, Event_Current) & 0xffffu) >> 15;
    uint8_t al = GAME_VAR(uint8_t, Command_State);
    uint32_t valA4 = GAME_VAR(uint32_t, Event_Arg2) & 0xffffu;
    uint32_t valA2 = GAME_VAR(uint16_t, Event_Arg1);
    uint32_t valA6 = GAME_VAR(uint16_t, Event_Arg3);

    if ((al & 0x7f) == 0) {
        uint32_t eax;
        uint32_t bits;
        uint32_t t;

        GAME_VAR(uint16_t, Battle_State) &= (uint16_t)0xfffb;
        t = ((uint32_t)GAME_VAR(uint8_t, Battle_State) ^ (b15 & 0xffu)) & 1u;
        GAME_VAR(uint16_t, Battle_State) ^= (uint16_t)t;

        if (valA6 != 0) {
            eax = valA6 - 1;
        } else {
            eax = 1u - b15;
        }
        eax &= 1u;

        bits = ((valA4 & 7u) << 3) | (valA2 & 7u);
        bits = (bits << 7) | eax;
        bits = (bits << 1) | (GAME_VAR(uint32_t, Battle_State) & 0xc0fdu);
        GAME_VAR(uint16_t, Battle_State) = (uint16_t)bits;

        CALL(sub_413af0, valA2);
        CALL(sub_413b30, valA6 - 1u, valA4);

        {
            uint32_t x = GAME_VAR(uint32_t, Command_State);
            uint32_t d = ((x + 1u) ^ x) & 0x7fu;
            GAME_VAR(uint32_t, Command_State) = x ^ d;
        }
    }

    {
        uint32_t r = CALL(sub_413b80);
        if (r != 0) {
            return r;
        }
        {
            uint32_t y = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
            GAME_VAR(uint32_t, Command_State) = y;
            return y;
        }
    }
}
