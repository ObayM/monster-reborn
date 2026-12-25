#include "../types/duel_list.h"

/* common start of the duel scroll bars, before the concrete class sets its own vtable */
GAME_FN(0x41c1e0, THISCALL, uint32_t, ScrollBar_ConstructBase, (uint32_t *self)) {
    ScrollBar *scroll = (ScrollBar *)self;
    uint32_t mouse;

    scroll->control.game.obj = NULL;
    scroll->control.game.vtbl = ADDR(MouseRef_Vtable);
    scroll->control.game.next = NULL;
    scroll->control.game.prev = NULL;
    scroll->control.y = 0;
    scroll->control.x = 0;
    scroll->control.origin_y = 0;
    scroll->control.origin_x = 0;
    scroll->drag_mode = -1;
    scroll->unknown_34 = 0xffffffff;
    scroll->control.vtbl = ADDR(ScrollBar_Vtable);
    scroll->reported_part = 0;
    scroll->shown = 0;
    scroll->height = 0x10;
    scroll->arrow_width = 0x10;
    scroll->knob_width = 0x10;
    scroll->track_width = 0x80;
    FIELD(uint8_t, scroll, 0x50) = 0;
    scroll->minimum = 0;
    scroll->maximum = 0x70;
    scroll->value = 0;
    mouse = CALL(Mouse_Get);
    CALL(Control_SetMouse, self, ADDR(MouseRef_Vtable), mouse, 0, 0);
    return (uint32_t)self;
}
