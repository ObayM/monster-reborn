#include "../decomp.h"

/* adjustor thunk: drops the offset stored before the object and tail-calls Music_GetPositionMs */
GAME_FN(0x490d50, THISCALL, uint32_t, Music_GetPositionMsThunk, (uint32_t self)) {
    uint32_t owner = self - *(uint32_t *)(uintptr_t)(self - 4);
    guest_shift(4);   /* a jmp */
    return CALL(Music_GetPositionMs, owner);
}
