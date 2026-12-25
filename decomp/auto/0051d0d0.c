#include "../decomp.h"

/* clamps a rect, converts each 16-bit RGB555 pixel through the palette table at Pixel_MulTable, and plots it */
typedef struct {
    uint32_t f00; /* 0x00 */
    uint32_t f04; /* 0x04 */
    int32_t  f08; /* 0x08 */
} Surface51d0d0;
_Static_assert(offsetof(Surface51d0d0, f04) == 4 && offsetof(Surface51d0d0, f08) == 8, "Surface51d0d0");

static void PlotRemappedPixel_51d0d0(uint32_t dst, uint32_t base16, uint32_t pix)
{
    const uint8_t *tab = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t b = tab[base16 + ((pix & 0x1f) << 3)];
    uint32_t g = tab[base16 + ((pix >> 2) & 0xf8)];
    uint32_t r = tab[base16 + ((pix >> 7) & 0xf8)];
    CALL(Pixel555_Set, (uint8_t *)(uintptr_t)dst, r, g, b);
}

GAME_FN(0x51d0d0, CDECLCALL, uint32_t, Surface_FadeRectAlpha555,
        (uint32_t param_1, Surface51d0d0 *surf, uint32_t shade, int32_t *inRect))
{
    int32_t rect[4];
    uint32_t pr;
    uint32_t *rp;
    uint32_t x0, y0, x1, y1;
    int32_t pitch;
    uint32_t base, width, rem, rows, addr, base16;
    int32_t groups;

    (void)param_1;

    pr = CALL(Canvas_ClipRect, surf, rect, inRect);
    rp = (uint32_t *)(uintptr_t)pr;

    x0 = rp[0];
    y0 = rp[1];
    x1 = rp[2];
    y1 = rp[3];

    pitch = surf->f08;
    base = surf->f04;

    width = x1 - x0;
    rem = width & 7;
    groups = (int32_t)width >> 3;

    if ((int32_t)y0 >= (int32_t)y1)
        return 0;

    rows = y1 - y0;
    addr = base + y0 * (uint32_t)pitch + (x0 << 2);
    base16 = (shade << 8) & 0xffff;

    do {
        uint32_t p = addr;
        int32_t cnt = groups;

        if (cnt > 0) {
            do {
                uint32_t i;
                for (i = 0; i < 8; i++) {
                    uint32_t pix = *(const uint16_t *)(uintptr_t)p;
                    PlotRemappedPixel_51d0d0(p, base16, pix);
                    p += 4;
                }
                cnt--;
            } while (cnt != 0);
        }

        if (rem != 0) {
            uint32_t cnt2 = rem;
            do {
                uint32_t pix = *(const uint16_t *)(uintptr_t)p;
                PlotRemappedPixel_51d0d0(p, base16, pix);
                p += 4;
                cnt2--;
            } while (cnt2 != 0);
        }

        addr += (uint32_t)pitch;
        rows--;
    } while (rows != 0);

    return 0;
}
