#include "../decomp.h"

/* adjusts this for a virtual base class before calling the real Open */
GAME_FN(0x4934c0, THISCALL, uint32_t, Mp3File_OpenThunk, (uint8_t *self, uint32_t path))
{
    guest_shift(8);   /* a jmp */
    return CALL(Mp3File_Open, self - FIELD(uint32_t, self, -4), path);
}
