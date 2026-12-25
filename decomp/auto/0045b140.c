#include "../types/std.h"

/* tail-forwards to the virtual method at vtable offset 0x8c of the object held at this+8, no stack arguments */
GAME_FN(0x45b140, THISCALL, uint32_t, Holder_CallSlot8C, (void *self)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0x8c);
}
