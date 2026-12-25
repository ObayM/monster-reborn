#include "../decomp.h"

/* copies one byte from src into self+0, then zeroes the three dwords at self+4..self+0xf */
GAME_FN(0x486050, THISCALL, void, Vector_ConstructWithAlloc, (uint8_t *self, uint8_t *src)) {
    *self = *src;
    *(uint32_t *)(self + 4) = 0;
    *(uint32_t *)(self + 8) = 0;
    *(uint32_t *)(self + 0xc) = 0;
}
