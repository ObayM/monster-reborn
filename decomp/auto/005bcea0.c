#include "../decomp.h"

/* 5bcc70 with kind 4 */
GAME_FN(0x5bcea0, CDECLCALL, uint32_t, Post4_5bcea0, (uint32_t a, uint32_t b))
{
    return CALL_CDECL(0x5bcc70, a, 4, 0, b);
}
