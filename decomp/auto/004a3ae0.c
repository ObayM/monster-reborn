#include "../types/canvas.h"

/* blits the source rectangle over the destination, keeping the alpha byte of every destination pixel */
GAME_FN(0x4a3ae0, THISCALL, uint32_t, Canvas_DrawKeepAlpha,
        (Canvas *self, CanvasRef *source, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5))
{
    Canvas *src = source->canvas;
    if (CALL(Canvas_ClipBlit, self, source, arg1, arg2, arg3, arg4, arg5) != 0)
        return 0;

    uint32_t srcPitch = (uint32_t)src->pitch;
    uint32_t width  = (uint32_t)self->dst_right - (uint32_t)self->dst_left;
    uint32_t height = (uint32_t)self->dst_bottom - (uint32_t)self->dst_top;
    uint32_t srcLeft4  = (uint32_t)self->src_left * 4u;
    uint32_t srcRight4 = (uint32_t)self->src_right * 4u;

    uint32_t srcRowAdvance = srcPitch - srcRight4 + srcLeft4;
    uint32_t dstRowAdvance = (uint32_t)self->pitch - width * 4u;
    uint32_t s = (uint32_t)src->pixels + (uint32_t)self->src_top * srcPitch + srcLeft4;
    uint32_t d = (uint32_t)self->pixels
               + (uint32_t)self->pitch * (uint32_t)self->dst_top
               + (uint32_t)self->dst_left * 4u;

    if (self->unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t srcPixel = *(uint32_t *)(uintptr_t)s;
                s += 4;
                uint32_t dstPixel = *(uint32_t *)(uintptr_t)d;
                *(uint32_t *)(uintptr_t)d = (srcPixel & 0x00ffffffu) | (dstPixel & 0xff000000u);
                d += 4;
            } while (--cols != 0);
            d += dstRowAdvance;
            s += srcRowAdvance;
        } while (--rows != 0);
        return 0;
    }

    uint32_t rowSrcStep = (uint32_t)self->y_step * srcPitch;
    uint32_t colSrcStep = (uint32_t)self->x_step * 4u;
    uint32_t xAccStart = (uint32_t)self->x_error;
    uint32_t xAdd = (uint32_t)self->x_add;
    uint32_t xWrap = (uint32_t)self->x_wrap;
    uint32_t yAcc = (uint32_t)self->y_error;
    uint32_t yAdd = (uint32_t)self->y_add;
    uint32_t yWrap = (uint32_t)self->y_wrap;

    uint32_t rows = height;
    do {
        uint32_t rowStart = s;
        uint32_t xAcc = xAccStart;
        uint32_t cols = width;
        do {
            uint32_t srcPixel = *(uint32_t *)(uintptr_t)s;
            s += colSrcStep;
            uint32_t dstPixel = *(uint32_t *)(uintptr_t)d;
            *(uint32_t *)(uintptr_t)d = (srcPixel & 0x00ffffffu) | (dstPixel & 0xff000000u);
            d += 4;
            uint32_t next = xAcc + xAdd;
            if (next < xAcc) {
                s += 4;
                next -= xWrap;
            }
            xAcc = next;
        } while (--cols != 0);
        s = rowStart;
        d += dstRowAdvance;
        s += rowSrcStep;
        uint32_t next = yAcc + yAdd;
        if (next < yAcc) {
            s += srcPitch;
            next -= yWrap;
        }
        yAcc = next;
    } while (--rows != 0);
    return 0;
}
