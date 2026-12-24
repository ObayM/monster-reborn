#include "../decomp.h"

/* copies a 4-byte value and a byte into a two-field structure */
GAME_FN(0x458dc0, THISCALL, uint32_t, Struct_Set_458dc0, (void *self, const void *src4, const uint8_t *src1)) {
    uint32_t v = *(const uint32_t *)src4;
    uint8_t b = *src1;
    *(uint32_t *)self = v;
    *((uint8_t *)self + 4) = b;
    return (uint32_t)self;
}
