#include "../decomp.h"

/* forwards seven arguments to the virtual method at offset 0x84 of the object stored at this+8 */
GAME_FN(0x45b180, THISCALL, uint32_t, Holder_CallSlot84, (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    void *obj = *(void **)((uint8_t *)self + 8);
    void *vtbl = *(void **)obj;
    return CALL_THIS(*(uint32_t *)((uint8_t *)vtbl + 0x84), obj, a1, a2, a3, a4, a5, a6, a7);
}
