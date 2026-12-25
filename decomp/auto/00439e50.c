#include "../decomp.h"

/* computes four 4-byte-stride additive checksum bytes over a buffer and stores their negations in buf[0..3] */
GAME_FN(0x439e50, STDCALL, void, Codec_WriteChecksum, (uint8_t *buf, uint32_t len)) {
    uint8_t *end = buf + len;
    uint8_t *p;
    uint8_t s0 = 0x7d, s1 = 0x13, s2 = 0x8a, s3 = 0xbb;

    for (p = buf + 4; (uintptr_t)p < (uintptr_t)end; p += 4)
        s0 = (uint8_t)(s0 + *p);
    for (p = buf + 5; (uintptr_t)p < (uintptr_t)end; p += 4)
        s1 = (uint8_t)(s1 + *p);
    for (p = buf + 6; (uintptr_t)p < (uintptr_t)end; p += 4)
        s2 = (uint8_t)(s2 + *p);
    for (p = buf + 7; (uintptr_t)p < (uintptr_t)end; p += 4)
        s3 = (uint8_t)(s3 + *p);

    buf[0] = (uint8_t)(~s0 + 1);
    buf[1] = (uint8_t)(~s1 + 1);
    buf[2] = (uint8_t)(~s2 + 1);
    buf[3] = (uint8_t)(~s3 + 1);
}
