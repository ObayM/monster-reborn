#include "../types/audio_reader.h"

/* turns a number of seconds into a byte count, using the stream's format */
GAME_FN(0x492010, THISCALL, int32_t, DShowReader_SecondsToBytes, (uint8_t *self, uint32_t seconds)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    DShowReader *reader = (DShowReader *)(self - delta - 0x3c);

    uint32_t bytes = reader->format.block_align;
    bytes *= reader->format.samples_per_second;
    bytes *= seconds;
    return (int32_t)bytes;
}
