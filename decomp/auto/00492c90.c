#include "../decomp.h"

GAME_FN(0x492c90, THISCALL, uint32_t, WavFile_GetFormat, (uint8_t *self)) {
    uint32_t offset = *(uint32_t *)(self - 4);
    return *(uint32_t *)(self - offset - 0x3c);
}
