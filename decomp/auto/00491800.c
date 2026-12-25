#include "../decomp.h"

/* Adjusts this by the vtordisp at [this-4], then jumps to AcmReader_Seek. */
GAME_FN(0x491800, THISCALL, uint32_t, AcmReader_SeekThunk, (uint8_t *self, uint32_t size)) {
    guest_shift(8);   /* a jmp */
    return CALL(AcmReader_Seek, self - FIELD(uint32_t, self, -4), size);
}
