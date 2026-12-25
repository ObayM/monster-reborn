#include "../decomp.h"

/* adjusts the this pointer by the vtordisp offset stored just before it, then tail-calls PcmReader_GetPositionMs */
GAME_FN(0x492340, THISCALL, uint32_t, PcmReader_GetPositionMsThunk, (void *self)) {
    uint32_t offset = *(uint32_t *)((uint8_t *)self - 4);
    return CALL(PcmReader_GetPositionMs, (uint8_t *)self - offset);
}
