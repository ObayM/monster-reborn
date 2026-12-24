#include "../decomp.h"

typedef struct TripleByte { uint8_t b0, b1, b2; } TripleByte;
_Static_assert(offsetof(TripleByte, b0) == 0 && offsetof(TripleByte, b1) == 1 && offsetof(TripleByte, b2) == 2, "TripleByte");

/* copies a 3-byte struct from src to dst, returns dst */
GAME_FN(0x4b1720, THISCALL, uint32_t, TripleByte_Copy_4b1720, (TripleByte *self, TripleByte *src)) {
    self->b2 = src->b2;
    self->b1 = src->b1;
    self->b0 = src->b0;
    return (uint32_t)self;
}
