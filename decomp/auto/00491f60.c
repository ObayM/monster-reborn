#include "../decomp.h"

/* this points at the reader's trailing virtual base; its WaveFormat sits 0x38 bytes before it */
GAME_FN(0x491f60, THISCALL, uint32_t, AudioReader_GetWaveFormat, (uint8_t *self)) {
    return (uint32_t)(self - 0x38);
}
