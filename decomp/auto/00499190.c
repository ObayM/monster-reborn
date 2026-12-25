#include "../types/canvas.h"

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
