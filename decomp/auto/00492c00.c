#include "../decomp.h"

/* virtual-base adjustor thunk, tail-calling WavFile_Rewind */
GAME_FN(0x492c00, THISCALL, uint32_t, WavFile_RewindThunk, (uint32_t self)) {
    uint32_t vbase = self - *(uint32_t *)(uintptr_t)(self - 4);
    return CALL(WavFile_Rewind, vbase);
}
