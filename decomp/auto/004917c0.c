#include "../decomp.h"

/* adjustor thunk: backs this up by the displacement stored at [this-4], then jumps to the real method */
GAME_FN(0x4917c0, THISCALL, uint32_t, AcmReader_GetPositionMsThunk, (uint32_t self)) {
    uint32_t owner = self - *(uint32_t *)(self - 4);
    guest_shift(4);   /* a jmp */
    return CALL(AcmReader_GetPositionMs, owner);
}
