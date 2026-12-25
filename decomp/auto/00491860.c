#include "../decomp.h"

/* adjusts the this pointer by the offset stored just before it, then tail-calls AudioReader_GetWaveFormat */
GAME_FN(0x491860, THISCALL, uint32_t, AudioReader_GetWaveFormatThunk, (uint32_t self)) {
    uint32_t adjusted = self - *(uint32_t *)(uintptr_t)(self - 4u);
    return CALL(AudioReader_GetWaveFormat, adjusted);
}
