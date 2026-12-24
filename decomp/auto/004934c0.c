#include "../decomp.h"

/* 492d00 for a virtual base */
GAME_FN(0x4934c0, THISCALL, uint32_t, FromBase_4934c0, (uint8_t *self, uint32_t a))
{
    guest_shift(8);   /* a jmp */
    return CALL_THIS(0x492d00, self - FIELD(uint32_t, self, -4), a);
}
