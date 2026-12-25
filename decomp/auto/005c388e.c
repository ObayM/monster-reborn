#include "../decomp.h"

/* allocates the runtime's table of exit functions */
GAME_FN(0x5c388e, CDECLCALL, void, OnExitInit_5c388e, (void))
{
    uint32_t table = CALL(malloc_5c5b32, 0x80);
    GAME_VAR(uint32_t, 0xa5970c) = table;
    if (!table) CALL(amsg_exit, 0x18);
    *GAME_VAR(uint32_t *, 0xa5970c) = 0;
    GAME_VAR(uint32_t, 0xa59708) = GAME_VAR(uint32_t, 0xa5970c);
}
