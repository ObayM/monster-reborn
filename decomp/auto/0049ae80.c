#include "../types/canvas.h"

/* averages two pixels per channel, with the carry trick the blitters share */
static uint32_t AveragePixel(uint32_t src, uint32_t dst)
{
    uint32_t t = ((src & dst) << 1) + ((src ^ dst) & 0xfefefefe);
    t = (((t & 0x01010100) >> 8) + 0x7f7f7f) ^ 0x7f7f7f;
    return (src + dst - t) | t;
}

/* pixels are read and written through these, so the loops can walk by pitch bytes */
static inline uint32_t Pixel_Read(const uint8_t *at)
{
    uint32_t color;
    __builtin_memcpy(&color, at, 4);
    return color;
}

static inline void Pixel_Write(uint8_t *at, uint32_t color)
{
    __builtin_memcpy(at, &color, 4);
}

/* the pixel one row (as a byte offset) and column into a canvas */
static inline uint8_t *Pixel_Of(Canvas *canvas, int32_t row_bytes, int32_t column)
{
    return (uint8_t *)canvas->pixels + row_bytes + column * 4;
}

/* add-blends the source onto the destination, reading the source rows right to left */
GAME_FN(0x49ae80, THISCALL, uint32_t, Canvas_FlipAdd,
        (Canvas *dst, CanvasRef *src_ref, int32_t dst_x, int32_t dst_y,
         int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *src = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, dst, src_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t rows = dst->dst_bottom - dst->dst_top;
    uint32_t cols = dst->dst_right - dst->dst_left;

    uint32_t dstRowGap = dst->pitch - (cols << 2);
    uint32_t srcPitch = src->pitch;

    uint8_t *dstPixel = Pixel_Of(dst, dst->pitch * dst->dst_top, dst->dst_left);
    uint8_t *srcPixel = Pixel_Of(src, dst->src_top * srcPitch, dst->src_right);

    if (dst->unscaled == 1) {
        uint32_t srcLeft = dst->src_left;
        uint32_t srcRight = dst->src_right;
        uint32_t srcRowGap = srcPitch + (((srcLeft << 30) - srcLeft + srcRight) * 4u);

        uint32_t rowsLeft = rows;
        do {
            uint32_t colsLeft = cols;
            do {
                srcPixel -= 4;
                Pixel_Write(dstPixel, AveragePixel(Pixel_Read(srcPixel), Pixel_Read(dstPixel)));
                dstPixel += 4;
            } while (--colsLeft != 0);

            dstPixel += dstRowGap;
            srcPixel += srcRowGap;
        } while (--rowsLeft != 0);

        return 0;
    }

    uint32_t srcStep = (0u - dst->x_step) << 2;
    uint32_t srcRowAdvance = dst->y_step * srcPitch;

    uint32_t xErr = dst->x_error;
    uint32_t xAdd = dst->x_add;
    uint32_t xWrap = dst->x_wrap;
    uint32_t yErr = dst->y_error;
    uint32_t yAdd = dst->y_add;
    uint32_t yWrap = dst->y_wrap;

    uint32_t rowsLeft = rows;
    do {
        uint8_t *rowStart = srcPixel;
        uint32_t xErrRow = xErr;
        uint32_t colsLeft = cols;

        do {
            Pixel_Write(dstPixel, AveragePixel(Pixel_Read(srcPixel - 4), Pixel_Read(dstPixel)));
            dstPixel += 4;

            srcPixel += srcStep;

            uint32_t prevX = xErrRow;
            xErrRow += xAdd;
            if (xErrRow < prevX) {
                srcPixel -= 4;
                xErrRow -= xWrap;
            }
        } while (--colsLeft != 0);

        dstPixel += dstRowGap;
        srcPixel = rowStart + srcRowAdvance;

        uint32_t prevY = yErr;
        yErr += yAdd;
        if (yErr < prevY) {
            srcPixel += srcPitch;
            yErr -= yWrap;
        }
    } while (--rowsLeft != 0);

    return 0;
}
