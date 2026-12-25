#include "../types/std.h"

/* forwards two arguments to the virtual method at offset 0xe4 of the object stored at this+8 */
GAME_FN(0x45b360, THISCALL, uint32_t, Holder_CallSlotE4, (uint8_t *self, uint32_t arg1, uint32_t arg2)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0xe4, arg1, arg2);
}
