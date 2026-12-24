#include "../decomp.h"

/* transforms a 4-byte vector using two 64K lookup tables and zeroes the top byte */
GAME_FN(0x4edc90, THISCALL, uint8_t *, ByteVec_Transform_4edc90,
        (uint8_t *a, uint8_t *b, uint32_t offset, uint32_t idx)) {
    const uint8_t *t1 = (const uint8_t *)0xa2ee04;
    const uint8_t *t2 = (const uint8_t *)0xa3ed04;

    uint32_t k1 = (uint32_t)t1[((uint32_t)b[3] << 8) + offset] << 8;
    uint32_t k2 = (uint32_t)t2[idx] << 8;

    a[2] = (uint8_t)(t1[k1 + b[2]] + t1[k2 + a[2]]);
    a[1] = (uint8_t)(t1[k1 + b[1]] + t1[k2 + a[1]]);
    a[0] = (uint8_t)(t1[k1 + b[0]] + t1[k2 + a[0]]);
    a[3] = 0;

    return a;
}
