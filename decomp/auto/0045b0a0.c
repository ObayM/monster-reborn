#include "../types/std.h"

/* forwards two arguments to the virtual method at vtable offset 0xd0 of the object at holder+8 */
GAME_FN(0x45b0a0, THISCALL, uint32_t, Holder_CallSlotD0, (uint8_t *holder, uint32_t a1, uint32_t a2)) {
    return VCALL(FIELD(void *, holder, 8), 0xd0, a1, a2);
}
