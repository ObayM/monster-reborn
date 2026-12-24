#include "../decomp.h"

GAME_FN(0x45b030, THISCALL, uint32_t, ForwardVirtualCall_45b030,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    void *obj = FIELD(void *, self, 0x08);
    uint32_t *vtbl = *(uint32_t **)obj;
    return CALL_THIS(FIELD(uint32_t, vtbl, 0x94), obj, a1, a2, a3, a4, a5, a6);
}
