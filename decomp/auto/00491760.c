#include "../decomp.h"

/* adjustor thunk: backs this up by the displacement stored at [this-4], then tail-calls the real method */
GAME_FN(0x491760, THISCALL, uint32_t, AcmReader_ReadThunk, (uint8_t *self, uint8_t *dest, uint32_t size)) {
    return CALL(AcmReader_Read, self - *(uint32_t *)(self - 4), dest, size);
}
