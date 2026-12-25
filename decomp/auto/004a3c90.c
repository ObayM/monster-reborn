#include "../types/canvas.h"

/* Copies a rectangular pixel region from a source surface into this surface, with
   color-key transparency, using either a simple stride or a fractional-stepped sampler. */
GAME_FN(0x4a3c90, THISCALL, uint32_t, Canvas_FlipKeepAlphaKeyed, (Canvas *self, CanvasRef *src_ref, uint32_t p1, uint32_t p2, uint32_t p3, int32_t *p4, int32_t *p5)) {
    Canvas *src = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, p1, p2, p3, p4, p5) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_gap = self->pitch - (width << 2);
    uint32_t src_pitch = src->pitch;
    uint32_t src_addr = self->src_top * src_pitch + self->src_right * 4 + (uint32_t)src->pixels;
    uint32_t dst_addr = self->pitch * self->dst_top + self->dst_left * 4 + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t key = src->key_color;
        uint32_t src_left = self->src_left;
        uint32_t src_right = self->src_right;
        uint32_t row_jump = src_pitch + (((src_left << 30) - src_left + src_right) << 2);
        uint32_t src_ptr = src_addr;
        uint32_t dst_ptr = dst_addr;
        uint32_t match = key;
        do {
            uint32_t count = width;
            do {
                uint32_t val = *(volatile uint32_t *)(src_ptr - 4);
                src_ptr -= 4;
                /* the match value is replaced with the destination's alpha byte, as in the original */
                if (val != match) {
                    uint32_t old = *(volatile uint32_t *)dst_ptr;
                    match = old & 0xff000000u;
                    *(volatile uint32_t *)dst_ptr = (val & 0x00ffffffu) | match;
                }
                dst_ptr += 4;
            } while (--count != 0);
            dst_ptr += dst_gap;
            src_ptr += row_jump;
        } while (--height != 0);
    } else {
        uint32_t back_step = (uint32_t)(0u - self->x_step) << 2;
        uint32_t row_step = self->y_step * src_pitch;
        uint32_t col_frac = self->x_error;
        uint32_t row_frac = self->y_error;
        uint32_t col_add = self->x_add;
        uint32_t row_add = self->y_add;
        uint32_t col_wrap = self->x_wrap;
        uint32_t row_wrap = self->y_wrap;
        uint32_t key = src->key_color;
        uint32_t src_ptr = src_addr;
        uint32_t dst_ptr = dst_addr;
        do {
            uint32_t row_start = src_ptr;
            uint32_t frac = col_frac;
            uint32_t count = width;
            do {
                uint32_t val = *(volatile uint32_t *)(src_ptr - 4);
                src_ptr += back_step;
                if (val != key) {
                    uint32_t old = *(volatile uint32_t *)dst_ptr;
                    *(volatile uint32_t *)dst_ptr = (val & 0x00ffffffu) | (old & 0xff000000u);
                }
                dst_ptr += 4;
                uint32_t sum = frac + col_add;
                if (sum < frac) {
                    src_ptr -= 4;
                    frac = sum - col_wrap;
                } else {
                    frac = sum;
                }
            } while (--count != 0);
            src_ptr = row_start;
            dst_ptr += dst_gap;
            src_ptr += row_step;
            uint32_t sum = row_frac + row_add;
            if (sum < row_frac) {
                src_ptr += src_pitch;
                row_frac = sum - row_wrap;
            } else {
                row_frac = sum;
            }
        } while (--height != 0);
    }
    return 0;
}
