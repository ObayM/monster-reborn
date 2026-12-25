/* Mirrored drawing */
#include "../types/canvas.h"
#include "../pixels.h"

/* draws a mirrored region of the source canvas into this one, skipping pixels equal to the key color */
GAME_FN(0x499de0, THISCALL, uint32_t, Canvas_FlipKeyed,
        (Canvas *self, CanvasRef *source, int32_t arg2, int32_t arg3,
         int32_t *arg4, int32_t *arg5, int32_t *arg6))
{
    Canvas *src = source->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, source, arg2, arg3, arg4, arg5, arg6) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_stride = self->pitch - width * 4;
    uint32_t src_pitch = src->pitch;
    uint8_t *src_pos = (uint8_t *)src->pixels + self->src_top * src_pitch + self->src_right * 4;
    uint8_t *dst_pos = (uint8_t *)self->pixels + self->pitch * self->dst_top + self->dst_left * 4;
    uint32_t key = src->key_color;

    if (self->unscaled == 1) {
        uint32_t left = self->src_left;
        uint32_t src_step = src_pitch + (((left << 30) - left + self->src_right) << 2);

        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                src_pos -= 4;
                uint32_t pixel = *(uint32_t *)src_pos;
                if (pixel != key)
                    *(uint32_t *)dst_pos = pixel;
                dst_pos += 4;
            } while (--cols != 0);
            dst_pos += dst_stride;
            src_pos += src_step;
        } while (--rows != 0);
        return 0;
    }

    uint32_t src_x_step = (uint32_t)-self->x_step << 2;
    uint32_t src_row_step = self->y_step * src_pitch;
    uint32_t x_error = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_error = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;

    uint32_t rows = height;
    do {
        uint32_t cols = width;
        uint8_t *pos = src_pos;
        uint32_t x = x_error;

        do {
            uint32_t pixel = *(uint32_t *)(pos - 4);
            pos += src_x_step;
            if (pixel != key)
                *(uint32_t *)dst_pos = pixel;
            dst_pos += 4;
            uint32_t x_next = x + x_add;
            if (x_next < x) {
                pos -= 4;
                x_next -= x_wrap;
            }
            x = x_next;
        } while (--cols != 0);

        dst_pos += dst_stride;
        src_pos += src_row_step;
        uint32_t y_next = y_error + y_add;
        if (y_next < y_error) {
            src_pos += src_pitch;
            y_next -= y_wrap;
        }
        y_error = y_next;
    } while (--rows != 0);
    return 0;
}

/* copies a transformed rectangular region from a source surface into this surface, reading it back to front */
GAME_FN(0x499f90, THISCALL, uint32_t, Canvas_Flip, (Canvas *self, CanvasRef *source_ref,
    int32_t dst_x, int32_t dst_y, int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *source = source_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0) {
        return 0;
    }

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_row_skip = self->pitch - width * 4;
    uint32_t dst = (uint32_t)(uintptr_t)self->pixels + self->pitch * self->dst_top + self->dst_left * 4;

    uint32_t source_pitch = source->pitch;
    uint32_t src = (uint32_t)(uintptr_t)source->pixels + self->src_top * source_pitch + self->src_right * 4;

    if (self->unscaled == 1) {
        uint32_t src_row_skip = source_pitch + (self->src_right - self->src_left) * 4;

        uint32_t rows_left = height;
        do {
            uint32_t columns_left = width;
            do {
                uint32_t pixel = *(uint32_t *)(src - 4);
                src -= 4;
                *(uint32_t *)dst = pixel;
                dst += 4;
                columns_left--;
            } while (columns_left != 0);

            dst += dst_row_skip;
            src += src_row_skip;
            rows_left--;
        } while (rows_left != 0);
    } else {
        uint32_t src_pixel_step = (0u - self->x_step) << 2;
        uint32_t src_row_step = self->y_step * source_pitch;
        uint32_t x_acc_start = self->x_error;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_acc = self->y_error;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;

        uint32_t rows_left = height;
        do {
            uint32_t row_src = src;
            uint32_t x_acc = x_acc_start;
            uint32_t columns_left = width;

            do {
                uint32_t pixel = *(uint32_t *)(src - 4);
                src += src_pixel_step;
                *(uint32_t *)dst = pixel;
                dst += 4;

                uint32_t x_next = x_acc + x_add;
                if (x_next < x_acc) {
                    src += 0xfffffffcu;
                    x_next -= x_wrap;
                }
                x_acc = x_next;
                columns_left--;
            } while (columns_left != 0);

            src = row_src;
            dst += dst_row_skip;
            src += src_row_step;

            uint32_t y_next = y_acc + y_add;
            if (y_next < y_acc) {
                src += source_pitch;
                y_next -= y_wrap;
            }
            y_acc = y_next;
            rows_left--;
        } while (rows_left != 0);
    }

    return 0;
}

/* the average of two pixels */
static inline uint32_t HalfPixel(uint32_t src, uint32_t dst) {
    return (src & dst) + (((src ^ dst) >> 1) & 0x7f7f7f);
}

/* Blends the source half and half into this canvas mirrored left to right, skipping the key color. Always returns 0. */
GAME_FN(0x49a140, THISCALL, uint32_t, Canvas_FlipHalfKeyed,
        (Canvas *self, CanvasRef *source, int32_t x, int32_t y, int32_t *src_rect, int32_t *dst_size,
         int32_t *clip)) {
    Canvas *from = source->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, source, x, y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t pitch = self->pitch;
    uint32_t row_skip = pitch - width * 4;
    uint32_t src_pitch = from->pitch;
    uint32_t src = self->src_top * src_pitch + self->src_right * 4 + (uint32_t)from->pixels;
    uint32_t dst = pitch * self->dst_top + self->dst_left * 4 + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t key = from->key_color;
        uint32_t row_step = src_pitch + (self->src_right - self->src_left) * 4;
        uint32_t row = height;
        do {
            uint32_t column = width;
            do {
                uint32_t pixel = *(uint32_t *)(src - 4);
                if (pixel != key)
                    *(uint32_t *)dst = HalfPixel(pixel, *(uint32_t *)dst);
                src -= 4;
                dst += 4;
            } while (--column != 0);
            dst += row_skip;
            src += row_step;
        } while (--row != 0);
        return 0;
    }

    uint32_t y_step = self->y_step * src_pitch;
    uint32_t x_step = (0u - self->x_step) * 4;
    uint32_t x_error = self->x_error;
    uint32_t y_error = self->y_error;
    uint32_t x_add = self->x_add;
    uint32_t y_add = self->y_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_wrap = self->y_wrap;
    uint32_t key = from->key_color;
    uint32_t row = height;

    do {
        uint32_t row_start = src;
        uint32_t error = x_error;
        uint32_t column = width;
        do {
            uint32_t pixel = *(uint32_t *)(src - 4);
            if (pixel != key)
                *(uint32_t *)dst = HalfPixel(pixel, *(uint32_t *)dst);
            src += x_step;
            dst += 4;
            uint32_t before = error;
            error += x_add;
            if (error < before) {
                src -= 4;
                error -= x_wrap;
            }
        } while (--column != 0);

        src = row_start + y_step;
        dst += row_skip;
        uint32_t before = y_error;
        y_error += y_add;
        if (y_error < before) {
            src += src_pitch;
            y_error -= y_wrap;
        }
    } while (--row != 0);

    return 0;
}

/* per-pixel average of two colors */
static uint32_t BlendAverage(uint32_t a, uint32_t b)
{
    return (a & b) + (((a ^ b) >> 1) & 0x7f7f7f);
}

/* blends the mirrored source at half strength into the destination rect, with fixed-point sub-pixel stepping */
GAME_FN(0x49a320, THISCALL, uint32_t, Canvas_FlipHalf,
        (Canvas *self, CanvasRef *source, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6))
{
    Canvas *src_canvas = source->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, source, p2, p3, p4, p5, p6) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_pitch = self->pitch;
    uint32_t src_pitch = src_canvas->pitch;
    uint8_t *dst = (uint8_t *)(dst_pitch * self->dst_top + 4 * self->dst_left + (uint32_t)self->pixels);
    uint8_t *src = (uint8_t *)(self->src_top * src_pitch + 4 * self->src_right + (uint32_t)src_canvas->pixels);
    uint32_t dst_row_step = dst_pitch - (width << 2);

    if (self->unscaled == 1) {
        /* the row is walked backwards, starting at its right end */
        uint32_t src_left = self->src_left;
        uint32_t src_row_step = src_pitch + 4 * ((src_left << 30) - src_left + self->src_right);
        uint32_t x = width;
        uint32_t y = height;

        do {
            do {
                uint32_t from_pix = *(uint32_t *)(src - 4);
                uint32_t to_pix = *(uint32_t *)dst;
                src -= 4;
                *(uint32_t *)dst = BlendAverage(from_pix, to_pix);
                dst += 4;
                x--;
            } while (x != 0);
            dst += dst_row_step;
            src += src_row_step;
            x = width;
            y--;
        } while (y != 0);
        return 0;
    }

    uint32_t x_step = self->x_step;
    uint32_t src_step = (0u - x_step) << 2;
    uint32_t src_row_step = self->y_step * src_pitch;
    uint32_t x_error = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_acc = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;
    uint32_t x = width;
    uint32_t y = height;

    do {
        uint8_t *row_src = src;
        uint32_t x_acc = x_error;

        do {
            uint32_t from_pix = *(uint32_t *)(src - 4);
            uint32_t to_pix = *(uint32_t *)dst;

            *(uint32_t *)dst = BlendAverage(from_pix, to_pix);
            src += src_step;
            dst += 4;

            uint32_t next = x_acc + x_add;
            if (next < x_acc) {
                src -= 4;
                next -= x_wrap;
            }
            x_acc = next;
            x--;
        } while (x != 0);

        src = row_src + src_row_step;
        dst += dst_row_step;
        x = width;

        uint32_t next_y = y_acc + y_add;
        if (next_y < y_acc) {
            src += src_pitch;
            next_y -= y_wrap;
        }
        y_acc = next_y;
        y--;
    } while (y != 0);
    return 0;
}

/* blends one source pixel into a destination pixel, byte by byte, with the two weight colors */
static uint32_t BlendPixel(uint32_t src, uint32_t dst, uint32_t src_weight, uint32_t dst_weight, uint32_t mix_weight)
{
    uint32_t src_rot = ((src >> 8) | (src << 24)) & 0xff0000ffu;
    uint32_t mix = ((src & 0xff0000u) >> 16) | ((dst & 0xff0000u) << 8);

    uint64_t prod = (uint64_t)src_rot * (uint64_t)src_weight;
    uint32_t src_sum = ((uint32_t)prod & 0xff00u) | ((uint32_t)(prod >> 32) >> 24);

    prod = (uint64_t)mix * (uint64_t)mix_weight;
    src_sum = (((uint32_t)prod & 0xff00u) << 8) | src_sum;
    uint32_t carry = ((uint32_t)(prod >> 32) & 0xff000000u) >> 8;

    uint32_t dst_rot = ((dst >> 8) | (dst << 24)) & 0xff0000ffu;
    prod = (uint64_t)dst_rot * (uint64_t)dst_weight;
    uint32_t dst_sum = (((uint32_t)prod & 0xff00u) | ((uint32_t)(prod >> 32) >> 24)) | carry;

    uint32_t half = ((src_sum & dst_sum) << 1) + ((src_sum ^ dst_sum) & 0xfefefeu);
    half &= 0x01010100u;
    half >>= 8;
    half += 0x7f7f7fu;
    half ^= 0x7f7f7fu;

    return ((src_sum + dst_sum) - half) | half;
}

/* color-keyed mix blit of a horizontally mirrored block of pixels, scaled or not */
GAME_FN(0x49a500, THISCALL, uint32_t, Canvas_FlipMixKeyed,
        (Canvas *self, CanvasRef *src_ref, int32_t dst_x, int32_t dst_y, uint32_t weight_dst,
         uint32_t weight_src, int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *source = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t dst_left = self->dst_left;
    uint32_t dst_right = self->dst_right;
    uint32_t dst_bottom = self->dst_bottom;
    uint32_t width = dst_right - dst_left;
    uint32_t dst_top = self->dst_top;
    uint32_t height = dst_bottom - dst_top;
    uint32_t dst_pitch = self->pitch;
    uint32_t dst_row = dst_pitch * dst_top;
    uint32_t width_bytes = width << 2;
    uint32_t dst_row_gap = dst_pitch - width_bytes;

    uint32_t src_pitch = source->pitch;
    uint32_t src_top = self->src_top;
    uint32_t src_row = src_top * src_pitch;
    uint32_t src_right = self->src_right;
    uint32_t src_start = src_row + (src_right << 2) + (uint32_t)source->pixels;

    /* the left edge is read a second time, as the original does */
    uint32_t dst_left_again = self->dst_left;
    uint32_t dst_start = dst_row + (dst_left_again << 2) + (uint32_t)self->pixels;

    uint8_t unscaled = self->unscaled;

    if (unscaled == 1) {
        uint32_t key = source->key_color;
        uint32_t src_left = self->src_left;

        /* (src_left << 30) - src_left, doubled up, moves the source pointer back one row width */
        uint32_t back = (src_left << 30) - src_left;
        back += src_right;
        uint32_t src_row_step = src_pitch + (back << 2);

        uint32_t src_weight = ((weight_src >> 8) | (weight_src << 24)) & 0xff0000ffu;
        uint32_t dst_weight = ((weight_dst >> 8) | (weight_dst << 24)) & 0xff0000ffu;
        uint32_t mix_weight = ((weight_src & 0xff0000u) >> 16) | ((weight_dst & 0xff0000u) << 8);

        uint32_t src_ptr = src_start;
        uint32_t dst_ptr = dst_start;
        uint32_t pixels_left = width;
        uint32_t rows_left = height;

        do {
            do {
                uint32_t src = *(uint32_t *)(src_ptr - 4);
                src_ptr -= 4;

                if (src != key) {
                    uint32_t dst = *(uint32_t *)dst_ptr;
                    *(uint32_t *)dst_ptr = BlendPixel(src, dst, src_weight, dst_weight, mix_weight);
                }

                dst_ptr += 4;
            } while (--pixels_left != 0);

            dst_ptr += dst_row_gap;
            src_ptr += src_row_step;
            pixels_left = width;
        } while (--rows_left != 0);

        return 0;
    }

    uint32_t y_step = self->y_step;
    uint32_t x_step = self->x_step;
    uint32_t src_back_step = (0u - x_step) << 2;
    uint32_t src_row_step = y_step * src_pitch;

    uint32_t x_error = self->x_error;
    uint32_t y_error = self->y_error;
    uint32_t x_add = self->x_add;
    uint32_t y_add = self->y_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_wrap = self->y_wrap;
    uint32_t key = source->key_color;

    uint32_t src_weight = ((weight_src >> 8) | (weight_src << 24)) & 0xff0000ffu;
    uint32_t dst_weight = ((weight_dst >> 8) | (weight_dst << 24)) & 0xff0000ffu;
    uint32_t mix_weight = ((weight_src & 0xff0000u) >> 16) | ((weight_dst & 0xff0000u) << 8);

    uint32_t src_ptr = src_start;
    uint32_t dst_ptr = dst_start;
    uint32_t y_run = y_error;
    uint32_t pixels_left = width;
    uint32_t rows_left = height;

    do {
        uint32_t row_src = src_ptr;
        uint32_t x_run = x_error;

        do {
            uint32_t src = *(uint32_t *)(src_ptr - 4);
            src_ptr += src_back_step;

            if (src != key) {
                uint32_t dst = *(uint32_t *)dst_ptr;
                *(uint32_t *)dst_ptr = BlendPixel(src, dst, src_weight, dst_weight, mix_weight);
            }

            dst_ptr += 4;

            uint32_t old_x_run = x_run;
            x_run += x_add;
            if (x_run < old_x_run) {
                src_ptr -= 4;
                x_run -= x_wrap;
            }
        } while (--pixels_left != 0);

        src_ptr = row_src;
        dst_ptr += dst_row_gap;
        src_ptr += src_row_step;
        pixels_left = width;

        uint32_t old_y_run = y_run;
        y_run += y_add;
        if (y_run < old_y_run) {
            src_ptr += src_pitch;
            y_run -= y_wrap;
        }
    } while (--rows_left != 0);

    return 0;
}

static uint32_t Load32(uint32_t addr) {
    return *(uint32_t *)(uintptr_t)addr;
}

static void Store32(uint32_t addr, uint32_t value) {
    *(uint32_t *)(uintptr_t)addr = value;
}

static uint32_t Ror8Mask(uint32_t x) {
    return ((x >> 8) | (x << 24)) & 0xff0000ffu;
}

/* combines a source word and a destination word using two pre-multiplied color words */
static uint32_t MixPixel(uint32_t src, uint32_t dest, uint32_t color2_a, uint32_t color2_b, uint32_t color1_a) {
    uint32_t rot = Ror8Mask(src);
    uint64_t wide = (uint64_t)rot * color2_a;
    uint32_t src_part = ((uint32_t)wide & 0xff00u) | ((uint32_t)(wide >> 32) >> 24);

    uint32_t mid = ((src & 0xff0000u) >> 16) | ((dest & 0xff0000u) << 8);
    wide = (uint64_t)mid * color2_b;
    src_part |= ((uint32_t)wide & 0xff00u) << 8;
    uint32_t carry = ((uint32_t)(wide >> 32) & 0xff000000u) >> 8;

    rot = Ror8Mask(dest);
    wide = (uint64_t)rot * color1_a;
    uint32_t dest_part = (((uint32_t)wide & 0xff00u) | ((uint32_t)(wide >> 32) >> 24)) | carry;

    uint32_t both = (((dest_part & src_part) << 1) + ((dest_part ^ src_part) & 0xfefefeu)) & 0x1010100u;
    uint32_t adjust = (both >> 8) + 0x7f7f7fu;
    adjust ^= 0x7f7f7fu;
    return ((src_part + dest_part) - adjust) | adjust;
}

/* scaled, color blended blit from a source surface into this canvas, reading the source right to left */
GAME_FN(0x49a8a0, THISCALL, uint32_t, Canvas_FlipMix,
        (Canvas *self, CanvasRef *source, uint32_t p2, uint32_t p3, uint32_t color1, uint32_t color2,
         uint32_t p6, uint32_t p7, uint32_t p8))
{
    Canvas *src_canvas = source->canvas;
    if (CALL(Canvas_ClipFlipBlit, self, source, p2, p3, p6, p7, p8) != 0) {
        return 0;
    }

    uint32_t rows = self->dst_bottom - self->dst_top;
    uint32_t cols = self->dst_right - self->dst_left;
    uint32_t dst_stride = self->pitch - cols * 4;
    uint32_t src_pitch = src_canvas->pitch;
    uint32_t src = (uint32_t)src_canvas->pixels + self->src_top * src_pitch + self->src_right * 4;
    uint32_t dst = (uint32_t)self->pixels + self->pitch * self->dst_top + self->dst_left * 4;

    uint32_t color2_a = Ror8Mask(color2);
    uint32_t color2_b = ((color2 & 0xff0000u) >> 16) | ((color1 & 0xff0000u) << 8);
    uint32_t color1_a = Ror8Mask(color1);

    if (self->unscaled == 1) {
        uint32_t row_advance = src_pitch + (self->src_right - self->src_left) * 4;
        uint32_t row = rows;
        do {
            uint32_t col = cols;
            do {
                uint32_t pixel = Load32(src - 4);
                src -= 4;
                Store32(dst, MixPixel(pixel, Load32(dst), color2_a, color2_b, color1_a));
                dst += 4;
            } while (--col != 0);
            dst += dst_stride;
            src += row_advance;
        } while (--row != 0);
    } else {
        uint32_t src_step = (0u - (uint32_t)self->x_step) << 2;
        uint32_t x_add = self->x_add;
        uint32_t y_add = self->y_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_wrap = self->y_wrap;
        uint32_t x_frac = self->x_error;
        uint32_t y_frac = self->y_error;
        uint32_t row_advance = self->y_step * src_pitch;

        uint32_t row = rows;
        do {
            uint32_t pixel_src = src;
            uint32_t frac = x_frac;
            uint32_t col = cols;
            do {
                uint32_t pixel = Load32(pixel_src - 4);
                pixel_src += src_step;
                Store32(dst, MixPixel(pixel, Load32(dst), color2_a, color2_b, color1_a));
                dst += 4;
                uint32_t next = frac + x_add;
                if (next < frac) {
                    pixel_src -= 4;
                    next -= x_wrap;
                }
                frac = next;
            } while (--col != 0);
            dst += dst_stride;
            src += row_advance;
            uint32_t next = y_frac + y_add;
            if (next < y_frac) {
                src += src_pitch;
                next -= y_wrap;
            }
            y_frac = next;
        } while (--row != 0);
    }

    return 0;
}

/* Averages two pixels per channel, folding the carry bytes back in so nothing saturates */
static uint32_t FlipAddKeyed_BlendPixel(uint32_t src, uint32_t dst)
{
    uint32_t sum = ((src & dst) << 1) + ((src ^ dst) & 0x00fefefeu);
    uint32_t carry = (sum & 0x01010100u) >> 8;
    uint32_t fixup = (carry + 0x007f7f7fu) ^ 0x007f7f7fu;
    return ((src + dst) - fixup) | fixup;
}

/* Blits a rectangular region with colour-keyed per-pixel blending and two selectable scan modes */
GAME_FN(0x49ac40, THISCALL, uint32_t, Canvas_FlipAddKeyed, (Canvas *self, CanvasRef *src_ref, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    Canvas *surface = src_ref->canvas;
    if (CALL(Canvas_ClipFlipBlit, self, src_ref, arg2, arg3, arg4, arg5, arg6) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t pitch = self->pitch;
    uint32_t row_delta = pitch - (width << 2);
    uint32_t stride = surface->pitch;
    uint32_t src_addr = self->src_top * stride + (self->src_right << 2) + (uint32_t)surface->pixels;
    uint32_t dst_addr = pitch * self->dst_top + (self->dst_left << 2) + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t key = surface->key_color;
        uint32_t src_left = self->src_left;
        uint32_t x_return = (src_left << 30) - src_left + self->src_right;
        uint32_t row_step = stride + (x_return << 2);
        uint32_t column = width;
        uint32_t row = height;

        do {
            do {
                uint32_t pixel = *(uint32_t *)(uintptr_t)(src_addr - 4);
                src_addr -= 4;
                if (pixel != key) {
                    uint32_t dst = *(uint32_t *)(uintptr_t)dst_addr;
                    *(uint32_t *)(uintptr_t)dst_addr = FlipAddKeyed_BlendPixel(pixel, dst);
                }
                dst_addr += 4;
                column--;
            } while (column != 0);

            dst_addr += row_delta;
            src_addr += row_step;
            column = width;
            row--;
        } while (row != 0);
    } else {
        uint32_t key = surface->key_color;
        uint32_t inner_delta = (0u - (uint32_t)self->x_step) << 2;
        uint32_t outer_add = self->y_step * stride;
        uint32_t x_error = self->x_error;
        uint32_t y_acc = self->y_error;
        uint32_t x_add = self->x_add;
        uint32_t y_add = self->y_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_wrap = self->y_wrap;
        uint32_t column = width;
        uint32_t row = height;

        do {
            uint32_t row_base = src_addr;
            uint32_t x_acc = x_error;

            do {
                uint32_t pixel = *(uint32_t *)(uintptr_t)(src_addr - 4);
                if (pixel != key) {
                    uint32_t dst = *(uint32_t *)(uintptr_t)dst_addr;
                    *(uint32_t *)(uintptr_t)dst_addr = FlipAddKeyed_BlendPixel(pixel, dst);
                }

                src_addr += inner_delta;
                dst_addr += 4;

                {
                    uint32_t prev = x_acc;
                    x_acc += x_add;
                    if (x_acc < prev) {
                        src_addr -= 4;
                        x_acc -= x_wrap;
                    }
                }
                column--;
            } while (column != 0);

            src_addr = row_base;
            dst_addr += row_delta;
            src_addr += outer_add;

            {
                uint32_t prev = y_acc;
                y_acc += y_add;
                if (y_acc < prev) {
                    src_addr += stride;
                    y_acc -= y_wrap;
                }
            }

            column = width;
            row--;
        } while (row != 0);
    }

    return 0;
}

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

/* takes the source's channels away from the destination's, stopping at zero */
static inline uint32_t SubPixel(uint32_t src, uint32_t dst) {
    uint32_t not_dst = ~dst;
    uint32_t sum = ((src & not_dst) << 1) + ((src ^ not_dst) & 0xfefefe);
    uint32_t carry = (sum & 0x01010100) >> 8;
    uint32_t full = (carry + 0x7f7f7f) ^ 0x7f7f7f;
    return (dst | full) - (src | full);
}

/* draws the source flipped left to right onto this canvas, subtracting every pixel the color key leaves */
GAME_FN(0x49b0c0, THISCALL, uint32_t, Canvas_FlipSubKeyed,
        (Canvas *self, CanvasRef *source, int32_t x, int32_t y, int32_t *src_rect, int32_t *dst_size,
         int32_t *clip)) {
    Canvas *from = source->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, source, x, y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t pitch = self->pitch;
    uint32_t row_skip = pitch - width * 4;
    uint32_t src_pitch = from->pitch;
    uint32_t src = self->src_top * src_pitch + self->src_right * 4 + (uint32_t)from->pixels;
    uint32_t dst = pitch * self->dst_top + self->dst_left * 4 + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t key = from->key_color;
        uint32_t row_step = src_pitch + (self->src_right - self->src_left) * 4;
        uint32_t row = height;
        do {
            uint32_t column = width;
            do {
                src -= 4;
                uint32_t pixel = *(uint32_t *)src;
                if (pixel != key)
                    *(uint32_t *)dst = SubPixel(pixel, *(uint32_t *)dst);
                dst += 4;
            } while (--column != 0);
            dst += row_skip;
            src += row_step;
        } while (--row != 0);
        return 0;
    }

    uint32_t x_step = (0u - self->x_step) * 4;
    uint32_t x_error = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_error = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;
    uint32_t y_step = self->y_step * src_pitch;
    uint32_t key = from->key_color;
    uint32_t row = height;

    do {
        uint32_t error = x_error;
        uint32_t row_start = src;
        uint32_t column = width;
        do {
            uint32_t pixel = *(uint32_t *)(src - 4);
            if (pixel != key)
                *(uint32_t *)dst = SubPixel(pixel, *(uint32_t *)dst);
            src += x_step;
            dst += 4;
            uint32_t before = error;
            error += x_add;
            if (error < before) {
                src -= 4;
                error -= x_wrap;
            }
        } while (--column != 0);
        dst += row_skip;

        uint32_t before = y_error;
        src = row_start + y_step;
        y_error += y_add;
        if (y_error < before) {
            src += src_pitch;
            y_error -= y_wrap;
        }
    } while (--row != 0);

    return 0;
}

/* per pixel: dst - src, with the per channel borrows worked out in parallel */
static uint32_t FlipSub_BlendPixel(uint32_t src, uint32_t dst)
{
    uint32_t flip = ~dst;
    uint32_t generate = src & flip;
    uint32_t propagate = src ^ flip;

    generate <<= 1;
    propagate &= 0x00fefefe;
    generate += propagate;
    generate &= 0x01010100;
    generate >>= 8;
    generate += 0x007f7f7f;
    generate ^= 0x007f7f7f;

    return (dst | generate) - (src | generate);
}

/* byte addresses are kept as numbers, so they can step off the front of a row while sampling backwards */
static uint32_t Pixel_Load(const void *addr) { return *(const uint32_t *)addr; }

static void Pixel_Store(void *addr, uint32_t value) { *(uint32_t *)addr = value; }

/* blends a clipped source surface into the destination with stepped sampling */
GAME_FN(0x49b300, THISCALL, uint32_t, Canvas_FlipSub,
        (Canvas *self, CanvasRef *src_ref, uint32_t dst_x, uint32_t dst_y,
         int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *src = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0) {
        return 0;
    }

    uint32_t dst_bottom = self->dst_bottom;
    uint32_t dst_left = self->dst_left;
    uint32_t dst_right = self->dst_right;
    uint32_t dst_top = self->dst_top;
    uint32_t dst_pitch = self->pitch;

    uint32_t row_count = dst_bottom - dst_top;
    uint32_t col_count = dst_right - dst_left;
    uint32_t dst_row_advance = dst_pitch - (col_count << 2);

    uint32_t src_pitch = src->pitch;
    uint32_t src_right = self->src_right;

    uint8_t *src_addr = (uint8_t *)src->pixels + self->src_top * src_pitch + (src_right << 2);
    uint8_t *dst_addr = (uint8_t *)self->pixels + dst_pitch * dst_top + (dst_left << 2);

    if (self->unscaled == 1) {
        uint32_t src_left = self->src_left;
        /* shifted by 30 here and by 2 below, so the src_left term wraps back to minus itself */
        uint32_t src_row_step = src_pitch + (((src_left << 30) - src_left + src_right) << 2);
        uint32_t rows = row_count;

        do {
            uint32_t cols = col_count;
            do {
                uint32_t src_word = Pixel_Load(src_addr - 4);
                src_addr -= 4;

                uint32_t dst_word = Pixel_Load(dst_addr);
                Pixel_Store(dst_addr, FlipSub_BlendPixel(src_word, dst_word));
                dst_addr += 4;
            } while (--cols != 0);

            dst_addr += dst_row_advance;
            src_addr += src_row_step;
        } while (--rows != 0);

        return 0;
    }

    uint32_t src_back_step = (0u - self->x_step) << 2;
    uint32_t row_src_step = self->y_step * src_pitch;

    uint32_t x_error_start = self->x_error;
    uint32_t y_error = self->y_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;

    uint32_t rows = row_count;

    do {
        uint32_t x_error = x_error_start;
        uint8_t *row_src_addr = src_addr;
        uint32_t cols = col_count;

        do {
            uint32_t src_word = Pixel_Load(src_addr - 4);
            uint32_t dst_word = Pixel_Load(dst_addr);
            Pixel_Store(dst_addr, FlipSub_BlendPixel(src_word, dst_word));

            src_addr += src_back_step;
            dst_addr += 4;

            uint32_t old_x_error = x_error;
            x_error += x_add;
            if (x_error < old_x_error) {
                src_addr -= 4;
                x_error -= x_wrap;
            }
        } while (--cols != 0);

        src_addr = row_src_addr + row_src_step;
        dst_addr += dst_row_advance;

        uint32_t old_y_error = y_error;
        y_error += y_add;
        if (y_error < old_y_error) {
            src_addr += src_pitch;
            y_error -= y_wrap;
        }
    } while (--rows != 0);

    return 0;
}
