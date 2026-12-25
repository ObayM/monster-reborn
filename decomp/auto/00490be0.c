#include "../decomp.h"

/* adjusts an embedded-object pointer back to its owning object, then tail-calls the method at Music_IsPlaying */
GAME_FN(0x490be0, THISCALL, uint32_t, Music_IsPlayingThunk, (uint8_t *self)) {
    uint8_t *owner = self - *(uint32_t *)(self - 4);
    return CALL(Music_IsPlaying, owner);
}
