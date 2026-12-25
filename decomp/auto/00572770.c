#include "../decomp.h"

GAME_FN(0x572770, CDECLCALL, uint32_t, Command_DeckToBanished, (void))
{
    Event_Arg3 = 1;
    guest_shift(4);   /* a jmp */
    return CALL(Command_DeckToGrave);
}
