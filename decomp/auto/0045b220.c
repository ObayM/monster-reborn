#include "../decomp.h"

/* Forwards eight arguments to a virtual method on the object held at this+8 */
GAME_FN(0x45b220, THISCALL, uint32_t, Holder_CallSlot14, (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
                                                   uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    uint32_t obj = FIELD(uint32_t, self, 8);
    uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0);
    uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x14);
    return CALL_THIS(fn, (void *)obj, a1, a2, a3, a4, a5, a6, a7, a8);
}
