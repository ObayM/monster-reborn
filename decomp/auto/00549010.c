#include "../decomp.h"

/* constructor: installs vtable 0x5dc9a4, zeroes two fields, sets a flag byte */
GAME_FN(0x549010, THISCALL, void *, sub_549010, (void *self)) {
    *(uint32_t *)self = 0x5dc9a4;
    *(uint32_t *)((char *)self + 4) = 0;
    *(uint32_t *)((char *)self + 8) = 0;
    *(uint8_t *)((char *)self + 0xc) = 1;
    return self;
}
