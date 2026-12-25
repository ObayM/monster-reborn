#include "../types/audio_reader.h"

/* bytes for a number of seconds: block align times samples per second, times the seconds */
GAME_FN(0x492400, THISCALL, uint32_t, PcmReader_SecondsToBytes, (void *self, int32_t scale)) {
    uint8_t *reader = (uint8_t *)self - *(uint32_t *)((uint8_t *)self - 4);
    WaveFormat *format = FIELD(WaveFormat *, reader, -0x10);
    return format->block_align * format->samples_per_second * (uint32_t)scale;
}
