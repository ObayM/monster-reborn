#include "../types/std.h"

/* forwards two arguments to the virtual method at vtable offset 0xd8 of the object held at this+8 */
GAME_FN(0x45b0e0, THISCALL, uint32_t, Holder_CallSlotD8, (void *self, uint32_t a, uint32_t b)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0xd8, a, b);
}
