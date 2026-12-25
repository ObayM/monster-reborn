#include "../decomp.h"

/* forwards an argument to the virtual method at vtable offset 0xe0 of the object stored at this+8 */
GAME_FN(0x45b100, THISCALL, uint32_t, Holder_CallSlotE0, (uint8_t *self, uint32_t arg)) {
    uint32_t obj = *(uint32_t *)(self + 8);
    uint32_t vtbl = *(uint32_t *)obj;
    return CALL_THIS(*(uint32_t *)(vtbl + 0xe0), obj, arg);
}
