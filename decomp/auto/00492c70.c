#include "../types/audio_reader.h"
#include "../types/game_file.h"

/* Position inside the data chunk: the file's position minus where the data chunk starts. */
GAME_FN(0x492c70, THISCALL, int32_t, WavFile_Tell, (void *self)) {
    GameFile *file = (GameFile *)((uint8_t *)self - 0x34);
    WavFile *wav = (WavFile *)((uint8_t *)self - 0x54);
    int32_t position = (int32_t)VCALL(file, GAMEFILE_TELL);
    return position - (int32_t)wav->data_start;
}
