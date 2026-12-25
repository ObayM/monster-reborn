#include "../types/canvas.h"

/* Copies a rectangle of pixels from a source surface to the destination surface, applying a 24-bit mask. */
GAME_FN(0x4a0d40, THISCALL, uint32_t, Canvas_DrawRgb, (Canvas *self, CanvasRef *srcRef, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    Canvas *source = srcRef->canvas;
    if (CALL(Canvas_ClipBlit, self, srcRef, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t sourcePitch = source->pitch;
    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;

    uint32_t dstStride = self->pitch - (width << 2);
    uint32_t srcStride = sourcePitch - (self->src_right << 2) + (self->src_left << 2);

    uint32_t src = self->src_top * sourcePitch + (uint32_t)source->pixels + (self->src_left << 2);
    uint32_t dst = self->pitch * self->dst_top + (self->dst_left << 2) + (uint32_t)self->pixels;

    uint32_t mask = 0xffffff;

    if (self->unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                dst += 4;
                pixel &= mask;
                src += 4;
                *(uint32_t *)(dst - 4) = pixel;
            } while (--cols != 0);
            dst += dstStride;
            src += srcStride;
        } while (--rows != 0);
    } else {
        uint32_t xError = self->x_error;
        uint32_t xAdd = self->x_add;
        uint32_t xWrap = self->x_wrap;
        uint32_t srcXStep = self->x_step << 2;
        uint32_t yError = self->y_error;
        uint32_t yAdd = self->y_add;
        uint32_t yWrap = self->y_wrap;
        uint32_t srcYStep = self->y_step * sourcePitch;
        uint32_t rows = height;

        do {
            uint32_t rowStart = src;
            uint32_t xErrorRow = xError;
            uint32_t cols = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                src += srcXStep;
                pixel &= mask;
                *(uint32_t *)dst = pixel;
                dst += 4;

                uint32_t sum = xErrorRow + xAdd;
                if (sum < xErrorRow) {
                    src += 4;
                    xErrorRow = sum - xWrap;
                } else {
                    xErrorRow = sum;
                }
            } while (--cols != 0);

            src = rowStart + srcYStep;
            dst += dstStride;

            uint32_t sum = yError + yAdd;
            if (sum < yError) {
                src += sourcePitch;
                yError = sum - yWrap;
            } else {
                yError = sum;
            }
        } while (--rows != 0);
    }

    return 0;
}
