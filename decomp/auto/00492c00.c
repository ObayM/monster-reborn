#include "../decomp.h"

/* adjusts this by subtracting the value at [this-4], then tail-calls WavFile_Rewind */
GAME_FN(0x492c00, THISCALL, uint32_t, WavFile_RewindThunk, (uint32_t self)) {
    uint32_t offset = *(uint32_t *)(uintptr_t)(self - 4);
    return CALL(WavFile_Rewind, self - offset);
}
