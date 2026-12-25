#include "../decomp.h"

/* Reads the generator's whole state from a stream: 0x270 words, byte by byte. */
GAME_FN(0x40f180, THISCALL, uint32_t, Rand_Load, (uint8_t *self, uint8_t *src)) {
    uint8_t *out = self + 4;
    uint32_t words = 0x270;

    do {
        if (FIELD(uint8_t, src, 0x14) == 0) {
            for (uint32_t i = 0; i < 4; ++i) {
                uint32_t index = FIELD(uint32_t, src, 0x18);
                FIELD(uint32_t, src, 0x18) = index + 1;
                out[i] = *(uint8_t *)(uintptr_t)(FIELD(uint32_t, src, 0x8) + index);
            }
        } else {
            for (uint32_t i = 0; i < 4; ++i) {
                uint32_t pos = FIELD(uint32_t, src, 0xc);
                CALL(Vector_InsertBytes, src + 4, (uint8_t *)(uintptr_t)pos, 1, &out[i]);
            }
        }
        out += 4;
    } while (--words != 0);

    return CALL(ByteBuffer_TransferInt, src, self + 0x9c4);
}
