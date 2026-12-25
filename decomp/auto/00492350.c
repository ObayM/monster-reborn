#include "../types/audio_reader.h"

/* position of the source, times 1000, over the format's bytes per second */
GAME_FN(0x492350, THISCALL, uint32_t, PcmReader_GetPositionMs, (uint8_t *self)) {
    void *source = FIELD(void *, self, -0xc);
    uint32_t position = VCALL(source, 0x18);
    WaveFormat *format = FIELD(WaveFormat *, self, -0x10);
    uint64_t scaled = (uint64_t)position * 1000u;
    return CALL(Crt_DivideU64, (uint32_t)scaled, (uint32_t)(scaled >> 32), format->bytes_per_second, 0u);
}
