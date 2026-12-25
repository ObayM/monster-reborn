#include "../types/std.h"

/* forwards six arguments to the virtual method at vtable offset 0x94 of the object at holder+8 */
GAME_FN(0x45b030, THISCALL, uint32_t, Holder_CallSlot94,
        (uint8_t *holder, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    return VCALL(FIELD(void *, holder, 8), 0x94, a1, a2, a3, a4, a5, a6);
}
