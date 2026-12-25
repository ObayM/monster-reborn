/* Moving the pointer by itself */
#include "../pictures.h"
#include "../types/pointer_glide.h"
#include "../types/transition.h"

GAME_EMPTY_INIT(0x47fc50, PointerGlide_StaticInit)

/* calls PointerGlide_Start when the value at [startIfKeysUsed_g2+0x30] is >= [startIfKeysUsed_g+0x9f8]; ECX is passed through to the callee unchanged */
GAME_FN(0x47fc80, FASTCALL, uint32_t, PointerGlide_StartIfKeysUsed, (uint32_t ecx, uint32_t edx, uint32_t arg1, uint32_t arg2)) {
    uint32_t still_frames = FIELD(uint32_t, (uint32_t)Mouse_Object, 0x30);
    uint32_t idle_frames = FIELD(uint32_t, (uint32_t)Keys_Object, 0x9f8);
    if (still_frames >= idle_frames) {
        return CALL(PointerGlide_Start, ecx, arg1, arg2);
    }
    return (uint32_t)Keys_Object;
}

/* Moves the real mouse pointer smoothly to a spot. */
GAME_FN(0x47fcb0, THISCALL, void, PointerGlide_Start, (PointerGlide *self, int32_t target_x, int32_t target_y)) {
    if (!FIELD(uint8_t, Game_Instance, 0x1068)) return;
    int32_t mouse_x, mouse_y;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, Mouse_Object, 0), 4), Mouse_Object, &mouse_x, &mouse_y);
    self->dx = target_x - mouse_x;
    self->from_y = mouse_y;
    self->dy = target_y - mouse_y;
    self->from_x = mouse_x;
    CALL(Tween_Start, (Tween *)&self->time, 0, 0x80, 6);
    self->moving = 1;
}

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
