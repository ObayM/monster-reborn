#include "../decomp.h"

GAME_FN(0x573bc0, CDECLCALL, uint32_t, Command_HandMaterialToBanished, (void))
{
    Event_Arg3 = 0x20;
    guest_shift(4);   /* a jmp */
    return CALL(Command_HandToBanished);
}
