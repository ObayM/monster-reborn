#include "../decomp.h"

/* copies the next byte of a stream/buffer to *out, or inserts into a vector once the flag at 0x14 is set */
GAME_FN(0x55d8d0, THISCALL, uint32_t, ByteBuffer_TransferByte, (uint8_t *self, uint8_t *out)) {
    if (FIELD(uint8_t, self, 0x14) != 0) {
        CALL(Vector_InsertBytes, self + 4, FIELD(uint32_t, self, 0x0c), 1, out);
        return (uint32_t)(uintptr_t)self;
    }
    uint32_t index = FIELD(uint32_t, self, 0x18);
    *out = *(uint8_t *)(uintptr_t)(FIELD(uint32_t, self, 0x08) + index);
    FIELD(uint32_t, self, 0x18) = index + 1;
    return (uint32_t)(uintptr_t)self;
}
