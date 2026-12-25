#include "../types/std.h"

/* forwards two arguments to the virtual method at vtable offset 0xdc of the object at holder+8 */
GAME_FN(0x45b060, THISCALL, uint32_t, Holder_CallSlotDC, (uint8_t *holder, uint32_t a1, uint32_t a2)) {
    return VCALL(FIELD(void *, holder, 8), 0xdc, a1, a2);
}
