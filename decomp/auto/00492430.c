#include "../types/audio_reader.h"

/* Whole seconds only. */
GAME_FN(0x492430, THISCALL, int32_t, PcmReader_MsToBytes, (uint8_t *self, int32_t ms)) {
    uint8_t *reader = self - *(int32_t *)(self - 4);
    WaveFormat *format = FIELD(WaveFormat *, reader, -0x10);
    return ms / 1000 * (int32_t)format->bytes_per_second;
}
