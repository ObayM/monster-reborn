#include "../types/canvas.h"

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
