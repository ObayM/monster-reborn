#include "../decomp.h"

/* adjustor thunk: backs this up by the displacement stored at [this-4], then tail-calls the real method */
GAME_FN(0x491750, THISCALL, uint32_t, AcmReader_OpenThunk, (uint8_t *self, uint32_t arg)) {
    return CALL(AcmReader_Open, self - *(uint32_t *)(self - 4), arg);
}
