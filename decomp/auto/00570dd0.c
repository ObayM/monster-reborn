#include "../decomp.h"

/* calls 5b7c50 and 5b8210, then ends the command */
GAME_FN(0x570dd0, CDECLCALL, uint32_t, Command_570dd0, (void))
{
    CALL_CDECL(0x5b7c50, 0);
    CALL_CDECL(0x5b8210, 0);
    return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
}
