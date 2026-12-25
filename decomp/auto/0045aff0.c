#include "../types/std.h"

/* forwards eight arguments to the virtual method at vtable offset 0x34 of the object at holder+8 */
GAME_FN(0x45aff0, THISCALL, uint32_t, Holder_CallSlot34,
        (uint8_t *holder, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    return VCALL(FIELD(void *, holder, 8), 0x34, a1, a2, a3, a4, a5, a6, a7, a8);
}
