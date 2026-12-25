#include "../decomp.h"

/* adjustor thunk: rebase this by the displacement at this-4, then tail-call the real method */
GAME_FN(0x491030, THISCALL, uint32_t, Music_SetLoopingThunk, (uint8_t *self, uint32_t value)) {
    uint8_t *adjusted = self - FIELD(uint32_t, self, -4);
    return CALL(Music_SetLooping, adjusted, value);
}
