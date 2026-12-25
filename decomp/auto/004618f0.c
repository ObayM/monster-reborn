#include "../types/panel.h"

/* While the panel is dragged, reports the mouse position plus the drag offset, otherwise its own position. */
GAME_FN(0x4618f0, THISCALL, void, Panel_GetPosition, (Panel *self, uint32_t *outX, uint32_t *outY)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    if (!self->dragging) {
        *outX = self->x;
        *outY = self->y;
        return;
    }
    uint8_t *mouse = (uint8_t *)self->mouse;
    uint32_t *mouse_vtbl = *(uint32_t **)mouse;
    CALL_THIS(mouse_vtbl[1], mouse, (uint32_t *)(frame + 0x4), (uint32_t *)(frame + 0x8));
    *outX = self->drag_x + *(uint32_t *)(frame + 0x4);
    *outY = self->drag_y + *(uint32_t *)(frame + 0x8);
}
