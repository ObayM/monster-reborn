#include "../decomp.h"

/* uses DwordMap_InsertUnique with a stack scratch pair, keeps the upper bytes of the result's second word,
   replaces its low byte, and writes the two-word result to out */
GAME_FN(0x44e060, THISCALL, uint32_t *, Map_InsertObjectList, (void *self, uint32_t *out, uint32_t arg)) {
    uint32_t buf[2];
    buf[0] = ORIG_STACK(uint32_t, 0x0);
    buf[1] = ORIG_STACK(uint32_t, 0x4);
    uint32_t *p = (uint32_t *)CALL(DwordMap_InsertUnique, self, buf, arg);
    uint32_t lo = p[0];
    uint32_t hi = p[1];
    *(uint8_t *)&buf[1] = (uint8_t)hi;
    out[0] = lo;
    out[1] = buf[1];
    return out;
}
