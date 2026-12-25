#include "../types/canvas.h"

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
