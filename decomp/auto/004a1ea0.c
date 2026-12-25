#include "../types/canvas.h"

/* reads one unaligned pixel */
static uint32_t ReadPixel(uint32_t addr) {
    return *(uint32_t *)(uintptr_t)addr;
}

static void WritePixel(uint32_t addr, uint32_t pixel) {
    *(uint32_t *)(uintptr_t)addr = pixel;
}

/* half of the table-scaled source color plus the table-scaled destination color, rounded up per byte */
static uint32_t BlendPixel(uint32_t px, uint32_t dest, uint32_t src_weight, uint32_t dest_weight, uint32_t green_weight) {
    uint32_t src_ends = ((px >> 8) | (px << 24)) & 0xff0000ffu;
    uint64_t prod = (uint64_t)src_ends * (uint64_t)src_weight;
    uint32_t scaled_ends = ((uint32_t)prod & 0xff00u) | ((uint32_t)(prod >> 32) >> 24);

    uint32_t greens = ((px & 0xff0000u) >> 16) | ((dest & 0xff0000u) << 8);
    prod = (uint64_t)greens * (uint64_t)green_weight;
    uint32_t src_part = (((uint32_t)prod & 0xff00u) << 8) | scaled_ends;
    uint32_t dest_part = ((uint32_t)(prod >> 32) & 0xff000000u) >> 8;

    uint32_t dest_ends = ((dest >> 8) | (dest << 24)) & 0xff0000ffu;
    prod = (uint64_t)dest_ends * (uint64_t)dest_weight;
    uint32_t dest_sum = (((uint32_t)prod & 0xff00u) | ((uint32_t)(prod >> 32) >> 24)) | dest_part;

    uint32_t both = (src_part & dest_sum) << 1;
    uint32_t either = (src_part ^ dest_sum) & 0xfefefeu;
    uint32_t carry = ((both + either) & 0x1010100u) >> 8;
    uint32_t round = (carry + 0x7f7f7fu) ^ 0x7f7f7fu;
    return ((src_part + dest_sum) - round) | round;
}

/* draws the source rectangle over the destination right to left, blending every pixel through
 * three 256-entry weight tables built from two colors */
GAME_FN(0x4a1ea0, THISCALL, uint32_t, Canvas_FlipAlphaMix,
        (Canvas *self, CanvasRef *src_ref, int32_t dst_x, int32_t dst_y,
         uint32_t color_a, uint32_t color_b, int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *src = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t dst_bottom = self->dst_bottom;
    uint32_t src_left = self->src_left;
    uint32_t dst_top = self->dst_top;
    uint32_t dst_left = self->dst_left;
    uint32_t dst_right = self->dst_right;
    uint32_t src_right = self->src_right;
    uint32_t pitch = self->pitch;
    uint32_t src_top = self->src_top;
    uint32_t dest_pixels = (uint32_t)self->pixels;

    uint32_t src_pitch = src->pitch;
    uint32_t src_pixels = (uint32_t)src->pixels;

    uint32_t rows = dst_bottom - dst_top;
    uint32_t cols = dst_right - dst_left;
    uint32_t src_row_width = ((src_left << 30) - src_left + src_right) << 2;
    uint32_t dst_row_skip = pitch - (cols << 2);

    /* the source is walked right to left, so it starts one pixel before its right edge */
    uint32_t src_base = src_pixels + src_top * src_pitch + src_right * 4;
    uint32_t dst_base = dest_pixels + pitch * dst_top + dst_left * 4;

    /* three 256-entry blend tables in static memory */
    uint32_t *t5_table = (uint32_t *)0x5f5134u;
    uint32_t *t4_table = (uint32_t *)0x5f4d34u;
    uint32_t *t9_table = (uint32_t *)0x5f4934u;

    uint32_t t9_high_step = 0xffu - (color_a >> 16);
    uint32_t t5_low_step = 0xffu - ((color_a >> 8) & 0xffu);
    uint32_t t5_high_step = 0xffu - (color_a & 0xffu);
    uint32_t t9_low_step = color_b >> 16;
    uint32_t t4_low_step = (color_b >> 8) & 0xffu;
    uint32_t t4_high_step = color_b & 0xffu;

    /* each entry is an 8.8 ramp of its step; entry 0xff gets one extra step to reach full strength */
    uint32_t t9_high = 0;
    uint32_t t5_low = 0;
    uint32_t t5_high = 0;
    uint32_t t9_low = 0;
    uint32_t t4_low = 0;
    uint32_t t4_high = 0;
    for (uint32_t i = 0; i < 0x100; i++) {
        if (i == 0xff) {
            t9_high += t9_high_step;
            t5_low += t5_low_step;
            t5_high += t5_high_step;
            t9_low += t9_low_step;
            t4_low += t4_low_step;
            t4_high += t4_high_step;
        }
        t5_table[i] = ((~(t5_low >> 8)) & 0xffu) | ((~(t5_high >> 8)) << 24);
        t4_table[i] = ((t4_high & 0xffffff00u) << 16) | (t4_low >> 8);
        t9_table[i] = ((~(t9_high >> 8)) << 24) | (t9_low >> 8);

        t9_high += t9_high_step;
        t5_low += t5_low_step;
        t5_high += t5_high_step;
        t9_low += t9_low_step;
        t4_low += t4_low_step;
        t4_high += t4_high_step;
    }

    if (self->unscaled == 1) {
        uint32_t row_stride = src_row_width + src->pitch;
        uint32_t src_p = src_base;
        uint32_t dst_p = dst_base;
        uint32_t rows_left = rows;
        do {
            uint32_t cols_left = cols;
            do {
                uint32_t px = ReadPixel(src_p - 4);
                uint32_t idx = px >> 24;
                uint32_t t4 = t4_table[idx];
                uint32_t t5 = t5_table[idx];
                uint32_t t9 = t9_table[idx];
                src_p -= 4;
                uint32_t dest = ReadPixel(dst_p);
                uint32_t blended = BlendPixel(px, dest, t4, t5, t9);
                WritePixel(dst_p, blended);
                dst_p += 4;
            } while (--cols_left != 0);
            dst_p += dst_row_skip;
            src_p += row_stride;
        } while (--rows_left != 0);
    } else {
        uint32_t y_step = self->y_step;
        uint32_t x_step = self->x_step;
        uint32_t scaled_pitch = src->pitch;
        uint32_t x_step4 = (0u - x_step) << 2;
        uint32_t x_acc = self->x_error;
        uint32_t y_acc = self->y_error;
        uint32_t x_inc = self->x_add;
        uint32_t y_inc = self->y_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_wrap = self->y_wrap;
        uint32_t row_stride = y_step * scaled_pitch;
        uint32_t src_p = src_base;
        uint32_t dst_p = dst_base;
        uint32_t y_pos = y_acc;
        uint32_t rows_left = rows;
        do {
            uint32_t row_start = src_p;
            uint32_t x_pos = x_acc;
            uint32_t cols_left = cols;
            do {
                uint32_t px = ReadPixel(src_p - 4);
                uint32_t idx = px >> 24;
                uint32_t t4 = t4_table[idx];
                uint32_t t5 = t5_table[idx];
                uint32_t t9 = t9_table[idx];
                src_p += x_step4;
                uint32_t dest = ReadPixel(dst_p);
                uint32_t blended = BlendPixel(px, dest, t4, t5, t9);
                WritePixel(dst_p, blended);
                dst_p += 4;
                uint32_t next = x_pos + x_inc;
                if (next < x_pos) {
                    src_p -= 4;
                    next -= x_wrap;
                }
                x_pos = next;
            } while (--cols_left != 0);
            src_p = row_start;
            dst_p += dst_row_skip;
            src_p += row_stride;
            uint32_t next = y_pos + y_inc;
            if (next < y_pos) {
                src_p += scaled_pitch;
                next -= y_wrap;
            }
            y_pos = next;
        } while (--rows_left != 0);
    }
    return 0;
}
