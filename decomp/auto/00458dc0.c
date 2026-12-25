#include "../decomp.h"

/* copies a 4-byte value and a flag byte into the pair */
GAME_FN(0x458dc0, THISCALL, uint32_t, Pair_SetValueFlag, (void *self, const uint32_t *value_src, const uint8_t *flag_src)) {
    uint32_t value = *value_src;
    uint8_t flag = *flag_src;
    *(uint32_t *)self = value;
    *((uint8_t *)self + 4) = flag;
    return (uint32_t)self;
}
