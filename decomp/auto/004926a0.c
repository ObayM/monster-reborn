#include "../types/audio_reader.h"
#include "../types/game_file.h"

/* closes the embedded file and frees the wave format; the low byte of the result is always 1 */
GAME_FN(0x4926a0, THISCALL, uint32_t, WavFile_Close, (uint8_t *self)) {
    WavFile *wav = (WavFile *)(self - 0x54);
    VCALL(wav->file, GAMEFILE_CLOSE);
    uint32_t freed = 0;
    if (wav->format != NULL) {
        freed = CALL(Crt_Free, wav->format);
        wav->format = NULL;
    }
    /* the upper bytes are whatever Crt_Free left in eax */
    return (freed & 0xffffff00u) | 1;
}
