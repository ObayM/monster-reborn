#include "../decomp.h"

/* counts the command's step up and ends the command once Event_Arg1 steps have passed */
GAME_FN(0x40BA20, CDECLCALL, uint32_t, Command_Wait, (void)) {
    uint32_t old_state = Command_State;
    uint32_t threshold = (uint32_t)Event_Arg1;
    uint32_t state = old_state ^ (((old_state + 1) ^ old_state) & 0x7F);

    Command_State = state;
    if ((old_state & 0x7F) >= threshold) {
        state &= 0xFFFFBFFF;
        Command_State = state;
    }
    return state;
}
