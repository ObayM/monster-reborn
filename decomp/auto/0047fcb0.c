#include "../types/pointer_glide.h"
#include "../types/transition.h"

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
