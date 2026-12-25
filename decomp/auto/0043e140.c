#include "../types/game_mouse.h"
#include "../types/popup.h"

/* moves the window while the pointer holds it, and starts and stops the drag */
GAME_FN(0x43e140, THISCALL, uint8_t, Popup_Drag, (Popup *self)) {
    uint32_t fade = self->fade;
    if (fade != 0) return fade & ~0xffu;
    if (self->done) return CALL_THIS(*(uint32_t *)(self->vtbl + 0x18), self);

    GameMouse *mouse = Mouse_Object;
    int32_t x, y;
    CALL_THIS(*(uint32_t *)(mouse->vtbl + 4), mouse, &x, &y);

    if (self->dragging) {
        if ((CALL_THIS(*(uint32_t *)(mouse->vtbl + 0x0c), mouse) & 0xff) == 0) {
            self->dragging = 0;
            return 1;
        }
        int32_t new_y = y - self->drag_y;
        int32_t new_x = x - self->drag_x;
        int32_t width = self->width;
        self->y = new_y;
        self->x = new_x;
        int32_t limit = width / 4 + 0x320;
        if (new_x > limit) {
            self->x = limit;
        } else {
            limit = -(width / 4);
            if (new_x < limit) self->x = limit;
        }
        limit = self->height / 4 + 0x258;
        if (new_y > limit) {
            self->y = limit;
            return 1;
        }
        limit = -(self->height / 4);
        if (new_y < limit) self->y = limit;
        return 1;
    }

    VCALL(self, POPUP_HANDLE_INPUT, mouse);
    uint32_t idle = CALL_THIS(*(uint32_t *)(self->vtbl + 0x18), self);
    if ((idle & 0xff) == 0) return idle & ~0xffu;

    if ((VCALL(mouse, MOUSE_IS_PRESSED2) & 0xff) != 0) {
        int32_t offset_x = x - self->x;
        int32_t offset_y = y - self->y;
        self->dragging = 1;
        self->drag_x = offset_x;
        self->drag_y = offset_y;
        CALL_THIS(*(uint32_t *)(mouse->vtbl + 0x18), mouse);
    }
    return 1;
}
