#include "../decomp.h"

/* adjustor thunk: subtracts the offset stored just before the object from 'this', then tail-jumps to Music_Play */
GAME_FN(0x490b10, THISCALL, uint32_t, Music_PlayThunk, (uint8_t *self)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    return CALL(Music_Play, (uint8_t *)((uint32_t)self - delta));
}
