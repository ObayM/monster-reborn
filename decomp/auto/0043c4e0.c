#include "../decomp.h"

/* Moves the rest of the vector down over the erased part. */
GAME_FN(0x43c4e0, THISCALL, uint32_t *, Vector_EraseTail32, (void *self, uint32_t *dest, uint32_t *src)) {
    uint32_t *end = FIELD(uint32_t *, self, 8);
    uint32_t *d = dest;
    uint32_t *s = src;
    while (s != end) {
        *d = *s;
        s++;
        d++;
    }
    FIELD(uint32_t *, self, 8) = d;
    return dest;
}
