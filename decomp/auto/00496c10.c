#include "../types/canvas.h"

/* clamps a rect (or the canvas's own rect when NULL) against the canvas's bounds, writes the result to out */
GAME_FN(0x496c10, THISCALL, int32_t *, Canvas_ClipRect, (Canvas *self, int32_t *out, int32_t *in)) {
    if (in == NULL) in = &self->clip_left;
    int32_t left = in[0];
    int32_t top = in[1];
    int32_t right = in[2];
    int32_t bottom = in[3];
    if (self->clip_left > left) left = self->clip_left;
    if (self->clip_right < right) right = self->clip_right;
    if (self->clip_top > top) top = self->clip_top;
    if (self->clip_bottom < bottom) bottom = self->clip_bottom;
    out[0] = left;
    out[1] = top;
    out[2] = right;
    out[3] = bottom;
    return out;
}
