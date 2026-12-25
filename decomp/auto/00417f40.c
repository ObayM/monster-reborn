#include "../decomp.h"

/* The picture with this number, loading it first if needed. */
GAME_FN(0x417f40, THISCALL, uint32_t, ImageList_Get, (uint32_t *self, uint32_t arg)) {
    volatile uint32_t *pa = &arg;
    uint32_t *obj = (uint32_t *)self[0x50 / 4];
    CALL_THIS(((uint32_t *)*obj)[0], obj, (uint32_t)&arg);
    CALL_THIS(((uint32_t *)*self)[2], self, *pa, 0xffffffff);
    ((uint32_t *)self[0x28 / 4])[*pa] = 0;
    return ((uint32_t *)self[0x60 / 4])[*pa * 2 + 1];
}
