#include "../decomp.h"

/* adds two 15-bit RGB555 colors with per-channel saturation and stores the result in self */
GAME_FN(0x51e830, THISCALL, uint16_t *, Color555_AddSaturate_51e830, (uint16_t *self, uint16_t *other)) {
    uint16_t s = *self;
    uint16_t o = *other;

    uint16_t a = (uint16_t)(((s >> 7) & 0xF8) + ((o >> 7) & 0xF8));
    if (a > 0xFF) {
        a = 0xFF;
    }
    uint8_t a8 = (uint8_t)a & 0xF8;

    uint16_t b = (uint16_t)(((s >> 2) & 0xF8) + ((o >> 2) & 0xF8));
    if (b > 0xFF) {
        b = 0xFF;
    }
    uint8_t b8 = (uint8_t)b & 0xF8;

    uint8_t cs = (uint8_t)((uint8_t)s << 3);
    uint8_t co = (uint8_t)((uint8_t)o << 3);
    uint16_t c = (uint16_t)((uint16_t)cs + (uint16_t)co);
    if (c > 0xFF) {
        c = 0xFF;
    }
    uint8_t c5 = (uint8_t)((uint8_t)c >> 3);

    *self = (uint16_t)(((uint32_t)a8 << 7) | ((uint32_t)b8 << 2) | c5);
    return self;
}
