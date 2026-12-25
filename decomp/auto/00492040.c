#include "../types/audio_reader.h"

/* milliseconds for a byte position, given the stream's bytes per second */
GAME_FN(0x492040, THISCALL, uint64_t, DShowReader_BytesToMs, (uint8_t *self, uint32_t bytes)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    DShowReader *reader = (DShowReader *)(self - delta - 0x3c);

    uint32_t product_low = CALL(Crt_Multiply64, bytes, 0, 1000, 0);
    uint64_t product = (((uint64_t)bytes * 1000) & 0xffffffff00000000) | product_low;

    uint32_t bytes_per_second = reader->format.bytes_per_second;
    uint32_t quotient_low = CALL(Crt_DivideU64, (uint32_t)product, (uint32_t)(product >> 32), bytes_per_second, 0);

    uint64_t quotient = product / bytes_per_second;
    return (quotient & 0xffffffff00000000) | quotient_low;
}
