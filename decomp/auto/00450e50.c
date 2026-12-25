#include "../decomp.h"

/* is the count at 0x10 still under 64 */
GAME_FN(0x450e50, THISCALL, uint32_t, BreakEffect_IsBusy, (uint8_t *self))
{
    return FIELD(int32_t, self, 0x10) < 0x40;
}
