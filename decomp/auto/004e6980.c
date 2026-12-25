#include "../decomp.h"

/* Inverts 24-bit RGB pixels inside a clamped rectangle of a strided surface. */
static void InvertRGB24_4e6980(uint8_t *p) {
    uint32_t v = (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16);
    v = (~v) & 0xffffffu;
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
}

GAME_FN(0x4e6980, CDECLCALL, uint32_t, Surface_InvertRect24,
        (uint32_t param_1, uint8_t *param_2, uint32_t param_3, int32_t *param_4)) {
    int32_t rect[4];
    int32_t *pr;
    int32_t stride;
    int32_t left, top, right, bottom, width, groups, rem;
    uint32_t base_addr, row_addr, rows;

    pr = (int32_t *)CALL(Canvas_ClipRect, param_2, rect, param_4);

    left = pr[0];
    stride = *(int32_t *)(param_2 + 8);
    base_addr = *(uint32_t *)(param_2 + 4);
    top = pr[1];
    right = pr[2];
    width = (int32_t)((uint32_t)right - (uint32_t)left);
    bottom = pr[3];

    groups = width >> 3;
    rem = width & 7;

    if (top >= bottom) return 0;

    row_addr = base_addr + (uint32_t)top * (uint32_t)stride + (uint32_t)left * 3u;
    rows = (uint32_t)bottom - (uint32_t)top;
    do {
        uint8_t *p = (uint8_t *)row_addr;
        if (groups > 0) {
            int32_t g = groups;
            do {
                InvertRGB24_4e6980(p);
                InvertRGB24_4e6980(p + 3);
                InvertRGB24_4e6980(p + 6);
                InvertRGB24_4e6980(p + 9);
                InvertRGB24_4e6980(p + 12);
                InvertRGB24_4e6980(p + 15);
                InvertRGB24_4e6980(p + 18);
                InvertRGB24_4e6980(p + 21);
                p += 24;
                g--;
            } while (g != 0);
        }
        if (rem > 0) {
            int32_t r = rem;
            do {
                InvertRGB24_4e6980(p);
                p += 3;
                r--;
            } while (r != 0);
        }
        row_addr += (uint32_t)stride;
        rows--;
    } while (rows != 0);

    return 0;
}
