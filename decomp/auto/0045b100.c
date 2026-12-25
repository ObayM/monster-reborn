#include "../types/std.h"

/* forwards one argument to the virtual method at vtable offset 0xe0 of the object held at this+8 */
GAME_FN(0x45b100, THISCALL, uint32_t, Holder_CallSlotE0, (void *self, uint32_t arg)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0xe0, arg);
}
