#include "../types/screen.h"

/* constructor: initialises fields, calls base-style init with the mouse and sets the final vtable */
GAME_FN(0x484840, THISCALL, uint32_t, VolumeSlider_Construct, (VolumeSlider *self)) {
    self->game.obj = NULL;
    self->game.vtbl = ADDR(MouseRef_Vtable);
    self->game.prev = NULL;
    self->game.next = NULL;
    self->y = 0;
    self->x = 0;
    self->origin_y = 0;
    self->origin_x = 0;
    self->drag_mode = -1;
    self->unknown_34 = -1;
    self->vtbl = ADDR(ScrollBar_Vtable);
    self->reported_part = 0;
    self->shown = 0;
    self->height = 16;
    self->arrow_width = 16;
    self->knob_width = 16;
    self->track_width = 0x80;
    self->vertical = 0;
    self->minimum = 0;
    self->maximum = 0x70;
    self->value = 0;
    uint32_t mouse = CALL(Mouse_Get);
    CALL(Control_SetMouse, self, ADDR(MouseRef_Vtable), mouse, 0, 0);
    self->vtbl = ADDR(VolumeSlider_Vtable);
    return (uint32_t)self;
}
