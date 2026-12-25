#include "../decomp.h"

/* returns the enclosing object pointer located 0x38 bytes before this */
GAME_FN(0x491f60, THISCALL, uint32_t, AudioReader_GetWaveFormat, (uint32_t self)) {
    return self - 0x38;
}
