#include "../decomp.h"

/* the vtable entry for GetPositionMs: undoes the vtordisp displacement and tail-calls the real function */
GAME_FN(0x491e90, THISCALL, uint32_t, DShowReader_GetPositionMsThunk, (uint8_t *self)) {
    return CALL(DShowReader_GetPositionMs, self - *(int32_t *)(self - 4));
}
