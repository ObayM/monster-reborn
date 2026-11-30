#include "../decomp.h"

/* Surface pixel read: returns the pixel at (x, y) converted to 0xRRGGBB-style 24-bit value, 0xffffffff if out of range */
GAME_FN(0x4aa660, THISCALL, uint32_t, Surface_GetPixel_4aa660, (void *self, int32_t x, int32_t y)) {
    if (CALL_THIS(0x4ac200, self) != 0) {
        return 0;
    }
    if (x < 0 || y < 0 || x >= FIELD(int32_t, self, 0x20) || y >= FIELD(int32_t, self, 0x24)) {
        CALL_THIS(0x4ac2b0, self);
        return 0xffffffffu;
    }
    uint32_t fmt = FIELD(uint32_t, self, 0x74);
    uint8_t *row = (uint8_t *)(uintptr_t)(FIELD(uint32_t, self, 0x10) + (uint32_t)(FIELD(int32_t, self, 0x14) * y));
    uint32_t r = 0;
    uint8_t *p;
    uint32_t v;
    switch (fmt) {
    case 3:
    case 10:
        p = row + (uint32_t)x * (fmt == 3 ? 2u : 4u);
        v = *(uint16_t *)p;
        r = ((((v >> 3) & 0xfc) | (((v << 3) & 0xff) << 8)) << 8) | ((v >> 8) & 0xf8);
        break;
    case 4:
    case 0xb:
        p = row + (uint32_t)x * (fmt == 4 ? 2u : 4u);
        v = *(uint16_t *)p;
        r = ((((v >> 2) & 0xf8) | (((v << 3) & 0xff) << 8)) << 8) | ((v >> 7) & 0xf8);
        break;
    case 5:
        p = row + (uint32_t)x * 3u;
        r = ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | p[2];
        break;
    case 6:
        p = row + (uint32_t)x * 3u;
        r = ((uint32_t)p[2] << 16) | ((uint32_t)p[1] << 8) | p[0];
        break;
    case 7:
        p = row + (uint32_t)x * 4u;
        r = ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | p[2];
        break;
    case 0xc:
        p = row + (uint32_t)x * 4u;
        r = ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | p[2];
        break;
    case 8:
    case 0xd:
        p = row + (uint32_t)x * 4u;
        r = ((uint32_t)p[2] << 16) | ((uint32_t)p[1] << 8) | p[0];
        break;
    default:
        r = 0;
        break;
    }
    CALL_THIS(0x4ac2b0, self);
    return r;
}
