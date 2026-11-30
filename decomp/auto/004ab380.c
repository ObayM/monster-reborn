#include "../decomp.h"

/* clears the alpha byte (offset 3 of each 32-bit pixel) in a rect of the surface when the format is 7 or 8 */
GAME_FN(0x4ab380, THISCALL, uint32_t, Surface_ClearAlphaRect_4ab380, (uint8_t *self)) {
    uint32_t buf[4];
    uint32_t r = CALL_THIS(0x4ac200, self);
    if (r != 0) {
        return r;
    }
    int32_t fmt = FIELD(int32_t, self, 0x74);
    if (fmt == 7 || fmt == 8) {
        int32_t *rc = (int32_t *)CALL_THIS(0x496c10, self + 0xc, buf, 0);
        int32_t pitch = FIELD(int32_t, self, 0x14);
        uint8_t *base = FIELD(uint8_t *, self, 0x10);
        int32_t left = rc[0];
        int32_t top = rc[1];
        int32_t w = rc[2] - left;
        int32_t bottom = rc[3];
        int32_t rem = w & 7;
        int32_t n8 = w >> 3;
        if (top < bottom) {
            uint8_t *row = base + top * pitch + left * 4;
            int32_t rows = bottom - top;
            do {
                uint8_t *p = row;
                if (n8 > 0) {
                    int32_t n = n8;
                    do {
                        p[3] = 0; p[7] = 0; p[0xb] = 0; p[0xf] = 0;
                        p[0x13] = 0; p[0x17] = 0; p[0x1b] = 0; p[0x1f] = 0;
                        p += 0x20;
                        n--;
                    } while (n != 0);
                }
                if (rem > 0) {
                    uint8_t *q = p + 3;
                    int32_t n = rem;
                    do {
                        *q = 0;
                        q += 4;
                        n--;
                    } while (n != 0);
                }
                row += pitch;
                rows--;
            } while (rows != 0);
        }
    }
    return CALL_THIS(0x4ac2b0, self);
}
