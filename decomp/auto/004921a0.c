#include "../types/audio_reader.h"

/* opens the path as a WavFile and stores it with its wave format; only PCM files are accepted */
GAME_FN(0x4921a0, THISCALL, uint8_t, PcmReader_Open, (uint8_t *self, uint32_t arg)) {
    PcmReader *reader = (PcmReader *)(self - 0x18);
    WavFile *file = (WavFile *)CALL(WavFile_OpenAny, arg);
    if (file == NULL) {
        return 0;
    }
    WaveFormat *format = (WaveFormat *)VCALL(file, 0x1c);
    reader->format = format;
    if (format == NULL || format->tag != 1) {
        VCALL(file, 8, 1);
        return 0;
    }
    reader->source = (uint32_t)file;
    return 1;
}
