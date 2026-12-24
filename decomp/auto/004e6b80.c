#include "../decomp.h"

typedef struct Surface4e6b80 Surface4e6b80;
struct Surface4e6b80 {
    uint32_t field_00; /* 0x00 */
    uint8_t *base;     /* 0x04 */
    int32_t stride;    /* 0x08 */
};
_Static_assert(offsetof(Surface4e6b80, base) == 4 && offsetof(Surface4e6b80, stride) == 8, "Surface4e6b80");

/* Inverts each pixel's low 16-bit word and sets its third byte to 0x0f over the clipped rectangle. */
GAME_FN(0x4e6b80, CDECLCALL, uint32_t, Surface_InvertRect_4e6b80,
        (uint32_t unused1, Surface4e6b80 *surface, uint32_t unused3, int32_t *in_rect))
{
    int32_t rect[4];
    int32_t *r;
    int32_t x0, y0, y1, width, groups, rem;
    int32_t stride;
    uint8_t *base;

    (void)unused1;
    (void)unused3;

    r = (int32_t *)CALL_THIS(0x496c10, surface, rect, in_rect);
    x0 = r[0];
    stride = surface->stride;
    base = surface->base;
    y0 = r[1];
    width = (int32_t)((uint32_t)r[2] - (uint32_t)x0);
    y1 = r[3];
    groups = width >> 3;
    rem = width & 7;

    if (y0 < y1) {
        uint32_t rows = (uint32_t)y1 - (uint32_t)y0;
        uint8_t *row = (uint8_t *)((uint32_t)(uintptr_t)base
                                   + (uint32_t)y0 * (uint32_t)stride
                                   + ((uint32_t)x0 << 2));
        do {
            uint8_t *p = row;
            int32_t i, k;
            if (groups > 0) {
                for (i = 0; i < groups; i++) {
                    for (k = 0; k < 8; k++) {
                        uint16_t w = *(uint16_t *)(void *)p;
                        *(uint16_t *)(void *)p = (uint16_t)~w;
                        p[2] = 0x0f;
                        p += 4;
                    }
                }
            }
            if (rem > 0) {
                for (i = 0; i < rem; i++) {
                    uint16_t w = *(uint16_t *)(void *)p;
                    *(uint16_t *)(void *)p = (uint16_t)~w;
                    p[2] = 0x0f;
                    p += 4;
                }
            }
            row = (uint8_t *)((uint32_t)(uintptr_t)row + (uint32_t)stride);
            rows--;
        } while (rows != 0);
    }
    return 0;
}
