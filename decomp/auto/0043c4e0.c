#include "../types/std.h"

/* Moves the rest of the vector down over the erased part. */
GAME_FN(0x43c4e0, THISCALL, uint32_t *, Vector_EraseTail32, (Vector *self, uint32_t *dest, uint32_t *src)) {
    uint32_t *last = (uint32_t *)self->last;
    uint32_t *d = dest;
    for (uint32_t *s = src; s != last; s++) {
        *d = *s;
        d++;
    }
    self->last = (uint8_t *)d;
    return dest;
}
