#include "../decomp.h"

/* virtual-base adjustor thunk, tail-calling WavFile_Tell */
GAME_FN(0x492c60, THISCALL, uint32_t, WavFile_TellThunk, (uint32_t self)) {
    uint32_t vbase = self - *(uint32_t *)(uintptr_t)(self - 4);
    guest_shift(4);   /* a jmp */
    return CALL(WavFile_Tell, vbase);
}
