#include "../decomp.h"

/* stores the high byte of the object's own address at offset 0 and zeroes fields at 0x4, 0x8, 0xc */
GAME_FN(0x44c710, THISCALL, void, sub_44c710, (uint8_t *self)) {
    self[0] = (uint8_t)((uint32_t)self >> 24);
    *(uint32_t *)(self + 4) = 0;
    *(uint32_t *)(self + 8) = 0;
    *(uint32_t *)(self + 0xc) = 0;
}
