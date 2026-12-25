#include "../types/std.h"

/* forwards three arguments to the virtual method at vtable offset 0x98 of the object at holder+8 */
GAME_FN(0x45b080, THISCALL, uint32_t, Holder_CallSlot98, (uint8_t *holder, uint32_t a1, uint32_t a2, uint32_t a3)) {
    return VCALL(FIELD(void *, holder, 8), 0x98, a1, a2, a3);
}
