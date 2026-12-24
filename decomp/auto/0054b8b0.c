#include "../decomp.h"

/* tail-forwards to virtual method at vtable offset 0x4c of the object stored at this+8, passing the 4 stack arguments through */
GAME_FN(0x54b8b0, THISCALL, uint32_t, ForwardVirtCall_54b8b0,
        (void *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)) {
    void *obj = FIELD(void *, self, 0x8);
    uint32_t fn = FIELD(uint32_t, FIELD(void *, obj, 0x0), 0x4c);
    return CALL_THIS(fn, obj, a0, a1, a2, a3);
}
