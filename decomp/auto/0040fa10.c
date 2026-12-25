#include "../types/game_mouse.h"

/* once per frame: shifts the wheel history, clears the consumed flag, counts still frames */
GAME_FN(0x40fa10, THISCALL, uint32_t, GameMouse_Update, (GameMouse *self)) {
    int32_t old_wheel = self->wheel;
    int32_t old_x = self->x;
    int32_t old_y = self->y;
    uint32_t old_buttons = self->buttons;
    self->wheel = self->next_wheel;
    self->consumed = 0;
    self->last_wheel = old_wheel;
    self->still_frames = self->still_frames + 1;
    CALL(MouseState_Update, self);
    if (self->x != old_x || self->y != old_y || self->buttons != old_buttons) {
        self->still_frames = 0;
    }
    return 0;
}
