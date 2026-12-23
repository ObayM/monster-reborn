#include "../decomp.h"

/* fills a clamped rectangle of a surface with a constant value */
typedef struct Surface_4c2c20 {
    uint32_t unknown0;   /* 0x00 */
    uint32_t *data;      /* 0x04 */
    int32_t stride;      /* 0x08 */
} Surface_4c2c20;
_Static_assert(offsetof(Surface_4c2c20, data) == 4 && offsetof(Surface_4c2c20, stride) == 8, "Surface_4c2c20");

GAME_FN(0x4c2c20, CDECLCALL, uint32_t, Surface_FillRect_4c2c20, (uint32_t unused, Surface_4c2c20 *surf, uint32_t value, int32_t *clipIn)) {
    int32_t rect[4];
    uint32_t *pr = (uint32_t *)(uintptr_t)CALL_THIS(0x496c10, surf, rect, clipIn);
    int32_t x0 = (int32_t)pr[0];
    int32_t y0 = (int32_t)pr[1];
    int32_t x1 = (int32_t)pr[2];
    int32_t y1 = (int32_t)pr[3];
    int32_t stride = surf->stride;
    uint32_t *data = surf->data;
    uint32_t w = (uint32_t)x1 - (uint32_t)x0;
    int32_t q = (int32_t)w >> 3;
    uint32_t rem = w & 7u;
    uint32_t rows;
    uint32_t rowAddr;

    if (y0 >= y1) {
        return 0;
    }
    rows = (uint32_t)y1 - (uint32_t)y0;
    rowAddr = (uint32_t)(uintptr_t)data + (uint32_t)y0 * (uint32_t)stride + ((uint32_t)x0 << 2);
    do {
        uint32_t *p = (uint32_t *)(uintptr_t)rowAddr;
        if (q > 0) {
            int32_t n = q;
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
        for (uint32_t i = rem; i != 0; i--) {
            *p++ = value;
        }
        rowAddr += (uint32_t)stride;
    } while (--rows != 0);
    return 0;
}
