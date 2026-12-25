#include "../decomp.h"

/* inserts with a stack scratch pair, keeps the upper bytes of the result's second word,
   replaces its low byte, and writes the two-word result to out */
GAME_FN(0x44e060, THISCALL, uint32_t *, Map_InsertObjectList, (void *self, uint32_t *out, uint32_t arg)) {
    uint32_t entry[2];
    entry[0] = ORIG_STACK(uint32_t, 0x0);
    entry[1] = ORIG_STACK(uint32_t, 0x4);
    uint32_t *result = (uint32_t *)CALL(DwordMap_InsertUnique, self, entry, arg);
    uint32_t value = result[0];
    uint32_t count = result[1];
    *(uint8_t *)&entry[1] = (uint8_t)count;
    out[0] = value;
    out[1] = entry[1];
    return out;
}
