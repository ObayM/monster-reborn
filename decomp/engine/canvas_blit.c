/* Drawing one canvas onto another */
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

/* blits a W x H pixel region: a fast row-copy path for mode 1, else a fixed-point scaled/sampled path */
GAME_FN(0x4988b0, THISCALL, uint32_t, Canvas_Draw,
        (Canvas *self, CanvasRef *srcRef, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6))
{
    Canvas *src = srcRef->canvas;
    if (CALL(Canvas_ClipBlit, self, srcRef, p2, p3, p4, p5, p6) != 0)
        return 0;

    uint32_t srcPitch = src->pitch;
    uint32_t dstLeft = self->dst_left;
    uint32_t dstTop = self->dst_top;
    uint32_t width = self->dst_right - dstLeft;
    uint32_t height = self->dst_bottom - dstTop;
    uint32_t srcLeft = self->src_left;
    uint32_t srcTop = self->src_top;
    uint32_t srcRight = self->src_right;
    uint32_t dstPitch = self->pitch;

    uint32_t srcRowSkip = srcPitch - (srcRight << 2) + (srcLeft << 2);
    uint32_t dstRowSkip = dstPitch - (width << 2);
    uint32_t srcPos = srcTop * srcPitch + (uint32_t)src->pixels + (srcLeft << 2);
    uint32_t dstPos = dstPitch * dstTop + (dstLeft << 2) + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t s = srcPos;
        uint32_t d = dstPos;
        uint32_t rows = height;
        do {
            for (uint32_t i = 0; i < width; i++) {
                *(uint32_t *)d = *(uint32_t *)s;
                s += 4;
                d += 4;
            }
            d += dstRowSkip;
            s += srcRowSkip;
            rows--;
        } while (rows != 0);
        return 0;
    }

    uint32_t yRowStep = self->y_step * srcPitch;
    uint32_t xAccum = self->x_error;
    uint32_t xAdd = self->x_add;
    uint32_t yAdd = self->y_add;
    uint32_t xStepBytes = self->x_step << 2;
    uint32_t yAccum = self->y_error;
    uint32_t xWrap = self->x_wrap;
    uint32_t yWrap = self->y_wrap;

    /* the accumulators step the source fractionally; when one overflows, the source
     * moves one whole pixel (or row) extra and the wrap value is taken off again */
    uint32_t s = srcPos;
    uint32_t d = dstPos;
    uint32_t rows = height;
    do {
        uint32_t rowStart = s;
        uint32_t accIn = xAccum;
        uint32_t cols = width;
        do {
            *(uint32_t *)d = *(uint32_t *)s;
            s += xStepBytes;
            d += 4;
            uint32_t sum = accIn + xAdd;
            uint32_t carry = sum < accIn;
            accIn = sum;
            if (carry) {
                s += 4;
                accIn -= xWrap;
            }
            cols--;
        } while (cols != 0);
        s = rowStart;
        d += dstRowSkip;
        s += yRowStep;
        uint32_t sum = yAccum + yAdd;
        uint32_t carry = sum < yAccum;
        yAccum = sum;
        if (carry) {
            s += srcPitch;
            yAccum -= yWrap;
        }
        rows--;
    } while (rows != 0);
    return 0;
}

/* blends a source scanline buffer onto a destination buffer at half intensity, skipping the key
   color, either straight across the rows or along the fractional stretch steps */
GAME_FN(0x498a40, THISCALL, uint32_t, Canvas_DrawHalfKeyed,
        (Canvas *self, CanvasRef *src_ref, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6))
{
    Canvas *source = src_ref->canvas;
    if (CALL(Canvas_ClipBlit, self, src_ref, a2, a3, a4, a5, a6) != 0) {
        return 0;
    }

    uint32_t src_pitch = source->pitch;
    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_row_gap = self->pitch - width * 4;
    uint32_t src_row_gap = src_pitch - (self->src_right - self->src_left) * 4;
    uint8_t *src = (uint8_t *)source->pixels + self->src_top * src_pitch + self->src_left * 4;
    uint8_t *dst = (uint8_t *)self->pixels + self->dst_top * self->pitch + self->dst_left * 4;
    uint32_t key = source->key_color;
    uint8_t unscaled = self->unscaled;

    if (unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t v = *(uint32_t *)src;
                src += 4;
                if (v != key) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = (v & d) + (((v ^ d) >> 1) & 0x7f7f7f);
                }
                dst += 4;
            } while (--cols);
            dst += dst_row_gap;
            src += src_row_gap;
        } while (--rows);
        return 0;
    }

    uint32_t x_step = self->x_step * 4;
    uint32_t y_step = self->y_step * src_pitch;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;
    uint32_t x_err = self->x_error;
    uint32_t y_err = self->y_error;
    uint32_t rows = height;
    do {
        uint8_t *row_src = src;
        uint32_t row_x_err = x_err;
        uint32_t cols = width;
        do {
            uint32_t v = *(uint32_t *)src;
            if (v != key) {
                uint32_t d = *(uint32_t *)dst;
                *(uint32_t *)dst = (d & v) + (((v ^ d) >> 1) & 0x7f7f7f);
            }
            src += x_step;
            dst += 4;
            uint32_t prev = row_x_err;
            row_x_err += x_add;
            if (row_x_err < prev) {
                src += 4;
                row_x_err -= x_wrap;
            }
        } while (--cols);
        src = row_src;
        dst += dst_row_gap;
        src += y_step;
        uint32_t prev_y = y_err;
        y_err += y_add;
        if (y_err < prev_y) {
            src += src_pitch;
            y_err -= y_wrap;
        }
    } while (--rows);

    return 0;
}

/* turns a pixel address kept as a number into a readable pointer */
static inline uint32_t *Pixel(uint32_t addr) { return (uint32_t *)(uintptr_t)addr; }

/* blends a rectangle from a source surface into this one, averaging each colour channel;
 * the unscaled case is a straight loop, the other walks the precomputed stretch steps */
GAME_FN(0x498c20, THISCALL, uint32_t, Canvas_DrawHalf,
        (Canvas *self, CanvasRef *source, uint32_t dst_x, uint32_t dst_y,
         uint32_t src_rect, uint32_t dst_size, uint32_t clip_rect)) {
    Canvas *from = source->canvas;

    if (CALL(Canvas_ClipBlit, self, source, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0) {
        return 0;
    }

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t src_pitch = from->pitch;
    uint32_t src_left = self->src_left;
    uint32_t src_right = self->src_right;

    uint32_t src_row_adjust = src_pitch - (src_right << 2) + (src_left << 2);
    uint32_t dst_row_adjust = self->pitch - (width << 2);

    uint32_t src_start = self->src_top * src_pitch + (uint32_t)from->pixels + (src_left << 2);
    uint32_t dst_start = self->pitch * self->dst_top + (self->dst_left << 2) + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t cols = width;
        uint32_t rows = height;

        do {
            do {
                uint32_t src_pixel = *Pixel(src);
                uint32_t dst_pixel = *Pixel(dst);
                *Pixel(dst) = (src_pixel & dst_pixel) + (((src_pixel ^ dst_pixel) >> 1) & 0x7f7f7f);
                src += 4;
                dst += 4;
            } while (--cols != 0);

            dst += dst_row_adjust;
            src += src_row_adjust;
            cols = width;
        } while (--rows != 0);

        return 0;
    }

    uint32_t src_step = self->x_step << 2;
    uint32_t row_step = self->y_step * src_pitch;
    uint32_t x_err = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_err = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;

    uint32_t src_row = src_start;
    uint32_t dst = dst_start;
    uint32_t y_acc = y_err;
    uint32_t rows = height;

    do {
        uint32_t src = src_row;
        uint32_t x_acc = x_err;
        uint32_t cols = width;

        do {
            uint32_t src_pixel = *Pixel(src);
            uint32_t dst_pixel = *Pixel(dst);
            *Pixel(dst) = (src_pixel & dst_pixel) + (((src_pixel ^ dst_pixel) >> 1) & 0x7f7f7f);

            src += src_step;
            dst += 4;

            uint32_t next = x_acc + x_add;
            if (next < x_acc) {
                src += 4;
                next -= x_wrap;
            }
            x_acc = next;
        } while (--cols != 0);

        dst += dst_row_adjust;
        src_row += row_step;

        uint32_t ynext = y_acc + y_add;
        if (ynext < y_acc) {
            src_row += src_pitch;
            ynext -= y_wrap;
        }
        y_acc = ynext;
    } while (--rows != 0);

    return 0;
}

/* rotates a colour word by one byte, so the channels the blit works on sit in the low and high byte */
static uint32_t rotate_right8(uint32_t value) {
    return (value >> 8) | (value << 24);
}

/* one pixel of the mix: every channel becomes source*src_weight + dest*dest_weight with 8 fractional bits,
 * added byte by byte with the carries propagated by hand */
static uint32_t mix_pixel(uint32_t source, uint32_t dest, uint32_t src_weight, uint32_t dest_weight, uint32_t red_weights) {
    uint32_t src_blue_green = rotate_right8(source) & 0xff0000ffu;
    uint64_t src_product = (uint64_t)src_blue_green * (uint64_t)src_weight;
    uint32_t src_part = (uint32_t)(src_product & 0xff00u) | (uint32_t)((src_product >> 56) & 0xffu);

    uint32_t reds = ((source & 0xff0000u) >> 16) | ((dest & 0xff0000u) << 8);
    uint64_t red_product = (uint64_t)reds * (uint64_t)red_weights;
    uint32_t red_src_part = ((uint32_t)(red_product & 0xff00u)) << 8;
    uint32_t red_dest_part = ((uint32_t)((red_product >> 56) & 0xffu)) << 16;

    uint32_t mixed_src = src_part | red_src_part;

    uint32_t dest_blue_green = rotate_right8(dest) & 0xff0000ffu;
    uint64_t dest_product = (uint64_t)dest_blue_green * (uint64_t)dest_weight;
    uint32_t dest_part = (uint32_t)(dest_product & 0xff00u) | (uint32_t)((dest_product >> 56) & 0xffu);
    uint32_t mixed_dest = dest_part | red_dest_part;

    uint32_t carries = (((mixed_src & mixed_dest) << 1) + ((mixed_src ^ mixed_dest) & 0xfefefeu)) & 0x01010100u;
    uint32_t carry_bytes = ((carries >> 8) + 0x7f7f7fu) ^ 0x7f7f7fu;
    return ((mixed_src + mixed_dest) - carry_bytes) | carry_bytes;
}

/* mixes the source over the destination with two weight colours, skipping pixels of the key colour */
GAME_FN(0x498df0, THISCALL, uint32_t, Canvas_DrawMixKeyed,
        (Canvas *self, CanvasRef *source_ref, uint32_t clip_a, uint32_t clip_b,
         uint32_t mix_color_dest, uint32_t mix_color_src, uint32_t clip_c,
         uint32_t clip_d, uint32_t clip_e))
{
    Canvas *source = source_ref->canvas;

    if (CALL(Canvas_ClipBlit, self, source_ref, clip_a, clip_b, clip_c, clip_d, clip_e) != 0)
        return 0;

    uint32_t src_pitch = source->pitch;
    uint32_t dest_pitch = self->pitch;
    uint32_t src_left = self->src_left;
    uint32_t src_top = self->src_top;
    uint32_t src_right = self->src_right;
    uint32_t dest_left = self->dst_left;
    uint32_t dest_top = self->dst_top;
    uint32_t dest_right = self->dst_right;
    uint32_t dest_bottom = self->dst_bottom;

    uint32_t width = dest_right - dest_left;
    uint32_t height = dest_bottom - dest_top;
    uint32_t dest_row_skip = dest_pitch - (width << 2);
    uint32_t src_row_skip = src_pitch - (src_right << 2) + (src_left << 2);
    uint8_t *dest = (uint8_t *)self->pixels + dest_left * 4 + dest_pitch * dest_top;
    uint8_t *src = (uint8_t *)source->pixels + src_top * src_pitch + (src_left << 2);

    uint32_t src_weight = rotate_right8(mix_color_src) & 0xff0000ffu;
    uint32_t dest_weight = rotate_right8(mix_color_dest) & 0xff0000ffu;
    uint32_t red_weights = ((mix_color_src & 0xff0000u) >> 16) | ((mix_color_dest & 0xff0000u) << 8);
    uint32_t key_color = source->key_color;

    if (self->unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t count = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                src += 4;
                if (pixel != key_color)
                    *(uint32_t *)dest = mix_pixel(pixel, *(uint32_t *)dest, src_weight, dest_weight, red_weights);
                dest += 4;
                count--;
            } while (count != 0);
            dest += dest_row_skip;
            src += src_row_skip;
            rows--;
        } while (rows != 0);
    } else {
        uint32_t y_step_bytes = self->y_step * src_pitch;
        uint32_t x_step_bytes = self->x_step << 2;
        uint32_t x_error_start = self->x_error;
        uint32_t y_error_start = self->y_error;
        uint32_t x_add = self->x_add;
        uint32_t y_add = self->y_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_wrap = self->y_wrap;

        uint32_t y_error = y_error_start;
        uint32_t rows = height;
        do {
            uint8_t *row_src = src;
            uint32_t x_error = x_error_start;
            uint32_t count = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                src += x_step_bytes;
                if (pixel != key_color)
                    *(uint32_t *)dest = mix_pixel(pixel, *(uint32_t *)dest, src_weight, dest_weight, red_weights);
                dest += 4;
                uint64_t next = (uint64_t)x_error + (uint64_t)x_add;
                x_error = (uint32_t)next;
                if (next >> 32) {
                    src += 4;
                    x_error -= x_wrap;
                }
                count--;
            } while (count != 0);
            src = row_src;
            dest += dest_row_skip;
            src += y_step_bytes;
            uint64_t next = (uint64_t)y_error + (uint64_t)y_add;
            y_error = (uint32_t)next;
            if (next >> 32) {
                src += src_pitch;
                y_error -= y_wrap;
            }
            rows--;
        } while (rows != 0);
    }
    return 0;
}

static uint32_t ror8(uint32_t value) { return (value >> 8) | (value << 24); }

/* The surface code uses wrapping 32-bit address arithmetic, so keep its loads and stores explicit. */
static uint32_t load32(uint32_t address) { return *(uint32_t *)(uintptr_t)address; }

static uint8_t load8(uint32_t address) { return *(uint8_t *)(uintptr_t)address; }

static void store32(uint32_t address, uint32_t value) { *(uint32_t *)(uintptr_t)address = value; }

/* weights the channels of src and dst by their coefficients and adds them, one byte per channel */
static uint32_t blend_pixel(uint32_t src, uint32_t dst, uint32_t src_coef, uint32_t dst_coef, uint32_t red_coef)
{
    uint64_t product;
    uint32_t src_channels, dst_channels, src_parts, dst_parts;
    uint32_t low, combined, carry, high;

    combined = ((src & 0x00ff0000u) >> 16) | ((dst & 0x00ff0000u) << 8);
    low = ror8(src) & 0xff0000ffu;
    product = (uint64_t)low * (uint64_t)src_coef;
    low = (uint32_t)product;
    high = (uint32_t)(product >> 32);
    high >>= 24;
    low &= 0x0000ff00u;
    src_channels = low | high;

    low = combined;
    product = (uint64_t)low * (uint64_t)red_coef;
    low = (uint32_t)product;
    high = (uint32_t)(product >> 32);
    low &= 0x0000ff00u;
    low <<= 8;
    high &= 0xff000000u;
    src_parts = low | src_channels;
    high >>= 8;
    carry = high;

    low = ror8(dst) & 0xff0000ffu;
    product = (uint64_t)low * (uint64_t)dst_coef;
    low = (uint32_t)product;
    high = (uint32_t)(product >> 32);
    high >>= 24;
    low &= 0x0000ff00u;
    dst_channels = low | high;
    dst_parts = dst_channels | carry;

    low = dst_parts & src_parts;
    low <<= 1;
    carry = (dst_parts ^ src_parts) & 0x00fefefeu;
    low += carry;
    low &= 0x01010100u;
    low >>= 8;
    low += 0x007f7f7fu;
    low ^= 0x007f7f7fu;
    combined = src_parts + dst_parts;
    combined -= low;
    combined |= low;
    return combined;
}

/* draws/blends a clipped rectangular region into the target surface */
GAME_FN(0x499190, THISCALL, uint32_t, Canvas_DrawMix,
    (Canvas *self, uint32_t source_addr, uint32_t dst_x, uint32_t dst_y, uint32_t dst_color,
     uint32_t src_color, uint32_t src_rect, uint32_t dst_size, uint32_t clip_rect)) {
    uint32_t self_addr = (uint32_t)(uintptr_t)self;
    uint32_t source_canvas = load32(source_addr + 8);

    if (CALL(Canvas_ClipBlit, self, source_addr, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0)
        return 0;

    uint32_t width = load32(self_addr + 0x80) - load32(self_addr + 0x78);
    uint32_t height = load32(self_addr + 0x84) - load32(self_addr + 0x7c);
    uint32_t src_stride = load32(source_canvas + 0x28);
    uint32_t dst_stride = load32(self_addr + 0x28);
    uint32_t src_left_bytes = load32(self_addr + 0x68) << 2;

    uint32_t src_row_step = (src_stride - (load32(self_addr + 0x70) << 2)) + src_left_bytes;
    uint32_t dst_row_step = dst_stride - (width << 2);
    uint32_t src_addr = load32(self_addr + 0x6c) * src_stride + load32(source_canvas + 8) + src_left_bytes;
    uint32_t dst_addr = dst_stride * load32(self_addr + 0x7c) +
                        (load32(self_addr + 0x78) << 2) +
                        load32(self_addr + 8);

    uint32_t src_coef = ror8(src_color) & 0xff0000ffu;
    uint32_t dst_coef = ror8(dst_color) & 0xff0000ffu;
    uint32_t red_coef = ((src_color & 0x00ff0000u) >> 16) | ((dst_color & 0x00ff0000u) << 8);

    if (load8(self_addr + 0x89) == 1) {
        uint32_t src_ptr = src_addr;
        uint32_t dst_ptr = dst_addr;
        uint32_t rows = height;

        do {
            uint32_t columns = width;
            do {
                uint32_t source_pixel = load32(src_ptr);
                src_ptr += 4;
                uint32_t dest_pixel = load32(dst_ptr);
                store32(dst_ptr, blend_pixel(source_pixel, dest_pixel, src_coef, dst_coef, red_coef));
                dst_ptr += 4;
            } while (--columns != 0);

            dst_ptr += dst_row_step;
            src_ptr += src_row_step;
        } while (--rows != 0);
    } else {
        uint32_t y_step = load32(self_addr + 0xa8);
        uint32_t y_wrap = load32(self_addr + 0xa4);
        uint32_t y_add = load32(self_addr + 0xa0);
        uint32_t y_error = load32(self_addr + 0x9c);
        uint32_t x_step = load32(self_addr + 0x98);
        uint32_t x_wrap = load32(self_addr + 0x94);
        uint32_t x_add = load32(self_addr + 0x90);
        uint32_t x_error_start = load32(self_addr + 0x8c);

        uint32_t x_advance = x_step << 2;
        uint32_t y_advance = y_step * src_stride;
        uint32_t y_accum = y_error;
        uint32_t saved_src = src_addr;
        uint32_t dst_ptr = dst_addr;
        uint32_t rows = height;

        do {
            uint32_t x_accum = x_error_start;
            uint32_t src_ptr = saved_src;
            uint32_t columns = width;

            do {
                uint32_t source_pixel = load32(src_ptr);
                src_ptr += x_advance;
                uint32_t dest_pixel = load32(dst_ptr);
                store32(dst_ptr, blend_pixel(source_pixel, dest_pixel, src_coef, dst_coef, red_coef));
                dst_ptr += 4;

                uint32_t previous_x = x_accum;
                x_accum += x_add;
                if (x_accum < previous_x) {
                    src_ptr += 4;
                    x_accum -= x_wrap;
                }
            } while (--columns != 0);

            dst_ptr += dst_row_step;
            saved_src += y_advance;

            uint32_t previous_y = y_accum;
            y_accum += y_add;
            if (y_accum < previous_y) {
                saved_src += src_stride;
                y_accum -= y_wrap;
            }
        } while (--rows != 0);
    }

    return 0;
}

/* adds two pixels, each byte clamped at 0xff */
static uint32_t BlendPixel_Add(uint32_t src, uint32_t dst) {
    uint32_t carry = ((((src & dst) << 1) + ((src ^ dst) & 0xfefefe)) & 0x1010100) >> 8;
    carry = (carry + 0x7f7f7f) ^ 0x7f7f7f;
    return ((src + dst) - carry) | carry;
}

static uint32_t Pixel_Get(const uint8_t *pos) { return *(const uint32_t *)pos; }

static void Pixel_Put(uint8_t *pos, uint32_t value) { *(uint32_t *)pos = value; }

static uint8_t *Pixel_Offset(uint32_t *pixels, uint32_t byte_offset) { return (uint8_t *)pixels + byte_offset; }

/* draws a scaled, color-keyed/blended rectangle between two surfaces and returns 0 */
GAME_FN(0x499510, THISCALL, uint32_t, Canvas_DrawAddKeyed,
        (Canvas *self, CanvasRef *source_ref, uint32_t dst_x, uint32_t dst_y,
         uint32_t src_rect, uint32_t dst_size, uint32_t clip_rect)) {
    Canvas *source = source_ref->canvas;

    if (CALL(Canvas_ClipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0) {
        return 0;
    }

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t src_pitch = source->pitch;
    uint32_t src_left_bytes = self->src_left * 4;
    uint32_t src_row_skip = src_pitch - self->src_right * 4 + src_left_bytes;
    uint32_t dst_row_skip = self->pitch - width * 4;

    uint8_t *src_pos = Pixel_Offset(source->pixels, self->src_top * src_pitch + src_left_bytes);
    uint8_t *dst_pos = Pixel_Offset(self->pixels, self->pitch * self->dst_top + self->dst_left * 4);
    uint32_t key = source->key_color;

    if (self->unscaled == 1) {
        uint32_t column = width;
        uint32_t row = height;

        do {
            do {
                uint32_t src = Pixel_Get(src_pos);
                src_pos += 4;
                if (src != key) {
                    Pixel_Put(dst_pos, BlendPixel_Add(src, Pixel_Get(dst_pos)));
                }
                dst_pos += 4;
            } while (--column != 0);

            dst_pos += dst_row_skip;
            src_pos += src_row_skip;
            column = width;
        } while (--row != 0);

        return 0;
    }

    uint32_t src_step = self->x_step * 4;
    uint32_t row_skip = self->y_step * src_pitch;
    uint32_t x_init = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_acc = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;
    uint32_t column = width;
    uint32_t row = height;

    do {
        uint8_t *row_src = src_pos;
        uint32_t x_acc = x_init;

        do {
            uint32_t src = Pixel_Get(src_pos);
            if (src != key) {
                Pixel_Put(dst_pos, BlendPixel_Add(src, Pixel_Get(dst_pos)));
            }

            src_pos += src_step;
            dst_pos += 4;

            uint32_t next = x_acc + x_add;
            if (next < x_acc) {
                src_pos += 4;
                next -= x_wrap;
            }
            x_acc = next;
        } while (--column != 0);

        src_pos = row_src;
        dst_pos += dst_row_skip;
        src_pos += row_skip;
        column = width;

        uint32_t next = y_acc + y_add;
        if (next < y_acc) {
            src_pos += src_pitch;
            next -= y_wrap;
        }
        y_acc = next;
    } while (--row != 0);

    return 0;
}

/* add-blend of one source pixel into one destination pixel, carrying overflows into neighbouring channels */
static uint32_t blend_pixels(uint32_t s, uint32_t d)
{
    uint32_t t = (((s & d) << 1) + ((s ^ d) & 0xfefefeU)) & 0x1010100U;
    t >>= 8;
    t = (t + 0x7f7f7fU) ^ 0x7f7f7fU;
    return ((s + d) - t) | t;
}

/* scaled add-blit of the clipped source region onto the destination surface */
GAME_FN(0x499750, THISCALL, uint32_t, Canvas_DrawAdd, (Canvas *self, CanvasRef *source, uint32_t dst_x, uint32_t dst_y, uint32_t src_rect, uint32_t dst_size, uint32_t clip_rect))
{
    Canvas *srcSurf = source->canvas;
    uint32_t r = CALL(Canvas_ClipBlit, self, source, dst_x, dst_y, src_rect, dst_size, clip_rect);
    if (r != 0)
        return 0;

    uint32_t srcPitch = srcSurf->pitch;
    uint32_t srcData = (uint32_t)srcSurf->pixels;

    uint32_t dstLeft = self->dst_left;
    uint32_t dstTop = self->dst_top;
    uint32_t width = self->dst_right - dstLeft;
    uint32_t height = self->dst_bottom - dstTop;

    uint32_t srcLeft = self->src_left;
    uint32_t srcRight = self->src_right;
    uint32_t srcTop = self->src_top;
    uint32_t dstPitch = self->pitch;
    uint32_t dstData = (uint32_t)self->pixels;

    uint32_t srcRowAdj = srcPitch - (srcRight << 2) + (srcLeft << 2);
    uint32_t dstRowAdj = dstPitch - (width << 2);

    uint32_t srcBase = srcData + srcTop * srcPitch + (srcLeft << 2);
    uint32_t dstBase = dstData + dstPitch * dstTop + (dstLeft << 2);

    if (self->unscaled == 1) {
        uint32_t *src = (uint32_t *)(uint32_t)srcBase;
        uint32_t *dst = (uint32_t *)(uint32_t)dstBase;
        uint32_t rows = height;
        do {
            uint32_t count = width;
            do {
                uint32_t s = *src;
                uint32_t d = *dst;
                src++;
                *dst = blend_pixels(s, d);
                dst++;
            } while (--count != 0);
            dst = (uint32_t *)((uint8_t *)dst + dstRowAdj);
            src = (uint32_t *)((uint8_t *)src + srcRowAdj);
        } while (--rows != 0);
        return 0;
    }

    {
        uint32_t xError = self->x_error;
        uint32_t xAdd = self->x_add;
        uint32_t xWrap = self->x_wrap;
        uint32_t xStep = self->x_step;
        uint32_t yError = self->y_error;
        uint32_t yAdd = self->y_add;
        uint32_t yWrap = self->y_wrap;
        uint32_t yStep = self->y_step;

        uint32_t innerBytes = xStep << 2;
        uint32_t rowAdvance = yStep * srcPitch;
        uint32_t outerAcc = yError;
        uint32_t rows = height;
        uint32_t *src = (uint32_t *)(uint32_t)srcBase;
        uint32_t *dst = (uint32_t *)(uint32_t)dstBase;

        do {
            uint32_t *rowBase = src;
            uint32_t innerAcc = xError;
            uint32_t count = width;
            do {
                uint32_t s = *src;
                uint32_t d = *dst;
                uint32_t oldAcc;
                *dst = blend_pixels(s, d);
                src = (uint32_t *)((uint8_t *)src + innerBytes);
                dst++;
                oldAcc = innerAcc;
                innerAcc = oldAcc + xAdd;
                if (innerAcc < oldAcc) {
                    src = (uint32_t *)((uint8_t *)src + 4);
                    innerAcc -= xWrap;
                }
            } while (--count != 0);

            dst = (uint32_t *)((uint8_t *)dst + dstRowAdj);
            src = (uint32_t *)((uint8_t *)rowBase + rowAdvance);
            {
                uint32_t oldOuter = outerAcc;
                outerAcc = oldOuter + yAdd;
                if (outerAcc < oldOuter) {
                    src = (uint32_t *)((uint8_t *)src + srcPitch);
                    outerAcc -= yWrap;
                }
            }
        } while (--rows != 0);
        return 0;
    }
}

/* Blends one source pixel over a destination pixel, per 8-bit channel. */
static uint32_t BlendPixel(uint32_t src, uint32_t dst)
{
    uint32_t flip = ~dst;
    uint32_t up = (src & flip) << 1;
    uint32_t carry = (src ^ flip) & 0xfefefeu;
    up = (up + carry) & 0x01010100u;
    up = (up >> 8) + 0x7f7f7fu;
    up ^= 0x7f7f7fu;
    return (dst | up) - (src | up);
}

/* Draws the clipped part of a source canvas onto this one, scaling it if needed and skipping the key color. */
GAME_FN(0x499970, THISCALL, uint32_t, Canvas_DrawSubKeyed,
        (Canvas *self, CanvasRef *source, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    Canvas *source_canvas = source->canvas;
    if (CALL(Canvas_ClipBlit, self, source, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t src_pitch = source_canvas->pitch;

    uint32_t src_left4 = self->src_left << 2;
    uint32_t src_right4 = self->src_right << 2;
    uint32_t src_row_step = src_pitch - src_right4 + src_left4;

    uint32_t dst_pitch = self->pitch;
    uint32_t dst_row_step = dst_pitch - (width << 2);

    uint8_t *src = (uint8_t *)(self->src_top * src_pitch + (uint32_t)source_canvas->pixels + src_left4);
    uint8_t *dst = (uint8_t *)(dst_pitch * self->dst_top + self->dst_left * 4 + (uint32_t)self->pixels);

    if (self->unscaled == 1) {
        uint32_t transparent = source_canvas->key_color;
        uint32_t x = width;
        uint32_t y = height;

        do {
            do {
                uint32_t s = *(uint32_t *)src;
                src += 4;
                if (s != transparent) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = BlendPixel(s, d);
                }
                dst += 4;
                x--;
            } while (x != 0);

            dst += dst_row_step;
            src += src_row_step;
            x = width;
            y--;
        } while (y != 0);

        return 0;
    } else {
        uint32_t y_row_step = self->y_step * src_pitch;
        uint32_t x_step = self->x_step << 2;
        uint32_t transparent = source_canvas->key_color;
        uint32_t x_error = self->x_error;
        uint32_t y_error = self->y_error;
        uint32_t x_add = self->x_add;
        uint32_t y_add = self->y_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_wrap = self->y_wrap;
        uint8_t *row_src = src;
        uint32_t y = height;

        do {
            uint32_t x = width;
            uint32_t xe = x_error;

            do {
                uint32_t s = *(uint32_t *)src;
                if (s != transparent) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = BlendPixel(s, d);
                }

                src += x_step;
                dst += 4;

                uint32_t next = xe + x_add;
                uint32_t wrapped = next < xe;
                xe = next;
                if (wrapped) {
                    src += 4;
                    xe -= x_wrap;
                }

                x--;
            } while (x != 0);

            src = row_src;
            dst += dst_row_step;
            src += y_row_step;

            uint32_t next = y_error + y_add;
            uint32_t wrapped = next < y_error;
            y_error = next;
            if (wrapped) {
                src += src_pitch;
                y_error -= y_wrap;
            }

            row_src = src;
            y--;
        } while (y != 0);

        return 0;
    }
}

/* the per-pixel step of the blitter: a rounded (dst - src) blend of two 32-bit pixels */
static uint32_t BlendPixels(uint32_t src_pixel, uint32_t dst_pixel)
{
    uint32_t m = ((src_pixel & ~dst_pixel) << 1) + ((src_pixel ^ ~dst_pixel) & 0x00fefefe);
    m = (m & 0x01010100) >> 8;
    m = (m + 0x007f7f7f) ^ 0x007f7f7f;
    return (dst_pixel | m) - (src_pixel | m);
}

/* blends a scaled rectangular surface region into the destination buffer */
GAME_FN(0x499bb0, THISCALL, uint32_t, Canvas_DrawSub,
        (Canvas *self, CanvasRef *source_ref, uint32_t dst_x, uint32_t dst_y,
         uint32_t src_rect, uint32_t dst_size, uint32_t clip_rect))
{
    Canvas *source = source_ref->canvas;
    if (CALL(Canvas_ClipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0)
        return 0;

    uint32_t source_pitch = source->pitch;
    uint32_t dst_left = self->dst_left;
    uint32_t dst_right = self->dst_right;
    uint32_t dst_top = self->dst_top;
    uint32_t dst_bottom = self->dst_bottom;
    uint32_t width = dst_right - dst_left;
    uint32_t height = dst_bottom - dst_top;

    uint32_t src_left = self->src_left;
    uint32_t src_right = self->src_right;
    uint32_t src_top = self->src_top;
    uint32_t dest_pitch = self->pitch;

    uint32_t src_stride = source_pitch - (src_right << 2) + (src_left << 2);
    uint32_t dest_stride = dest_pitch - (width << 2);
    uint32_t src = src_top * source_pitch + (uint32_t)source->pixels + (src_left << 2);
    uint32_t dst = dest_pitch * dst_top + (dst_left << 2) + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t x = width;
        uint32_t y = height;
        do {
            do {
                uint32_t source_pixel = *(uint32_t *)src;
                uint32_t dest_pixel = *(uint32_t *)dst;
                src += 4;
                *(uint32_t *)dst = BlendPixels(source_pixel, dest_pixel);
                dst += 4;
            } while (--x != 0);
            dst += dest_stride;
            src += src_stride;
            x = width;
        } while (--y != 0);
        return 0;
    }

    uint32_t x_error = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t x_step = self->x_step;
    uint32_t y_error = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;
    uint32_t y_step = self->y_step;
    uint32_t inner_step = x_step << 2;
    uint32_t row_step = y_step * source_pitch;
    uint32_t row_error = y_error;
    uint32_t x = width;
    uint32_t y = height;

    do {
        uint32_t row_start = src;
        uint32_t col_error = x_error;
        uint32_t previous;
        do {
            uint32_t source_pixel = *(uint32_t *)src;
            uint32_t dest_pixel = *(uint32_t *)dst;
            *(uint32_t *)dst = BlendPixels(source_pixel, dest_pixel);
            src += inner_step;
            dst += 4;
            previous = col_error;
            col_error += x_add;
            if (col_error < previous) {
                src += 4;
                col_error -= x_wrap;
            }
        } while (--x != 0);
        src = row_start + row_step;
        dst += dest_stride;
        x = width;
        previous = row_error;
        row_error += y_add;
        if (row_error < previous) {
            src += source_pitch;
            row_error -= y_wrap;
        }
    } while (--y != 0);
    return 0;
}
