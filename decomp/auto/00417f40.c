#include "../decomp.h"

/* looks up a slot index via this->0x50's vtable, calls this's vtable[2](idx,-1), clears slot in array at 0x28, returns entry from table at 0x60 (8-byte stride, +4) */
GAME_FN(0x417f40, THISCALL, uint32_t, sub_417f40_417f40, (uint32_t *self, uint32_t arg)) {
    volatile uint32_t *pa = &arg;
    uint32_t *obj = (uint32_t *)self[0x50 / 4];
    CALL_THIS(((uint32_t *)*obj)[0], obj, (uint32_t)&arg);
    CALL_THIS(((uint32_t *)*self)[2], self, *pa, 0xffffffff);
    ((uint32_t *)self[0x28 / 4])[*pa] = 0;
    return ((uint32_t *)self[0x60 / 4])[*pa * 2 + 1];
}
