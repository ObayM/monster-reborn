#include "../decomp.h"

/* adjusts an embedded-object pointer back to its owning object, then tail-calls the method at Music_GetPositionMs */
GAME_FN(0x490d50, THISCALL, uint32_t, Music_GetPositionMsThunk, (uint32_t self)) {
    uint32_t owner = self - *(uint32_t *)(self - 4);
    guest_shift(4);   /* a jmp */
    return CALL(Music_GetPositionMs, owner);
}
