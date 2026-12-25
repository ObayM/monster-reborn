#include "../types/audio_reader.h"

/* Asks the codec how much input it needs and makes the source ready for it. */
GAME_FN(0x491810, THISCALL, uint8_t, AcmReader_Seek, (uint8_t *self, uint32_t size)) {
    AcmReader *reader = (AcmReader *)(self - 0x40);
    uint32_t bytes = size;
    if (CALL_STD(0x5cff00, reader->acm_stream, size, &bytes, 1)) bytes = 0;

    WavFile *source = (WavFile *)reader->source;
    VCALL(source, 0x10);
    source = (WavFile *)reader->source;
    VCALL(source, 0x14, bytes);
    return 1;
}
