#include "../decomp.h"

/* checks the four check bytes at the start of a block; 0 is right */
GAME_FN(0x439ef0, STDCALL, uint32_t, Codec_VerifyChecksum, (const uint8_t *block, uint32_t size)) {
    static const uint8_t start[4] = { 0x7d, 0x13, 0x8a, 0xbb };

    for (int i = 0; i < 4; i++) {
        uint8_t sum = start[i];
        for (const uint8_t *p = block + 4 + i; p < block + size; p += 4) sum += *p;
        if (block[i] != (uint8_t)-sum) return 1;
    }
    return 0;
}
