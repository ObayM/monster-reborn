#include "../types/audio_reader.h"

/* size of the data chunk */
GAME_FN(0x492cb0, THISCALL, uint32_t, WavFile_GetDataSize, (void *self)) {
    WavFile *wav = (WavFile *)((uint8_t *)self - *(uint32_t *)((uint8_t *)self - 4) - 0x54);
    return wav->data_size;
}
