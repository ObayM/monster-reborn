#include "../decomp.h"

/* Reads the generator's whole state from a stream. */
GAME_FN(0x40f180, THISCALL, uint32_t, Rand_Load, (uint8_t *self, uint8_t *src)) {
    uint32_t out_addr = (uint32_t)(uintptr_t)self + 4u;
    uint32_t remaining = 0x270u;

    do {
        if (FIELD(uint8_t, src, 0x14) == 0) {
            for (uint32_t i = 0; i < 4; ++i) {
                uint32_t idx = FIELD(uint32_t, src, 0x18);
                FIELD(uint32_t, src, 0x18) = idx + 1u;
                uint32_t addr = FIELD(uint32_t, src, 0x8) + idx;
                uint8_t b = *(uint8_t *)(uintptr_t)addr;
                *(uint8_t *)(uintptr_t)(out_addr + i) = b;
            }
        } else {
            for (int32_t i = 0; i < 4; ++i) {
                uint32_t pos = FIELD(uint32_t, src, 0xc);
                CALL(Vector_InsertBytes, (uint8_t *)src + 4, pos, 1u,
                          (uint8_t *)(uintptr_t)(out_addr + (uint32_t)i));
            }
        }
        out_addr += 4u;
        remaining -= 1u;
    } while (remaining != 0);

    return CALL(ByteBuffer_TransferInt, (uint8_t *)src,
                     (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)self + 0x9c4u));
}
