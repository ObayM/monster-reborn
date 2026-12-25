#include "../types/canvas.h"

/* clamps the rect to the canvas's clip rect and blends a masked add over the region; returns 1 if empty/invalid */
GAME_FN(0x49b540, THISCALL, int32_t, Canvas_AddColorRect, (Canvas *self, uint32_t mask, const int32_t *rect)) {
    if (rect == NULL) {
        self->src_left = self->clip_left;
        self->src_top = self->clip_top;
        self->src_right = self->clip_right;
        self->src_bottom = self->clip_bottom;
    } else {
        self->src_left = rect[0];
        self->src_top = rect[1];
        self->src_right = rect[2];
        self->src_bottom = rect[3];
        if (self->src_left > self->src_right) return 1;
    }

    if ((int32_t)((uint32_t)self->clip_left - (uint32_t)self->src_left) > 0) self->src_left = self->clip_left;
    if ((int32_t)((uint32_t)self->clip_top - (uint32_t)self->src_top) > 0) self->src_top = self->clip_top;
    if ((int32_t)((uint32_t)self->src_right - (uint32_t)self->clip_right) > 0) self->src_right = self->clip_right;
    if ((int32_t)((uint32_t)self->src_bottom - (uint32_t)self->clip_bottom) > 0) self->src_bottom = self->clip_bottom;

    if (self->src_left >= self->src_right) return 1;
    if (self->src_top >= self->src_bottom) return 1;

    /* never zero here; counted down like the original, even if the difference overflows */
    uint32_t width = (uint32_t)self->src_right - (uint32_t)self->src_left;
    uint32_t height = (uint32_t)self->src_bottom - (uint32_t)self->src_top;
    uint32_t pitch = (uint32_t)self->pitch;
    uint8_t *row = (uint8_t *)self->pixels
                 + ((uint32_t)self->pitch * (uint32_t)self->src_top)
                 + (uint32_t)self->src_left * 4u;

    do {
        uint32_t *pixel = (uint32_t *)row;
        uint32_t count = width;
        do {
            uint32_t color = *pixel;
            uint32_t overflow = ((color & mask) << 1) + ((color ^ mask) & 0xfefefefe);
            overflow &= 0x1010100;
            overflow >>= 8;
            overflow += 0x7f7f7f;
            uint32_t carry = overflow ^ 0x7f7f7f;
            *pixel = ((color + mask) - carry) | carry;
            pixel++;
        } while (--count);
        row += pitch;
    } while (--height);
    return 0;
}
