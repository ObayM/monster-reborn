#include "../decomp.h"

/* periodic tick: either feeds packed parameters to a subsystem or clears the pending flag bit */
GAME_FN(0x408ab0, CDECLCALL, uint32_t, sub_408ab0, (void)) {
    if (((uint8_t)GAME_VAR(uint32_t, Command_State) & 0x7f) == 0) {
        uint32_t d0 = GAME_VAR(uint32_t, Event_Current);
        uint32_t a1 = (d0 & 0xffff) >> 0xf;
        uint32_t a2 = (uint32_t)(uint16_t)GAME_VAR(uint16_t, Event_Arg1);
        uint32_t a3 = GAME_VAR(uint32_t, Event_Arg2) & 0xffff;
        CALL(sub_41f550, a1, a2, a3);
        uint32_t old = GAME_VAR(uint32_t, Command_State);
        uint32_t nv = old ^ (((old + 1) ^ old) & 0x7f);
        GAME_VAR(uint32_t, Command_State) = nv;
        return nv;
    } else {
        uint32_t r = CALL(List_AnyPredicateTrue_41f570);
        if (r == 0) {
            uint32_t v = GAME_VAR(uint32_t, Command_State) & 0xffffbfff;
            GAME_VAR(uint32_t, Command_State) = v;
            return v;
        }
        return r;
    }
}
