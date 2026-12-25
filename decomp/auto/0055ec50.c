#include "../decomp.h"

/* lowest bit of what method 0x24 of the object at 4 reports */
GAME_FN(0x55ec50, THISCALL, uint8_t, Sound_IsPlaying, (uint8_t *self))
{
    uint32_t *obj = FIELD(uint32_t *, self, 4), flags = (uint32_t)self;
    if (!obj) return 0;
    CALL_STD(FIELD(uint32_t, *obj, 0x24), obj, &flags);
    return flags & 1;
}
