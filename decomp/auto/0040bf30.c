#include "../decomp.h"

// Updates two subsystem globals from a 16-bit flag and clears bit 14 of a status word
GAME_FN(0x40bf30, CDECLCALL, uint32_t, sub_40bf30, (void)) {
    uint32_t value = GAME_VAR(uint16_t, Event_Arg1);
    CALL(sub_413af0, value);
    CALL(sub_413b20);
    value = GAME_VAR(uint32_t, Command_State);
    value &= 0xffffbfff;
    GAME_VAR(uint32_t, Command_State) = value;
    return value;
}
