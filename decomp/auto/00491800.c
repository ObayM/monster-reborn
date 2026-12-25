#include "../decomp.h"

/* 491810 for a virtual base */
GAME_FN(0x491800, THISCALL, uint32_t, FromBase_491800, (uint8_t *self, uint32_t a))
{
    guest_shift(8);   /* a jmp */
    return CALL(Prepare_491810, self - FIELD(uint32_t, self, -4), a);
}
