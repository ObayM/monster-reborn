#include "../types/audio_reader.h"

/* the WAVEFORMATEX the file was opened with */
GAME_FN(0x492c90, THISCALL, uint32_t, WavFile_GetFormat, (uint8_t *self)) {
    WavFile *wav = (WavFile *)(self - *(uint32_t *)(self - 4) - 0x54);
    return (uint32_t)wav->format;
}
