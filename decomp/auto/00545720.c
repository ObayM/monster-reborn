#include "../decomp.h"

/* the first field */
GAME_FN(0x545720, THISCALL, uint32_t, Pace_GetRate, (uint32_t *self))
{
    return *self;
}
