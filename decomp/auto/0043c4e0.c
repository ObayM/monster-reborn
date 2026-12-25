#include "../types/std.h"

/* vector<uint32_t>::erase(dest, src): moves [src, last) down over the erased part and shrinks the vector */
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
