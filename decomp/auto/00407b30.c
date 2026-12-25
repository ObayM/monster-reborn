#include "../decomp.h"

/* updates a status flag after forwarding packed display parameters to another routine */
GAME_FN(0x407b30, CDECLCALL, uint32_t, sub_407b30, (void)) {
    uint32_t arg1 = (GAME_VAR(uint32_t, Event_Current) & 0xffff) >> 15;
    uint32_t arg2 = GAME_VAR(uint16_t, Event_Arg1);
    uint32_t arg3 = GAME_VAR(uint32_t, Event_Arg2) & 0xffff;
    uint32_t v;

    CALL(sub_486ce0, arg1, arg2, arg3);

    v = GAME_VAR(uint32_t, Command_State);
    v &= 0xffffbfff;
    GAME_VAR(uint32_t, Command_State) = v;
    return v;
}
