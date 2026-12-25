#include "../pictures.h"
#include "../types/pointer_glide.h"
#include "../types/transition.h"

/* Moves the pointer one step along its way and returns 1 while it is still going. */
/* The pointer's position on the way: the start plus the remaining distance scaled by the cosine table */
static int glide_position(PointerGlide *self, int32_t delta, int32_t from)
{
    int step = (int)((uint32_t)self->time << 7) / 128 - 0x80;
    return ((int)((uint32_t)delta * (uint32_t)EASE(step)) >> 16) + from;
}

/* stops when somebody else moved the mouse, if stop_if_moved is set */
GAME_FN(0x47fd20, THISCALL, uint8_t, PointerGlide_Step, (PointerGlide *self, uint8_t show)) {
    if (!FIELD(uint8_t, Game_Instance, 0x1068) || !self->moving) return 0;
    if (self->stop_if_moved) {
        int x = glide_position(self, self->dx, self->from_x);
        int y = glide_position(self, self->dy, self->from_y);
        int at_x, at_y;
        CALL_THIS(VIRTUAL(Mouse_Object, 4), Mouse_Object, &at_x, &at_y);
        if (at_x != x || at_y != y) {
            self->moving = 0;
            return 0;
        }
    }
    uint8_t going = self->time != self->end_time;
    if (going) CALL(Tween_Next, (Tween *)&self->time);
    else self->moving = 0;
    if (show) CALL_THIS(VIRTUAL(Mouse_Object, 0x1c), Mouse_Object,
                        glide_position(self, self->dx, self->from_x),
                        glide_position(self, self->dy, self->from_y));
    return going;
}
