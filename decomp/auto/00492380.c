#include "../decomp.h"

/* 492390 for a virtual base */
GAME_FN(0x492380, THISCALL, uint32_t, FromBase_492380, (uint8_t *self, uint32_t a))
{
    guest_shift(8);   /* a jmp */
    return CALL_THIS(AT_sub_492390, self - FIELD(uint32_t, self, -4), a);
}
