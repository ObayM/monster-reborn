#include "../decomp.h"

GAME_FN(0x5be0a0, CDECLCALL, uint32_t, Save_SetDefaultName, (void))
{
    return CALL(strncpy_5c3700, 0xa54e3a, 0x5efbc0, 8);
}
