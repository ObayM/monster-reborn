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

GAME_FN(0x4a0a20, THISCALL, uint32_t, Canvas_CopyWithScaledAlpha,
        (uint8_t *self, SrcImage *srcImg, int32_t tintStep, int32_t *clipRect))
{
    uint8_t *infoS = (uint8_t *)(uintptr_t)CALL(Canvas_GetBounds, srcImg->surf);
    uint8_t *infoD = (uint8_t *)(uintptr_t)CALL(Canvas_GetBounds, self);
    if (FIELD(int32_t, infoS, 8) != FIELD(int32_t, infoD, 8))
        return 1;

    infoS = (uint8_t *)(uintptr_t)CALL(Canvas_GetBounds, srcImg->surf);
    infoD = (uint8_t *)(uintptr_t)CALL(Canvas_GetBounds, self);
    if (FIELD(int32_t, infoS, 0xc) != FIELD(int32_t, infoD, 0xc))
        return 1;

    BlitRect out = {0, 0, 0, 0};
    uint32_t rectPtr = CALL(Canvas_ClipRect, self, &out, clipRect);
    uint8_t *rp = (uint8_t *)(uintptr_t)rectPtr;
    int32_t x0 = FIELD(int32_t, rp, 0);
    int32_t y0 = FIELD(int32_t, rp, 4);
    int32_t x1 = FIELD(int32_t, rp, 8);
    int32_t y1 = FIELD(int32_t, rp, 0xc);

    infoD = (uint8_t *)(uintptr_t)CALL(Canvas_GetBounds, self);
    int32_t pitch = FIELD(int32_t, infoD, 8);

    uint32_t baseSrc = CALL(Canvas_GetPixels, srcImg->surf);
    uint8_t *frame = (uint8_t *)guest_frame();
    FIELD(uint32_t, frame, 0x38) = baseSrc;

    uint32_t baseDst = CALL(Canvas_GetPixels, self);
    uint32_t lastTint = Canvas_CopyAlphaLevel;
    FIELD(uint32_t, frame, 0x30) = baseDst;

    if (lastTint != (uint32_t)tintStep) {
        Canvas_CopyAlphaLevel = (uint32_t)tintStep;
        uint32_t acc = 0;
        uint32_t step = (uint32_t)tintStep << 16;
        for (uint32_t i = 0; i < 256; i++) {
            GAME_VAR(uint32_t, ADDR(Canvas_CopyAlphaTable) + i * 4) = acc & 0xff000000u;
            acc += step;
        }
    }

    if (y0 < y1) {
        uint32_t rows = (uint32_t)y1 - (uint32_t)y0;
        uint32_t pixelIndex = (uint32_t)y0 * (uint32_t)pitch + (uint32_t)x0;
        uint32_t dstAddr = baseDst + pixelIndex * 4;
        uint32_t delta = baseSrc - baseDst;
        uint32_t rowBytes = (uint32_t)pitch * 4;
        FIELD(uint32_t, frame, 0x34) = rowBytes;
        FIELD(uint32_t, frame, 0x30) = delta;
        do {
            if (x0 < x1) {
                uint32_t *sp = (uint32_t *)(uintptr_t)(dstAddr + delta);
                uint32_t *dp = (uint32_t *)(uintptr_t)dstAddr;
                uint32_t cnt = (uint32_t)x1 - (uint32_t)x0;
                do {
                    uint32_t v = *sp++;
                    *dp++ = GAME_VAR(uint32_t, ADDR(Canvas_CopyAlphaTable) + (v >> 24) * 4) + (v & 0xffffffu);
                } while (--cnt != 0);
            }
            dstAddr += rowBytes;
            rows--;
        } while (rows != 0);
    }
    return 0;
}
