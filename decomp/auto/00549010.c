#include "../decomp.h"

/* constructor: installs vtable Hook_Vtable, zeroes two fields, sets a flag byte */
GAME_FN(0x549010, THISCALL, void *, Hook_Construct, (void *self)) {
    *(uint32_t *)self = ADDR(Hook_Vtable);
    *(uint32_t *)((char *)self + 4) = 0;
    *(uint32_t *)((char *)self + 8) = 0;
    *(uint8_t *)((char *)self + 0xc) = 1;
    return self;
}
