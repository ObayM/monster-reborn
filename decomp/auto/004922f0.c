#include "../decomp.h"

/* adjustor thunk that shifts this by the displacement at [this-4], then jumps to PcmReader_GetDurationMs */
GAME_FN(0x4922f0, THISCALL, uint32_t, PcmReader_GetDurationMsThunk, (uint8_t *self)) {
    uint32_t adjusted = (uint32_t)self - *(uint32_t *)(self - 4);
    return CALL(PcmReader_GetDurationMs, (void *)adjusted);
}
