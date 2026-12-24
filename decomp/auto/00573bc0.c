#include "../decomp.h"

/* runs 573430 with its last argument set to 0x20 */
GAME_FN(0x573bc0, CDECLCALL, uint32_t, Command_573bc0, (void))
{
    GAME_VAR(uint16_t, 0xa550a6) = 0x20;
    guest_shift(4);   /* a jmp */
    return CALL_CDECL(0x573430);
}
