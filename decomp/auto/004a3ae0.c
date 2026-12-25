#include "../types/canvas.h"

/* one pixel: the colour of from, the alpha that to already has */
static inline void keep_alpha(uint8_t *to, const uint8_t *from) {
    uint32_t color = *(const uint32_t *)from;
    *(uint32_t *)to = (color & 0xffffff) | (*(uint32_t *)to & 0xff000000u);
}

/* blits the source rectangle over the destination, keeping the alpha byte of every destination pixel */
GAME_FN(0x4a3ae0, THISCALL, uint32_t, Canvas_DrawKeepAlpha,
        (Canvas *self, CanvasRef *source, uint32_t dst_x, uint32_t dst_y, uint32_t *src_rect,
         uint32_t *dst_size, uint32_t *clip_rect))
{
    Canvas *src = source->canvas;
    if (CALL(Canvas_ClipBlit, self, source, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0)
        return 0;

    uint32_t src_pitch = src->pitch;
    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t src_left = self->src_left * 4;
    uint32_t src_right = self->src_right * 4;

    uint32_t src_gap = src_pitch - src_right + src_left;
    uint32_t dst_gap = self->pitch - width * 4;
    uint8_t *from = (uint8_t *)src->pixels + self->src_top * src_pitch + src_left;
    uint8_t *to = (uint8_t *)self->pixels + self->pitch * self->dst_top + self->dst_left * 4;

    if (self->unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                keep_alpha(to, from);
                from += 4;
                to += 4;
            } while (--cols != 0);
            to += dst_gap;
            from += src_gap;
        } while (--rows != 0);
        return 0;
    }

    /* stretched: the errors wrap around when it is time to step one pixel or row further */
    uint32_t row_step = self->y_step * src_pitch;
    uint32_t col_step = self->x_step * 4;
    uint32_t x_start = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_error = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;

    uint32_t rows = height;
    do {
        uint8_t *row = from;
        uint32_t x_error = x_start;
        uint32_t cols = width;
        do {
            keep_alpha(to, from);
            from += col_step;
            to += 4;
            uint32_t next = x_error + x_add;
            if (next < x_error) {
                from += 4;
                next -= x_wrap;
            }
            x_error = next;
        } while (--cols != 0);
        from = row;
        to += dst_gap;
        from += row_step;
        uint32_t next = y_error + y_add;
        if (next < y_error) {
            from += src_pitch;
            next -= y_wrap;
        }
        y_error = next;
    } while (--rows != 0);
    return 0;
}
