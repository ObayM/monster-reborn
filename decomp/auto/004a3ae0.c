#include "../types/canvas.h"

/* blits the source rectangle over the destination, keeping the alpha byte of every destination pixel */
GAME_FN(0x4a3ae0, THISCALL, uint32_t, Canvas_DrawKeepAlpha,
        (Canvas *self, CanvasRef *source, uint32_t dst_x, uint32_t dst_y, uint32_t *src_rect,
         uint32_t *dst_size, uint32_t *clip_rect))
{
    Canvas *src = source->canvas;
    if (CALL(Canvas_ClipBlit, self, source, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0)
        return 0;

    uint32_t srcPitch = (uint32_t)src->pitch;
    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t srcLeft4 = self->src_left * 4;
    uint32_t srcRight4 = self->src_right * 4;

    uint32_t srcRowAdvance = srcPitch - srcRight4 + srcLeft4;
    uint32_t dstRowAdvance = (uint32_t)self->pitch - width * 4;
    uint32_t srcAddr = (uint32_t)src->pixels + (uint32_t)self->src_top * srcPitch + srcLeft4;
    uint32_t dstAddr = (uint32_t)self->pixels
                     + (uint32_t)self->pitch * (uint32_t)self->dst_top
                     + (uint32_t)self->dst_left * 4;

    if (self->unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t srcPixel = *(uint32_t *)srcAddr;
                srcAddr += 4;
                *(uint32_t *)dstAddr = (srcPixel & 0xffffff) | (*(uint32_t *)dstAddr & 0xff000000u);
                dstAddr += 4;
            } while (--cols != 0);
            dstAddr += dstRowAdvance;
            srcAddr += srcRowAdvance;
        } while (--rows != 0);
        return 0;
    }

    uint32_t rowSrcStep = self->y_step * srcPitch;
    uint32_t colSrcStep = self->x_step * 4;
    uint32_t xAccStart = self->x_error;
    uint32_t xAdd = self->x_add;
    uint32_t xWrap = self->x_wrap;
    uint32_t yAcc = self->y_error;
    uint32_t yAdd = self->y_add;
    uint32_t yWrap = self->y_wrap;

    uint32_t rows = height;
    do {
        uint32_t rowStart = srcAddr;
        uint32_t xAcc = xAccStart;
        uint32_t cols = width;
        do {
            uint32_t srcPixel = *(uint32_t *)srcAddr;
            srcAddr += colSrcStep;
            *(uint32_t *)dstAddr = (srcPixel & 0xffffff) | (*(uint32_t *)dstAddr & 0xff000000u);
            dstAddr += 4;
            uint32_t next = xAcc + xAdd;
            if (next < xAcc) {
                srcAddr += 4;
                next -= xWrap;
            }
            xAcc = next;
        } while (--cols != 0);
        srcAddr = rowStart;
        dstAddr += dstRowAdvance;
        srcAddr += rowSrcStep;
        uint32_t next = yAcc + yAdd;
        if (next < yAcc) {
            srcAddr += srcPitch;
            next -= yWrap;
        }
        yAcc = next;
    } while (--rows != 0);
    return 0;
}
