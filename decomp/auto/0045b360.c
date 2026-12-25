#include "../decomp.h"

/* forwards two arguments to the virtual method at offset 0xe4 of the object stored at this+8 */
GAME_FN(0x45b360, THISCALL, uint32_t, Holder_CallSlotE4, (uint8_t *self, uint32_t arg1, uint32_t arg2)) {
    uint32_t obj = *(uint32_t *)(self + 8);
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtbl + 0xe4);
    return CALL_THIS(fn, (void *)obj, arg1, arg2);
}
