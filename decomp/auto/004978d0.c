#include "../types/canvas.h"

/* Sets up the clipped source and target rectangles and the stretch steps. */
GAME_FN(0x4978d0, THISCALL, uint32_t, Canvas_ClipBlit,
        (Canvas *self, CanvasRef *source, uint32_t dst_x, uint32_t dst_y,
         uint32_t *src_rect, uint32_t *dst_size, uint32_t *clip_rect))
{
    if (src_rect == NULL) {
        uint32_t *src = (uint32_t *)((uint8_t *)source->canvas + 0xc);
        self->src_left = src[0];
        self->src_top = src[1];
        self->src_right = src[2];
        self->src_bottom = src[3];
    } else {
        self->src_left = src_rect[0];
        self->src_top = src_rect[1];
        self->src_right = src_rect[2];
        self->src_bottom = src_rect[3];
    }

    uint32_t *clip = (clip_rect != NULL) ? clip_rect : (uint32_t *)&self->clip_left;
    uint32_t delta;

    {
        uint32_t bound = self->clip_left;
        delta = clip[0] - bound;
        if ((int32_t)delta < 0) clip[0] = bound;
    }
    {
        uint32_t bound = self->clip_top;
        delta = clip[1] - bound;
        if ((int32_t)delta < 0) clip[1] = bound;
    }
    {
        uint32_t bound = self->clip_right;
        delta = clip[2] - bound;
        if ((int32_t)delta > 0) clip[2] = bound;
    }
    {
        uint32_t bound = self->clip_bottom;
        delta = clip[3] - bound;
        if ((int32_t)delta > 0) clip[3] = bound;
    }

    if (dst_size == NULL ||
        (dst_size[0] == (uint32_t)(self->src_right - self->src_left) &&
         dst_size[1] == (uint32_t)(self->src_bottom - self->src_top))) {
        uint32_t width = self->src_right - self->src_left;
        uint32_t height = self->src_bottom - self->src_top;

        self->unscaled = 1;
        WIN32(SetRect, &self->dst_left, dst_x, dst_y, dst_x + width, dst_y + height);

        delta = clip[0] - dst_x;
        if ((int32_t)delta > 0) {
            self->src_left += delta;
            self->dst_left = clip[0];
        }

        delta = clip[1] - dst_y;
        if ((int32_t)delta > 0) {
            self->src_top += delta;
            self->dst_top = clip[1];
        }

        delta = (width - clip[2]) + dst_x;
        if ((int32_t)delta > 0) {
            self->src_right -= delta;
            self->dst_right = clip[2];
        }

        delta = (height - clip[3]) + dst_y;
        if ((int32_t)delta > 0) {
            self->src_bottom -= delta;
            self->dst_bottom = clip[3];
        }

        if (self->src_left >= self->src_right) return 1;
        if (self->src_top >= self->src_bottom) return 1;
        return 0;
    } else {
        uint32_t bottom = dst_y + dst_size[1];
        uint32_t right = dst_x + dst_size[0];

        self->unscaled = 0;
        WIN32(SetRect, &self->dst_left, dst_x, dst_y, right, bottom);

        uint32_t dst_left = self->dst_left;
        uint32_t dst_right = self->dst_right;
        uint32_t dst_top = self->dst_top;
        uint32_t src_right = self->src_right;
        uint32_t src_top = self->src_top;
        uint32_t neg_width = dst_left - dst_right;
        uint32_t dst_bottom = self->dst_bottom;

        self->x_error = neg_width;
        uint32_t neg_height = dst_top - dst_bottom;
        uint32_t src_left = self->src_left;

        self->y_error = neg_height;
        src_right -= src_left;
        uint32_t src_bottom = self->src_bottom;

        self->x_add = src_right;
        uint32_t src_height = src_bottom - src_top;

        self->y_add = src_height;
        uint32_t x_wrap = 0 - neg_width;
        uint32_t y_wrap = 0 - neg_height;

        self->x_wrap = x_wrap;
        self->y_wrap = y_wrap;

        if (x_wrap == 0) return 1;
        if (y_wrap == 0) return 1;

        delta = clip[0] - dst_left;
        if ((int32_t)delta > 0) {
            uint32_t error = neg_width + src_right * delta;
            self->x_error = error;
            if ((int32_t)error > 0) {
                int32_t whole = (int32_t)error / (int32_t)x_wrap;
                uint32_t step = (uint32_t)whole + 1;
                uint32_t scaled = x_wrap * step;
                uint32_t new_left = src_left + step;
                uint32_t rest = self->x_error - scaled;
                self->src_left = new_left;
                self->x_error = rest;
            }
            self->dst_left = clip[0];
        }

        delta = clip[1] - self->dst_top;
        if ((int32_t)delta > 0) {
            uint32_t error = src_height * delta + neg_height;
            self->y_error = error;
            if ((int32_t)error > 0) {
                int32_t whole = (int32_t)error / (int32_t)y_wrap;
                uint32_t step = (uint32_t)whole + 1;
                uint32_t scaled = y_wrap * step;
                uint32_t new_top = self->src_top + step;
                uint32_t rest = self->y_error - scaled;
                self->src_top = new_top;
                self->y_error = rest;
            }
            self->dst_top = clip[1];
        }

        {
            uint32_t edge = clip[2];
            if ((int32_t)(dst_right - edge) > 0)
                self->dst_right = edge;
        }
        {
            uint32_t edge = clip[3];
            if ((int32_t)(dst_bottom - edge) > 0)
                self->dst_bottom = edge;
        }

        if (self->src_left >= self->src_right) return 1;
        if (self->src_top >= self->src_bottom) return 1;
        if (self->dst_left >= self->dst_right) return 1;
        if (self->dst_top >= self->dst_bottom) return 1;

        {
            uint32_t x_total = self->x_add;
            uint32_t wrap = self->x_wrap;
            int32_t whole = (int32_t)x_total / (int32_t)wrap;
            self->x_step = whole;
            uint32_t rest = x_total - wrap * (uint32_t)whole;

            uint32_t y_wrap = self->y_wrap;
            self->x_add = rest;

            uint32_t y_total = self->y_add;
            int32_t y_whole = (int32_t)y_total / (int32_t)y_wrap;
            self->y_step = y_whole;
            rest = y_total - y_wrap * (uint32_t)y_whole;

            uint32_t y_error = self->y_error;
            self->y_add = rest;

            uint32_t x_error = self->x_error;
            x_error -= 1;
            y_error -= 1;
            self->x_error = x_error;
            self->y_error = y_error;
        }

        return 0;
    }
}
