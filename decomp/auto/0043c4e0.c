#include "../decomp.h"

/* copies the range [src, this->end) down to dest, sets this->end to the new end, returns dest (vector erase helper) */
GAME_FN(0x43c4e0, THISCALL, uint32_t *, Vec_CopyDownSetEnd_43c4e0, (void *self, uint32_t *dest, uint32_t *src)) {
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
