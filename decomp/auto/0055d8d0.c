#include "../decomp.h"

/* copies the next byte of a stream/buffer to *out, or inserts into a vector once the flag at 0x14 is set */
GAME_FN(0x55d8d0, THISCALL, uint32_t, Stream_GetByte_55d8d0, (uint8_t *self, uint8_t *out)) {
    if (self[0x14] != 0) {
        CALL(Vector_InsertN_45bc20, self + 4, FIELD(uint32_t, self, 0x0c), 1u, out);
        return (uint32_t)(uintptr_t)self;
    }
    {
        uint32_t idx = FIELD(uint32_t, self, 0x18);
        uint8_t b = *(uint8_t *)(uintptr_t)(FIELD(uint32_t, self, 0x08) + idx);
        *out = b;
        FIELD(uint32_t, self, 0x18) = idx + 1;
    }
    return (uint32_t)(uintptr_t)self;
}
