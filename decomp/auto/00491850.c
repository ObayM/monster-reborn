#include "../decomp.h"

/* Adjusts this by the vtordisp at [this-4], then tail-calls AudioReader_SetLooping (which only sets AL). */
GAME_FN(0x491850, THISCALL, uint8_t, AudioReader_SetLoopingThunk, (uint8_t *self, uint32_t value)) {
    return (uint8_t)CALL(AudioReader_SetLooping, self - FIELD(uint32_t, self, -4), value);
}
