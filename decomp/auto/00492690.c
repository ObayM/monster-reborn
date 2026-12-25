#include "../decomp.h"

/* adjusts the this pointer by the 32-bit value stored just before it, then tail-calls WavFile_Close */
GAME_FN(0x492690, THISCALL, uint32_t, WavFile_CloseThunk, (uint32_t self)) {
    uint32_t adjusted = self - *(uint32_t *)(self - 4);
    return CALL(WavFile_Close, adjusted);
}
