#include "../decomp.h"

/* Writes or reads four bytes, by the buffer's mode. */
GAME_FN(0x55d910, THISCALL, uint32_t, ByteBuffer_TransferInt, (uint8_t *self, uint8_t *out)) {
    if (FIELD(uint8_t, self, 0x14) != 0) {
        for (int32_t i = 0; i < 4; i++) {
            uint8_t *pos = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x0c);
            CALL(Vector_InsertBytes, self + 4, pos, 1, out + i);
        }
        return (uint32_t)(uintptr_t)self;
    }

    for (int32_t i = 0; i < 4; i++) {
        uint32_t index = *(volatile uint32_t *)(self + 0x18);
        *(volatile uint32_t *)(self + 0x18) = index + 1;
        uint32_t buf = *(volatile uint32_t *)(self + 8);
        out[i] = *(volatile uint8_t *)(uintptr_t)(buf + index);
    }
    return (uint32_t)(uintptr_t)self;
}
