#include "../decomp.h"

/* updates a timed state and refreshes a status flag */
GAME_FN(0x407b70, CDECLCALL, uint32_t, sub_407b70, (void)) {
    uint32_t result;

    if ((GAME_VAR(uint32_t, Command_State) & 0x7fu) == 0) {
        uint32_t a4 = GAME_VAR(uint32_t, Event_Arg2);
        uint32_t a0 = GAME_VAR(uint32_t, Event_Current);
        uint32_t a2 = GAME_VAR(uint16_t, Event_Arg1);

        CALL(sub_486d00, (a0 & 0xffffu) >> 0xf, a2, a4 & 0xffffu);

        uint32_t old = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = old ^ (((old + 1u) ^ old) & 0x7fu);
    }

    result = CALL(sub_486d30);
    if (result == 0) {
        uint32_t v = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
        GAME_VAR(uint32_t, Command_State) = v;
        result = v;
    }

    return result;
}
