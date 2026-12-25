#include "../decomp.h"

/* 41fd60 on the object at 5f3018 */
GAME_FN(0x41f530, CDECLCALL, uint32_t, Check_41f530, (uint32_t a, uint32_t b, uint32_t c))
{
    return CALL(RefContainer_InsertIfMissing, GAME_VAR(uint32_t, 0x5f3018), a, b, c) & 0xff;
}
