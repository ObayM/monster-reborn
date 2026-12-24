#include "../decomp.h"

/* method 0x30 of the object at 0x1a8 */
GAME_FN(0x54c010, THISCALL, uint32_t, CallThrough_54c010, (uint8_t *self))
{
    uint32_t *obj = FIELD(uint32_t *, self, 0x1a8);
    return CALL_STD(FIELD(uint32_t, *obj, 0x30), obj, 0, 0, 0);
}
