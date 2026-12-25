#include "../decomp.h"

/* forwards three arguments to the virtual method at vtable offset 0x98 of the object stored at this+8 */
GAME_FN(0x45b080, THISCALL, uint32_t, Holder_CallSlot98, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint8_t *obj = (uint8_t *)FIELD(uint32_t, self, 0x8);
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtbl + 0x98);
    return CALL_THIS(fn, obj, a1, a2, a3);
}
