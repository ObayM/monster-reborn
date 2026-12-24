#include "../decomp.h"

/* forwards three arguments through the virtual method at vtable offset 0x54 of the object at self+8 */
GAME_FN(0x54b8d0, THISCALL, uint32_t, ForwardVirtualCall_54b8d0, (void *self, uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t obj = FIELD(uint32_t, self, 8);
    uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)obj, 0);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x54);
    return CALL_THIS(fn, (void *)(uintptr_t)obj, a, b, c);
}
