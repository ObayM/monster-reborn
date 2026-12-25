#include "../decomp.h"

typedef struct Area {
    int32_t left, top, right, bottom;
} Area;

/* sets a picture part's transparency from another picture's lowest byte: up to low it's from_alpha, from high
 * on it's to_alpha, and in between it moves from one to the other. Returns 1 if their sizes differ */
GAME_FN(0x4a0840, THISCALL, uint32_t, Canvas_SetAlphaFromMask,
    (uint8_t *self, uint8_t *mask, int low, int high, int from_alpha, int to_alpha, uint32_t part)) {
    uint32_t *table = (uint32_t *)ADDR(Canvas_MaskAlphaTable);
    uint8_t *mask_bounds = (uint8_t *)CALL(Canvas_GetBounds, FIELD(uint32_t, mask, 8));
    uint8_t *self_bounds = (uint8_t *)CALL(Canvas_GetBounds, self);
    if (FIELD(int, mask_bounds, 8) != FIELD(int, self_bounds, 8)) return 1;
    mask_bounds = (uint8_t *)CALL(Canvas_GetBounds, FIELD(uint32_t, mask, 8));
    self_bounds = (uint8_t *)CALL(Canvas_GetBounds, self);
    if (FIELD(int, mask_bounds, 0xc) != FIELD(int, self_bounds, 0xc)) return 1;

    Area clipped;
    Area area = *(Area *)CALL(Canvas_ClipRect, self, &clipped, part);

    Area *bounds = (Area *)CALL(Canvas_GetBounds, self);
    int width = bounds->right;

    uint32_t *values = (uint32_t *)CALL(Canvas_GetPixels, FIELD(uint32_t, mask, 8));
    uint32_t *pixels = (uint32_t *)CALL(Canvas_GetPixels, self);

    for (int i = 0; i <= low && i < 256; i++)
        table[i] = (uint32_t)from_alpha << 24;
    for (int i = low + 1 < 0 ? 0 : low + 1, step = 1; i < high && i < 256; i++, step++)
        table[i] = (uint32_t)((int)((uint32_t)(to_alpha - from_alpha) * step) / (high - low) + from_alpha) << 24;
    for (int i = high < 0 ? 0 : high; i < 256; i++)
        table[i] = (uint32_t)to_alpha << 24;

    for (int y = area.top; y < area.bottom; y++)
        for (int x = area.left; x < area.right; x++)
            pixels[y * width + x] = table[values[y * width + x] & 0xff] + (pixels[y * width + x] & 0xffffff);
    return 0;
}
