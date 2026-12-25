#include "../decomp.h"

/* allocates the runtime's table of exit functions */
GAME_FN(0x5c388e, CDECLCALL, void, Exit_InitTable, (void))
{
    uint32_t table = CALL(Crt_Malloc, 0x80);
    Exit_TableStart = table;
    if (!table)
        CALL(Crt_FatalExit, 0x18);
    *GAME_VAR(uint32_t *, ADDR(Exit_TableStart)) = 0;
    Exit_TableEnd = Exit_TableStart;
}
