#include "../decomp.h"

/* forwards two arguments to the virtual method at vtable offset 0xd8 of the object at this+8 */
GAME_FN(0x45b0e0, THISCALL, uint32_t, Holder_CallSlotD8, (uint32_t self, uint32_t a, uint32_t b)) {
    uint32_t obj = *(uint32_t *)(self + 8);
    uint32_t vtbl = *(uint32_t *)obj;
    return CALL_THIS(*(uint32_t *)(vtbl + 0xd8), obj, a, b);
}
