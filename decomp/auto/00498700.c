#include "../types/canvas.h"

/* Blits the clipped part of a source canvas onto this one, skipping pixels of the source's key color. */
GAME_FN(0x498700, THISCALL, uint32_t, Canvas_DrawKeyed,
        (Canvas *self, CanvasRef *source, uint32_t a2, uint32_t a3, uint8_t *a4,
         uint32_t *a5, uint32_t *a6)) {
    /* the source canvas, read before the call as the old code does too */
    Canvas *src = source->canvas;

    uint32_t ret = CALL(Canvas_ClipBlit, self, source, a2, a3, a4, a5, a6);
    if (ret != 0) {
        return 0;
    }

    uint32_t width = (uint32_t)self->dst_right - (uint32_t)self->dst_left;
    uint32_t height = (uint32_t)self->dst_bottom - (uint32_t)self->dst_top;
    uint32_t stride = src->pitch;
    uint32_t srcLeftOffset = (uint32_t)self->src_left << 2;
    uint32_t srcRightOffset = (uint32_t)self->src_right << 2;
    uint32_t destPitch = self->pitch;
    uint32_t srcRowAdvance = (srcLeftOffset - srcRightOffset) + stride;
    uint32_t destRowAdvance = destPitch - (width << 2);
    uint32_t srcAddr = (uint32_t)self->src_top * stride + (uint32_t)src->pixels + srcLeftOffset;
    uint32_t destAddr = destPitch * (uint32_t)self->dst_top + ((uint32_t)self->dst_left << 2) + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t key = src->key_color;
        uint32_t outer = height;

        do {
            uint32_t inner = width;
            do {
                uint32_t color = *(uint32_t *)(uintptr_t)srcAddr;
                srcAddr += 4;
                if (color != key) {
                    *(uint32_t *)(uintptr_t)destAddr = color;
                }
                destAddr += 4;
                inner--;
            } while (inner != 0);

            destAddr += destRowAdvance;
            srcAddr += srcRowAdvance;
            outer--;
        } while (outer != 0);
    } else {
        uint32_t rowSrcOffset = (uint32_t)self->y_step * stride;
        uint32_t xStepBytes = (uint32_t)self->x_step << 2;
        uint32_t xErrorStart = self->x_error;
        uint32_t xAdd = self->x_add;
        uint32_t xWrap = self->x_wrap;
        uint32_t yErrorStart = self->y_error;
        uint32_t yAdd = self->y_add;
        uint32_t yWrap = self->y_wrap;
        uint32_t key = src->key_color;
        uint32_t outer = height;
        uint32_t yError = yErrorStart;

        do {
            uint32_t rowSrc = srcAddr;
            uint32_t xError = xErrorStart;
            uint32_t inner = width;

            do {
                uint32_t color = *(uint32_t *)(uintptr_t)srcAddr;
                srcAddr += xStepBytes;
                if (color != key) {
                    *(uint32_t *)(uintptr_t)destAddr = color;
                }
                destAddr += 4;

                uint32_t previous = xError;
                xError += xAdd;
                if (xError < previous) {
                    srcAddr += 4;
                    xError -= xWrap;
                }
                inner--;
            } while (inner != 0);

            srcAddr = rowSrc;
            destAddr += destRowAdvance;
            srcAddr += rowSrcOffset;

            uint32_t previousY = yError;
            yError += yAdd;
            if (yError < previousY) {
                srcAddr += stride;
                yError -= yWrap;
            }
            outer--;
        } while (outer != 0);
    }

    return 0;
}
