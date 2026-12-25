#include "../decomp.h"

GAME_FN(0x573bb0, CDECLCALL, uint32_t, Command_HandMaterialToGrave, (void))
{
    GAME_VAR(uint16_t, Event_Arg3) = 0x20;
    guest_shift(4);   /* a jmp */
    return CALL(Command_HandToGrave);
}
