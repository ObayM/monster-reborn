#include "../types/audio_reader.h"
#include "../types/game_file.h"

/* rewinds the underlying file and seeks back to where the data chunk starts */
GAME_FN(0x492c10, THISCALL, uint32_t, WavFile_Rewind, (void *self)) {
    GameFile *file = (GameFile *)((uint8_t *)self - 0x34);
    WavFile *wav = (WavFile *)((uint8_t *)self - 0x54);

    VCALL(file, GAMEFILE_REWIND);
    return VCALL(file, GAMEFILE_SEEK, wav->data_start);
}
