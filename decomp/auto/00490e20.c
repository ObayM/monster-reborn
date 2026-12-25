#include "../decomp.h"

/* vtordisp adjustor thunk: adjust this, fetch the forwarding object, then tail-dispatch its vtable slot 0x20
   with the caller's stack arguments untouched (the callee's ret pops them) */
GAME_FN(0x490e20, THISCALL, uint32_t, Music_GetFormat, (void *self)) {
    uint32_t base = (uint32_t)(uintptr_t)self;
    uint32_t delta = *(uint32_t *)(uintptr_t)(base - 4);
    uint32_t obj = *(uint32_t *)(uintptr_t)(base - delta - 0x3c);
    if (obj == 0) {
        return 0;
    }
    uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
    return CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x20), (void *)(uintptr_t)obj);
}
