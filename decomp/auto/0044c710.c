#include "../decomp.h"

/* initializes a 16-byte object: stores high byte of self at +0, zeros +4/+8/+c, returns self */
GAME_FN(0x44c710, THISCALL, void *, Vector_Construct, (void *self)) {
    ORIG_STACK(uint32_t, 0) = (uint32_t)self;
    *(uint8_t *)self = ORIG_STACK(uint8_t, 3);
    *(uint32_t *)((uint8_t *)self + 4) = 0;
    *(uint32_t *)((uint8_t *)self + 8) = 0;
    *(uint32_t *)((uint8_t *)self + 0xc) = 0;
    return self;
}
