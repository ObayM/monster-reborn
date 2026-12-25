#include "../types/canvas.h"

/* 32-bit arithmetic that wraps around the way the x86 does it */
static int32_t wrap_add(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a + (uint32_t)b);
}

static int32_t wrap_sub(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a - (uint32_t)b);
}

static int32_t wrap_mul(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

static int32_t wrap_neg(int32_t a) {
    return (int32_t)(0u - (uint32_t)a);
}

static int32_t wrap_shl1(int32_t a) {
    return (int32_t)((uint32_t)a << 1);
}

/* Same for the left to right mirrored blitters. */
GAME_FN(0x497c60, THISCALL, uint32_t, Canvas_ClipFlipBlit,
        (Canvas *self, CanvasRef *src_ref, int32_t dst_x, int32_t dst_y,
         int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    int unscaled;

    if (src_rect == NULL) {
        Canvas *src = src_ref->canvas;
        self->src_left = src->clip_left;
        self->src_top = src->clip_top;
        self->src_right = src->clip_right;
        self->src_bottom = src->clip_bottom;
    }
    else {
        self->src_left = src_rect[0];
        self->src_top = src_rect[1];
        self->src_right = src_rect[2];
        self->src_bottom = src_rect[3];
        if (self->src_left > self->src_right)
            return 1;
    }

    int32_t *bounds = clip;
    if (bounds == NULL)
        bounds = &self->clip_left;

    int32_t bound;
    bound = self->clip_left;
    if (wrap_sub(bounds[0], bound) < 0)
        bounds[0] = bound;
    bound = self->clip_top;
    if (wrap_sub(bounds[1], bound) < 0)
        bounds[1] = bound;
    bound = self->clip_right;
    if (wrap_sub(bounds[2], bound) > 0)
        bounds[2] = bound;
    bound = self->clip_bottom;
    if (wrap_sub(bounds[3], bound) > 0)
        bounds[3] = bound;

    if (dst_size == NULL) {
        unscaled = 1;
    }
    else {
        int32_t dst_width = wrap_sub(self->src_right, self->src_left);
        if (dst_size[0] != dst_width) {
            unscaled = 0;
        }
        else {
            int32_t dst_height = wrap_sub(self->src_bottom, self->src_top);
            unscaled = (dst_size[1] == dst_height);
        }
    }

    if (unscaled) {
        int32_t src_right = self->src_right;
        int32_t src_left = self->src_left;
        int32_t src_bottom = self->src_bottom;
        int32_t src_top = self->src_top;
        int32_t src_width = wrap_sub(src_right, src_left);
        int32_t src_height = wrap_sub(src_bottom, src_top);

        self->unscaled = 1;
        int32_t bottom_arg = wrap_add(src_height, dst_y);
        int32_t right_arg = wrap_add(dst_x, src_width);
        WIN32(SetRect, &self->dst_left, dst_x, dst_y, right_arg, bottom_arg);

        int32_t cut = wrap_sub(bounds[0], dst_x);
        if (cut > 0) {
            self->src_right = wrap_sub(self->src_right, cut);
            self->dst_left = bounds[0];
        }

        cut = wrap_sub(bounds[1], dst_y);
        if (cut > 0) {
            self->src_top = wrap_add(self->src_top, cut);
            self->dst_top = bounds[1];
        }

        int32_t slack = wrap_add(wrap_sub(src_width, bounds[2]), dst_x);
        if (slack > 0) {
            self->src_left = wrap_add(self->src_left, slack);
            self->dst_right = bounds[2];
        }

        slack = wrap_add(wrap_sub(src_height, bounds[3]), dst_y);
        if (slack > 0) {
            self->src_bottom = wrap_sub(self->src_bottom, slack);
            self->dst_bottom = bounds[3];
        }

        if (self->src_left >= self->src_right)
            return 1;
        if (self->src_top >= self->src_bottom)
            return 1;
        return 0;
    }
    else {
        self->unscaled = 0;
        int32_t bottom_arg = wrap_add(dst_size[1], dst_y);
        int32_t right_arg = wrap_add(dst_size[0], dst_x);
        WIN32(SetRect, &self->dst_left, dst_x, dst_y, right_arg, bottom_arg);

        int32_t rect_left = self->dst_left;
        int32_t rect_right = self->dst_right;
        int32_t rect_top = self->dst_top;
        int32_t src_left = self->src_left;
        int32_t neg_dst_width = wrap_sub(rect_left, rect_right);
        int32_t rect_bottom = self->dst_bottom;
        int32_t src_top = self->src_top;
        int32_t neg_dst_height = wrap_sub(rect_top, rect_bottom);
        int32_t src_right = self->src_right;
        int32_t src_width = wrap_sub(src_right, src_left);
        int32_t src_bottom = self->src_bottom;
        int32_t src_height = wrap_sub(src_bottom, src_top);

        self->y_error = neg_dst_height;
        int32_t double_x = wrap_add(neg_dst_width, neg_dst_width);
        int32_t double_y = wrap_add(neg_dst_height, neg_dst_height);
        self->x_error = neg_dst_width;
        int32_t neg_wrap_x = wrap_neg(double_x);
        int32_t double_width = wrap_shl1(src_width);
        int32_t double_height = wrap_shl1(src_height);
        int32_t neg_wrap_y = wrap_neg(double_y);
        self->x_add = double_width;
        self->y_add = double_height;
        self->x_wrap = neg_wrap_x;
        self->y_wrap = neg_wrap_y;
        if (neg_wrap_x == 0)
            return 1;
        if (neg_wrap_y == 0)
            return 1;

        int32_t cut_x = wrap_sub(bounds[0], rect_left);
        if (cut_x > 0) {
            int32_t error = wrap_add(wrap_mul(double_width, cut_x), neg_dst_width);
            self->x_error = error;
            if (error > 0) {
                int32_t steps = wrap_add(error / neg_wrap_x, 1);
                int32_t adjust = wrap_mul(neg_wrap_x, steps);
                int32_t new_right = wrap_sub(src_right, steps);
                int32_t new_error = wrap_sub(self->x_error, adjust);
                self->src_right = new_right;
                self->x_error = new_error;
            }
            self->dst_left = bounds[0];
        }

        int32_t cut_y = wrap_sub(bounds[1], self->dst_top);
        if (cut_y > 0) {
            int32_t error = wrap_add(wrap_mul(double_height, cut_y), neg_dst_height);
            self->y_error = error;
            if (error > 0) {
                int32_t steps = wrap_add(error / neg_wrap_y, 1);
                int32_t adjust = wrap_mul(neg_wrap_y, steps);
                int32_t new_top = wrap_add(self->src_top, steps);
                int32_t new_error = wrap_sub(self->y_error, adjust);
                self->src_top = new_top;
                self->y_error = new_error;
            }
            self->dst_top = bounds[1];
        }

        int32_t clip_right = bounds[2];
        if (wrap_sub(rect_right, clip_right) > 0) {
            self->dst_right = clip_right;
        }

        int32_t clip_bottom = bounds[3];
        if (wrap_sub(rect_bottom, clip_bottom) > 0) {
            self->dst_bottom = clip_bottom;
        }

        if (src_left >= self->src_right)
            return 1;
        if (self->src_top >= self->src_bottom)
            return 1;
        if (self->dst_left >= self->dst_right)
            return 1;
        if (self->dst_top >= self->dst_bottom)
            return 1;

        int32_t numerator_x = self->x_add;
        int32_t wrap_x = self->x_wrap;
        int32_t step_x = numerator_x / wrap_x;
        self->x_step = step_x;
        int32_t rem_x = wrap_sub(numerator_x, wrap_mul(step_x, wrap_x));

        int32_t wrap_y = self->y_wrap;
        self->x_add = rem_x;

        int32_t numerator_y = self->y_add;
        int32_t step_y = numerator_y / wrap_y;
        self->y_step = step_y;
        int32_t rem_y = wrap_sub(numerator_y, wrap_mul(step_y, wrap_y));

        int32_t error_y = self->y_error;
        self->y_add = rem_y;

        int32_t error_x = wrap_sub(self->x_error, 1);
        error_y = wrap_sub(error_y, 1);
        self->x_error = error_x;
        self->y_error = error_y;
        return 0;
    }
}
