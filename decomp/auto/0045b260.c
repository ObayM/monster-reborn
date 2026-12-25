#include "../decomp.h"

/* forwards eight arguments to a virtual method at offset 0x18 of the object stored at self+8 */
GAME_FN(0x45b260, THISCALL, uint32_t, Holder_CallSlot18, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    uint32_t obj = *(uint32_t *)(self + 8);
    uint32_t vtable = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtable + 0x18);
    return CALL_THIS(fn, obj, a1, a2, a3, a4, a5, a6, a7, a8);
}
