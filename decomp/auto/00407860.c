#include "../decomp.h"

/* calls AttackDisplay_ClearPick with the 16-bit value at Event_Arg1, then clears bit 14 of the flags dword at Command_State */
GAME_FN(0x407860, CDECLCALL, void, Command_ClearAttackDisplay, (void)) {
    CALL_CDECL(AT_AttackDisplay_ClearPick, (uint32_t)Event_Arg1);
    Command_State = Command_State & 0xffffbfffu;
}
