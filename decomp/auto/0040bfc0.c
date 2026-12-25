#include "../decomp.h"

/* compares two 16-bit globals, optionally calls Command_JumpToLabel, then clears bit 14 of a status dword */
GAME_FN(0x40bfc0, CDECLCALL, uint32_t, Command_JumpIfAnswer, (void)) {
    if (Dialog_Answer == GAME_VAR(uint16_t, ADDR(Event_Arg2))) {
        CALL(Command_JumpToLabel);
    }
    uint32_t v = Command_State;
    v &= ~0x4000u;
    Command_State = v;
    return v;
}
