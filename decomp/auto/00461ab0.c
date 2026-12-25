#include "../types/panel.h"

/* per-frame update: tracks the owner object's position/state and advances counters */
#define VT(o, off) (((uint32_t *)FIELD(uint32_t, (o), 0))[(off) / 4])

GAME_FN(0x461ab0, THISCALL, void, Panel_Update, (Panel *self)) {
    int32_t x = 0, y = 0;
    uint32_t mouse = self->mouse;
    int32_t old_mouse_x, old_mouse_y;

    CALL_THIS(VT(mouse, 0x04), mouse, &x, &y);
    if ((uint8_t)CALL_THIS(VT(self, PANEL_HIT_TEST), self) &&
        (uint8_t)CALL_THIS(VT(self->mouse, 0x2c), self->mouse)) {
        self->drag_x = self->x - x;
        self->dragging = 1;
        self->drag_y = self->y - y;
    } else if (self->dragging != 0) {
        mouse = self->mouse;
        if ((uint8_t)CALL_THIS(VT(mouse, 0x38), mouse)) {
            self->x = self->drag_x + x;
            self->dragging = 0;
            self->y = self->drag_y + y;
        }
    }

    if (self->progress < 0x80) {
        self->progress += 0xc;
    } else {
        int32_t state = self->state;
        if (state == PANEL_OPENING) {
            self->state = PANEL_OPEN;
            CALL_THIS(VT(self, PANEL_ON_OPENED), self);
        } else if (state == PANEL_SWITCHING || state == PANEL_CLOSING) {
            self->state = PANEL_CLOSED;
            CALL_THIS(VT(self, PANEL_ON_CLOSED), self);
        }
    }

    mouse = self->mouse;
    old_mouse_x = self->last_mouse_x;
    old_mouse_y = self->last_mouse_y;
    self->unknown_c8 = 0;
    self->unknown_d8 = 0;
    CALL_THIS(VT(mouse, 0x04), mouse, &x, &y);
    int32_t idle = self->idle_frames;
    self->last_mouse_x = x;
    mouse = self->mouse;
    self->last_mouse_y = y;
    self->idle_frames = idle + 1;
    if ((uint8_t)CALL_THIS(VT(mouse, 0x2c), mouse)) {
        if (self->idle_frames < 0xc) {
            self->unknown_d8 = 1;
            self->idle_frames = 0xc;
        }
        self->idle_frames = 0;
    }
    if (old_mouse_x != x || old_mouse_y != y) {
        self->idle_frames = 0xc;
    }
}
