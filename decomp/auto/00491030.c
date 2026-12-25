#include "../decomp.h"

/* adjustor thunk: rebase `this` by the offset at this-4, then tail-call forwarding the stack argument */
GAME_FN(0x491030, THISCALL, uint32_t, Music_SetLoopingThunk, (uint8_t *self, uint32_t arg)) {
    uint32_t offset = *(uint32_t *)(self - 4);
    uint8_t *adjusted = (uint8_t *)((uint32_t)self - offset);
    return CALL(Music_SetLooping, adjusted, arg);
}
