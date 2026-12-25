#include "../decomp.h"

/* forwards two arguments to the virtual method at vtable offset 0xdc of the object stored at this+8 */
GAME_FN(0x45b060, THISCALL, uint32_t, Holder_CallSlotDC, (uint8_t *self, uint32_t arg1, uint32_t arg2)) {
    uint8_t *obj = *(uint8_t **)(self + 8);
    uint32_t fn = *(uint32_t *)(*(uint32_t *)obj + 0xdc);
    return CALL_THIS(fn, obj, arg1, arg2);
}
