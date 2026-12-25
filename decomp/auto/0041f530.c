#include "../decomp.h"

/* 41fd60 on the object at 5f3018 */
GAME_FN(0x41f530, CDECLCALL, uint32_t, ChainMarks_AddLink, (uint32_t a, uint32_t b, uint32_t c))
{
    return CALL(ChainMarks_Add, (uint32_t)ChainMarks_Instance, a, b, c) & 0xff;
}
