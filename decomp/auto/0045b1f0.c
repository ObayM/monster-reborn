#include "../decomp.h"

/* forwards six arguments to the virtual method at vtable slot 2 of the object stored at self+8 */
GAME_FN(0x45b1f0, THISCALL, uint32_t, DispatchVirtual_45b1f0,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6))
{
    uint32_t obj = FIELD(uint32_t, self, 8);
    uint32_t *vtbl = (uint32_t *)FIELD(uint32_t, (void *)obj, 0);
    uint32_t fn = FIELD(uint32_t, vtbl, 8);
    return CALL_THIS(fn, (void *)obj, a1, a2, a3, a4, a5, a6);
}
