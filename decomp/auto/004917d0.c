#include "../types/audio_reader.h"

/* Converts the source's position to milliseconds. */
GAME_FN(0x4917d0, THISCALL, uint32_t, AcmReader_GetPositionMs, (uint8_t *self)) {
    AcmReader *reader = (AcmReader *)(self - 0x40);
    WavFile *source = (WavFile *)reader->source;
    uint32_t position = VCALL(source, 0x18);
    uint32_t bytes_per_second = reader->source_format->bytes_per_second;

    uint32_t low = CALL(Crt_Multiply64, position, 0, 1000, 0);
    uint32_t high = (uint32_t)(((uint64_t)position * 1000) >> 32);
    return CALL(Crt_DivideU64, low, high, bytes_per_second, 0);
}
