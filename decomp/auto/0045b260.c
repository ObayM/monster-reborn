#include "../types/std.h"

/* forwards eight arguments to the virtual method at vtable offset 0x18 of the object held at this+8 */
GAME_FN(0x45b260, THISCALL, uint32_t, Holder_CallSlot18,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0x18, a1, a2, a3, a4, a5, a6, a7, a8);
}
