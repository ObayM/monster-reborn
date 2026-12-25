#include "../decomp.h"

/* adjusts an embedded-object pointer back to its owning object, then tail-calls the method at WavFile_Tell */
GAME_FN(0x492c60, THISCALL, uint32_t, WavFile_TellThunk, (uint32_t self)) {
    uint32_t owner = self - *(uint32_t *)(self - 4);
    guest_shift(4);   /* a jmp */
    return CALL(WavFile_Tell, owner);
}
