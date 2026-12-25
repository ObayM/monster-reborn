#include "../decomp.h"

// Updates two subsystem globals from a 16-bit flag and clears bit 14 of a status word
GAME_FN(0x40bf30, CDECLCALL, uint32_t, Command_PointAttack, (void)) {
    uint32_t value = Event_Arg1;
    CALL(AttackDisplay_SetAttacker, value);
    CALL(AttackDisplay_AwaitTarget);
    value = Command_State;
    value &= 0xffffbfff;
    Command_State = value;
    return value;
}
