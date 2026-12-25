#include "../decomp.h"

/* forwards six arguments to the virtual method at vtable offset 0x88 of the object at this+8 */
GAME_FN(0x45b150, THISCALL, uint32_t, Holder_CallSlot88,
        (uint8_t *self, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6, uint32_t p7)) {
    uint32_t obj = FIELD(uint32_t, self, 0x8);
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t fn = ((uint32_t *)vtbl)[34];
    return CALL_THIS(fn, obj, p2, p3, p4, p5, p6, p7);
}
