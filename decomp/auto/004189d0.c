#include "../decomp.h"

/* latches previous state fields, then decodes a 16-bit code: bits 1..5 are split into quotient (returned) and remainder*64 stored back in field 0x24 */
GAME_FN(0x4189d0, THISCALL, uint32_t, sub_4189d0_4189d0, (uint8_t *self, uint16_t *src)) {
    uint16_t v;
    uint32_t k;
    FIELD(uint32_t, self, 0x28) = FIELD(uint32_t, self, 0x30);
    FIELD(uint32_t, self, 0x2c) = FIELD(uint32_t, self, 0x34);
    FIELD(uint16_t, self, 0x26) = FIELD(uint16_t, self, 0x24);
    FIELD(uint8_t, self, 0x22) = 0;
    v = *src;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint16_t, self, 0x24) = v;
    k = (v >> 1) & 0x1f;
    if (k >= 1 && k <= 4) {
        FIELD(uint16_t, self, 0x24) = (uint16_t)(((k % 5) & 0xff) << 6 | (v & 0xc001));
        return k / 5;
    }
    if (k >= 6 && k <= 9) {
        FIELD(uint16_t, self, 0x24) = (uint16_t)((((k % 5) & 0xff) << 6) | (v & 0xc00b) | 0xa);
        return k / 5;
    }
    return k;
}
