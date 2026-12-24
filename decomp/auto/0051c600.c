#include "../decomp.h"

static void RemapPixel3(uint8_t *p, uint32_t edx_val, uint8_t *table)
{
    uint32_t t0 = table[p[0]];
    uint32_t t1 = table[p[1]];
    uint32_t t2 = table[p[2]];
    CALL_FAST(0x4d9c90, p, edx_val, t0, t1, t2);
}

/* Remaps the pixels of the clamped rectangle through a 256-byte table selected by pal_id */
GAME_FN(0x51c600, CDECLCALL, uint32_t, ImgBuf_RemapRect_51c600,
        (uint32_t param_1, uint8_t *img, int32_t pal_id, int32_t *rect_in))
{
    int32_t local_rect[4];
    int32_t *rect;
    uint32_t base;
    int32_t stride;
    int32_t left, top, right, bottom;
    int32_t diff;
    int32_t groups;
    uint32_t rem;
    uint8_t *table;
    uint32_t rows;
    uint8_t *row;

    (void)param_1;
    rect = (int32_t *)CALL_THIS(0x496c10, img, local_rect, rect_in);
    base = FIELD(uint32_t, img, 4);
    stride = FIELD(int32_t, img, 8);
    left = rect[0];
    top = rect[1];
    right = rect[2];
    bottom = rect[3];
    diff = (int32_t)((uint32_t)right - (uint32_t)left);
    groups = (int32_t)(((uint32_t)diff >> 3) | ((diff < 0) ? 0xE0000000u : 0u));
    rem = (uint32_t)diff & 7u;
    if (top >= bottom) {
        return 0;
    }
    table = (uint8_t *)(0xa2ee04u + ((uint32_t)pal_id << 8));
    rows = (uint32_t)bottom - (uint32_t)top;
    row = (uint8_t *)(base + (uint32_t)top * (uint32_t)stride + (uint32_t)left * 3u);

    for (;;) {
        uint8_t *p = row;
        if (groups > 0) {
            int32_t gi = groups;
            uint8_t *q = p;
            do {
                RemapPixel3(q, (uint32_t)table[q[1]], table);
                RemapPixel3(q + 3, (uint32_t)q[3], table);
                RemapPixel3(q + 6, (uint32_t)q[6], table);
                RemapPixel3(q + 9, (uint32_t)q[9], table);
                RemapPixel3(q + 12, (uint32_t)q[12], table);
                RemapPixel3(q + 15, (uint32_t)q[15], table);
                RemapPixel3(q + 18, (uint32_t)q[18], table);
                RemapPixel3(q + 21, (uint32_t)q[21], table);
                q += 24;
            } while (--gi != 0);
            p = q;
        }
        if (rem != 0) {
            uint32_t i = rem;
            uint8_t *q = p;
            do {
                uint32_t b0 = q[0];
                uint32_t b1 = q[1];
                uint32_t b2 = q[2];
                uint32_t t0 = table[b0];
                uint32_t t1 = table[b1];
                uint32_t t2 = table[b2];
                q[1] = (uint8_t)t1;
                q[0] = (uint8_t)t0;
                q[2] = (uint8_t)t2;
                q += 3;
            } while (--i != 0);
        }
        row = (uint8_t *)((uint32_t)row + (uint32_t)stride);
        if (--rows == 0) {
            break;
        }
    }
    return 0;
}
