#include "../decomp.h"

/* runs 5725f0 with its last argument set to 1 */
GAME_FN(0x572770, CDECLCALL, uint32_t, Command_572770, (void))
{
    GAME_VAR(uint16_t, Event_Arg3) = 1;
    guest_shift(4);   /* a jmp */
    return CALL(Command_5725f0);
}
