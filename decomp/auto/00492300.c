#include "../types/audio_reader.h"

/* duration in milliseconds: the complete reader's byte size, times 1000, over the format's bytes per second */
GAME_FN(0x492300, THISCALL, uint32_t, PcmReader_GetDurationMs, (uint8_t *self)) {
    uint32_t vbtable = FIELD(uint32_t, self, -0x14);
    int32_t to_complete = FIELD(int32_t, vbtable, 4);
    uint8_t *reader = self + to_complete - 0x14;
    uint32_t size = VCALL(reader, READER_GET_SIZE);
    WaveFormat *format = FIELD(WaveFormat *, self, -0x10);
    uint64_t scaled = (uint64_t)size * 1000u;
    return (uint32_t)(scaled / format->bytes_per_second);
}
