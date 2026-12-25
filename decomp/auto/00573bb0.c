#include "../decomp.h"

/* runs 5732d0 with its last argument set to 0x20 */
GAME_FN(0x573bb0, CDECLCALL, uint32_t, Command_573bb0, (void))
{
    GAME_VAR(uint16_t, Event_Arg3) = 0x20;
    guest_shift(4);   /* a jmp */
    return CALL(Command_5732d0);
}
