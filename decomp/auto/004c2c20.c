#include "../decomp.h"

/* fills a clamped rectangle of a surface with a constant value */
typedef struct Surface_4c2c20 {
    uint32_t unknown0;   /* 0x00 */
    uint32_t *pixels;    /* 0x04 */
    int32_t stride;      /* 0x08 */
} Surface_4c2c20;
_Static_assert(offsetof(Surface_4c2c20, pixels) == 4 && offsetof(Surface_4c2c20, stride) == 8, "Surface_4c2c20");

GAME_FN(0x4c2c20, CDECLCALL, uint32_t, Surface_FillRect32, (uint32_t unused, Surface_4c2c20 *surf, uint32_t value, int32_t *clipIn)) {
    int32_t rect[4];
    uint32_t *clip = (uint32_t *)(uintptr_t)CALL(Canvas_ClipRect, surf, rect, clipIn);
    int32_t left = (int32_t)clip[0];
    int32_t top = (int32_t)clip[1];
    int32_t right = (int32_t)clip[2];
    int32_t bottom = (int32_t)clip[3];
    int32_t stride = surf->stride;
    uint32_t *pixels = surf->pixels;
    uint32_t width = (uint32_t)right - (uint32_t)left;
    int32_t chunks = (int32_t)width >> 3;
    uint32_t rest = width & 7;
    uint32_t rows;
    uint32_t row;

    if (top >= bottom) {
        return 0;
    }
    rows = (uint32_t)bottom - (uint32_t)top;
    row = (uint32_t)(uintptr_t)pixels + (uint32_t)top * (uint32_t)stride + ((uint32_t)left << 2);
    do {
        uint32_t *p = (uint32_t *)(uintptr_t)row;
        if (chunks > 0) {
            int32_t n = chunks;
            do {
                p[0] = value;
                p[1] = value;
                p[2] = value;
                p[3] = value;
                p[4] = value;
                p[5] = value;
                p[6] = value;
                p[7] = value;
                p += 8;
            } while (--n != 0);
        }
        for (uint32_t i = rest; i != 0; i--) {
            *p++ = value;
        }
        row += (uint32_t)stride;
    } while (--rows != 0);
    return 0;
}
