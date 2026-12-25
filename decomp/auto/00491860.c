#include "../decomp.h"

/* Adjusts this by the vtordisp at [this-4], then tail-calls AudioReader_GetWaveFormat. */
GAME_FN(0x491860, THISCALL, uint32_t, AudioReader_GetWaveFormatThunk, (uint8_t *self)) {
    return CALL(AudioReader_GetWaveFormat, self - *(uint32_t *)(self - 4));
}
