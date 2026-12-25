#include "../decomp.h"

/* 492390 for a virtual base */
GAME_FN(0x492380, THISCALL, uint32_t, PcmReader_SeekThunk, (uint8_t *self, uint32_t a))
{
    guest_shift(8);   /* a jmp */
    return CALL_THIS(AT_PcmReader_Seek, self - FIELD(uint32_t, self, -4), a);
}
