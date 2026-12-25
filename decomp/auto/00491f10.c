#include "../types/audio_reader.h"

/* converts the position from milliseconds using the format's bytes per second, then seeks */
GAME_FN(0x491f10, THISCALL, uint32_t, DShowReader_Seek, (uint8_t *self, uint32_t value)) {
    DShowReader *reader = (DShowReader *)(self - *(uint32_t *)(uintptr_t)(self - 4) - 0x3c);
    uint32_t position = reader->stream_1c;
    uint32_t vtable = *(uint32_t *)position;
    uint64_t product = (uint64_t)value * 0x989680ULL;
    uint64_t quotient = product / reader->format.bytes_per_second;
    uint32_t method = *(uint32_t *)(uintptr_t)(vtable + 0x28);
    uint32_t res = CALL_STD(method, position, (uint32_t)quotient, (uint32_t)(quotient >> 32));
    return (res & 0xFFFFFF00u) | (uint32_t)((int32_t)res >= 0);
}
