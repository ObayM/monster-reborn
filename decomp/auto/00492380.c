#include "../decomp.h"

/* thiscall thunk for the PcmReader base, for a virtual base the this comes from its vbtable */
GAME_FN(0x492380, THISCALL, uint32_t, PcmReader_SeekThunk, (uint8_t *self, uint32_t position))
{
    guest_shift(8);   /* a jmp */
    return CALL_THIS(AT_PcmReader_Seek, self - FIELD(uint32_t, self, -4), position);
}
