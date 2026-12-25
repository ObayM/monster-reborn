#include "../decomp.h"

/* forwards an argument to the virtual method at vtable+0xd4 of the object at self+8 */
GAME_FN(0x45b0c0, THISCALL, uint32_t, Holder_CallSlotD4, (uint8_t *self, uint32_t arg))
{
    uint8_t *obj = (uint8_t *)FIELD(uint32_t, self, 0x8);
    uint32_t vtbl = FIELD(uint32_t, obj, 0x0);
    uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0xd4);
    return CALL_THIS(fn, obj, arg);
}
