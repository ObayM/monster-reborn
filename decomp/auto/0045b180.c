#include "../types/std.h"

/* forwards seven arguments to the virtual method at vtable offset 0x84 of the object held at this+8 */
GAME_FN(0x45b180, THISCALL, uint32_t, Holder_CallSlot84,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0x84, a1, a2, a3, a4, a5, a6, a7);
}
