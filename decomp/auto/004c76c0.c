#include "../decomp.h"

/* converts a 16-bit packed value into four bytes, returning the destination pointer */
GAME_FN(0x4c76c0, THISCALL, uint32_t, PackWord_4c76c0, (uint8_t *dst, const uint16_t *src)) {
    uint8_t lo = *(const uint8_t *)src;
    uint16_t v = *src;
    uint8_t b0 = (uint8_t)(lo << 3);
    uint8_t b1 = (uint8_t)((v >> 3) & 0xfc);
    uint8_t b2 = (uint8_t)((v >> 8) & 0xf8);

    dst[1] = b1;
    dst[2] = b2;
    dst[0] = b0;
    dst[3] = 0;
    return (uint32_t)dst;
}
