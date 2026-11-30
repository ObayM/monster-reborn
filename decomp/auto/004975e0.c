#include "../decomp.h"

/* fills a 32-bit pixel buffer (or a sub-rectangle of it) with a color; returns 1 if there is no buffer */
GAME_FN(0x4975e0, THISCALL, uint32_t, Surface_FillRect_4975e0, (uint8_t *self, int32_t color, int32_t *rect)) {
    uint32_t *buf = FIELD(uint32_t *, self, 0x8);
    if (buf == 0) {
        return 1;
    }
    if (color == -1) {
        color = FIELD(int32_t, self, 0x54);
    }
    if (rect == 0) {
        uint32_t n = (uint32_t)(FIELD(int32_t, self, 0x18) * FIELD(int32_t, self, 0x14));
        uint32_t *p = buf;
        while (n != 0) {
            *p++ = (uint32_t)color;
            n--;
        }
        return 0;
    }
    {
        int32_t y0 = rect[1];
        int32_t y1 = rect[3];
        int32_t x0 = rect[0];
        uint32_t width = (uint32_t)(rect[2] - x0);
        uint8_t *row = (uint8_t *)buf + (uint32_t)((FIELD(int32_t, self, 0x14) * y0 + x0) * 4);
        if (y0 < y1) {
            int32_t rows = y1 - y0;
            do {
                uint32_t *p = (uint32_t *)row;
                uint32_t n = width;
                while (n != 0) {
                    *p++ = (uint32_t)color;
                    n--;
                }
                row += FIELD(int32_t, self, 0x28);
                rows--;
            } while (rows != 0);
        }
    }
    return 0;
}
