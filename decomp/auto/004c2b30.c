#include "../decomp.h"

/* fill a rectangle on a 32-bit-stride surface, writing the low 3 bytes of each pixel from a color */
GAME_FN(0x4c2b30, CDECLCALL, uint32_t, Surface_FillRect24_4c2b30, (uint32_t unused, uint8_t *surf, uint32_t color, uint32_t arg4)) {
    uint32_t buf[4];
    int32_t *r = (int32_t *)CALL_THIS(0x496c10, surf, buf, arg4);
    int32_t x0 = r[0];
    int32_t y0 = r[1];
    int32_t width = r[2] - x0;
    int32_t y1 = r[3];
    uint8_t *base = FIELD(uint8_t *, surf, 4);
    int32_t pitch = FIELD(int32_t, surf, 8);
    int32_t rem = width & 7;
    int32_t n8 = width >> 3;
    uint16_t lo = (uint16_t)color;
    uint8_t hi = (uint8_t)(color >> 16);

    if (y0 < y1) {
        int32_t rows = y1 - y0;
        uint8_t *row = base + y0 * pitch + x0 * 4;
        do {
            uint8_t *p = row;
            int32_t i;
            if (n8 > 0) {
                int32_t b = n8;
                do {
                    for (i = 0; i < 8; i++) {
                        *(uint16_t *)(p + i * 4) = lo;
                        p[i * 4 + 2] = hi;
                    }
                    p += 0x20;
                    b--;
                } while (b != 0);
            }
            if (rem > 0) {
                int32_t c = rem;
                do {
                    *(uint16_t *)p = lo;
                    p[2] = hi;
                    p += 4;
                    c--;
                } while (c != 0);
            }
            row += pitch;
            rows--;
        } while (rows != 0);
    }
    return 0;
}
