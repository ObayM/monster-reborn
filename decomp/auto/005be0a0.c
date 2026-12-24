#include "../decomp.h"

/* copies 8 bytes from 5efbc0 to a54e3a */
GAME_FN(0x5be0a0, CDECLCALL, uint32_t, Copy8_5be0a0, (void))
{
    return CALL_CDECL(0x5c3700, 0xa54e3a, 0x5efbc0, 8);
}
