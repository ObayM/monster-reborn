#include "../types/std.h"

/* forwards one argument to the virtual method at vtable offset 0xd4 of the object at holder+8 */
GAME_FN(0x45b0c0, THISCALL, uint32_t, Holder_CallSlotD4, (uint8_t *holder, uint32_t a1))
{
    return VCALL(FIELD(void *, holder, 8), 0xd4, a1);
}
