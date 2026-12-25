#include "../decomp.h"

/* copies a clamped rect from srcImg's surface to this surface, adding a palette-derived top byte to each pixel */
typedef struct BlitRect {
    int32_t x0; /* 0x00 */
    int32_t y0; /* 0x04 */
    int32_t x1; /* 0x08 */
    int32_t y1; /* 0x0c */
} BlitRect;
_Static_assert(offsetof(BlitRect, y0) == 4 && offsetof(BlitRect, x1) == 8 && offsetof(BlitRect, y1) == 0xc, "BlitRect");

typedef struct SrcImage {
    uint32_t unk00; /* 0x00 */
    uint32_t unk04; /* 0x04 */
    uint8_t *surf;  /* 0x08 */
} SrcImage;
_Static_assert(offsetof(SrcImage, surf) == 8, "SrcImage");

/* what Canvas_GetBounds points at: left and top, then the size (right and bottom) */
typedef struct BoundsInfo {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t width;  /* 0x08 */
    int32_t height; /* 0x0c */
} BoundsInfo;
_Static_assert(offsetof(BoundsInfo, width) == 8 && offsetof(BoundsInfo, height) == 0xc, "BoundsInfo");

GAME_FN(0x4a0a20, THISCALL, uint32_t, Canvas_CopyWithScaledAlpha,
        (uint8_t *self, SrcImage *srcImg, int32_t tintStep, int32_t *clipRect))
{
    BoundsInfo *srcBounds = (BoundsInfo *)(uintptr_t)CALL(Canvas_GetBounds, srcImg->surf);
    BoundsInfo *dstBounds = (BoundsInfo *)(uintptr_t)CALL(Canvas_GetBounds, self);
    if (srcBounds->width != dstBounds->width)
        return 1;

    srcBounds = (BoundsInfo *)(uintptr_t)CALL(Canvas_GetBounds, srcImg->surf);
    dstBounds = (BoundsInfo *)(uintptr_t)CALL(Canvas_GetBounds, self);
    if (srcBounds->height != dstBounds->height)
        return 1;

    BlitRect out = {0, 0, 0, 0};
    BlitRect *rect = (BlitRect *)(uintptr_t)CALL(Canvas_ClipRect, self, &out, clipRect);
    int32_t x0 = rect->x0;
    int32_t y0 = rect->y0;
    int32_t x1 = rect->x1;
    int32_t y1 = rect->y1;

    dstBounds = (BoundsInfo *)(uintptr_t)CALL(Canvas_GetBounds, self);
    int32_t width = dstBounds->width;

    uint32_t srcPixels = CALL(Canvas_GetPixels, srcImg->surf);
    uint8_t *frame = (uint8_t *)guest_frame();
    FIELD(uint32_t, frame, 0x38) = srcPixels;

    uint32_t dstPixels = CALL(Canvas_GetPixels, self);
    uint32_t lastTint = Canvas_CopyAlphaLevel;
    FIELD(uint32_t, frame, 0x30) = dstPixels;

    if (lastTint != (uint32_t)tintStep) {
        Canvas_CopyAlphaLevel = (uint32_t)tintStep;
        uint32_t acc = 0;
        uint32_t step = (uint32_t)tintStep << 16;
        for (uint32_t i = 0; i < 256; i++) {
            Canvas_CopyAlphaTable[i] = acc & 0xff000000u;
            acc += step;
        }
    }

    if (y0 < y1) {
        uint32_t rows = (uint32_t)y1 - (uint32_t)y0;
        uint32_t pixelIndex = (uint32_t)y0 * (uint32_t)width + (uint32_t)x0;
        uint32_t dst = dstPixels + pixelIndex * 4;
        uint32_t delta = srcPixels - dstPixels;
        uint32_t rowBytes = (uint32_t)width * 4;
        FIELD(uint32_t, frame, 0x34) = rowBytes;
        FIELD(uint32_t, frame, 0x30) = delta;
        do {
            if (x0 < x1) {
                uint32_t *src = (uint32_t *)(uintptr_t)(dst + delta);
                uint32_t *dest = (uint32_t *)(uintptr_t)dst;
                uint32_t count = (uint32_t)x1 - (uint32_t)x0;
                do {
                    uint32_t pixel = *src++;
                    *dest++ = Canvas_CopyAlphaTable[pixel >> 24] + (pixel & 0xffffffu);
                } while (--count != 0);
            }
            dst += rowBytes;
            rows--;
        } while (rows != 0);
    }
    return 0;
}
