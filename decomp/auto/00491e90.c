#include "../decomp.h"

/* adjusts this by the value stored immediately before it and tail-calls DShowReader_GetPositionMs */
GAME_FN(0x491e90, THISCALL, uint32_t, DShowReader_GetPositionMsThunk, (uint8_t *self)) {
    return CALL(DShowReader_GetPositionMs, self - *(int32_t *)(self - 4));
}
