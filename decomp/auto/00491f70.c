#include "../decomp.h"

/* adjustor thunk: subtract the offset stored just before this and tail-call the target */
GAME_FN(0x491f70, THISCALL, uint32_t, DShowReader_GetSizeThunk, (uint8_t *self)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    uint8_t *adjusted = (uint8_t *)((uint32_t)(uint32_t)self - delta);
    return CALL(DShowReader_GetSize, adjusted);
}
