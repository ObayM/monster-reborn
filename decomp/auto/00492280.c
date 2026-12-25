#include "../decomp.h"

/* adjustor thunk: rebases `this` using the offset at [this-4] */
GAME_FN(0x492280, THISCALL, int32_t, PcmReader_ReadThunk, (uint8_t *self, uint32_t buf, uint32_t count)) {
    return CALL(PcmReader_Read, self - *(uint32_t *)(self - 4), buf, count);
}
