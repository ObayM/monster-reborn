#include "../decomp.h"

/* compares two 16-bit globals, optionally calls 0x40bff0, then clears bit 14 of a status dword */
GAME_FN(0x40bfc0, CDECLCALL, uint32_t, sub_40bfc0, (void)) {
    if (Dialog_Answer == GAME_VAR(uint16_t, ADDR(Event_Arg2))) {
        CALL(sub_40bff0);
    }
    uint32_t v = Command_State;
    v &= ~0x4000u;
    Command_State = v;
    return v;
}
