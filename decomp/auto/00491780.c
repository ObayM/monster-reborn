#include "../types/audio_reader.h"

/* duration in milliseconds: the stream's size times 1000, divided by the output format's bytes per second */
GAME_FN(0x491780, THISCALL, uint32_t, AcmReader_GetDurationMs, (uint8_t *self)) {
    uint32_t vbtable = FIELD(uint32_t, self, -0x40);
    uint32_t offset = FIELD(uint32_t, vbtable, 0x04);
    uint32_t obj = offset + (uint32_t)(uintptr_t)self - 0x40;
    uint32_t size = VCALL(obj, READER_GET_SIZE);

    uint32_t low = CALL(Crt_Multiply64, size, 0, 1000, 0);
    uint32_t low_part = (size & 0xffff) * 1000;
    uint32_t high_part = (size >> 16) * 1000;
    uint32_t high = ((low_part >> 16) + high_part) >> 16;

    uint32_t bytes_per_second = FIELD(uint32_t, self, -0x30);
    return CALL(Crt_DivideU64, low, high, bytes_per_second, 0);
}
