#include "../types/deck_windows.h"
#include "../pictures.h"

/* Draws the current page's picture, and the button once the window is open. */

/* how many buttons page `page` of kind `kind` has, from the original's table */
static int32_t NoticeWindow_ButtonCount(NoticeWindow *self)
{
    return *(int32_t *)(uintptr_t)(ADDR(NoticeWindow_ButtonCounts) + (self->panel.page + self->kind * 4u) * 4u);
}

GAME_FN(0x4744a0, THISCALL, void, NoticeWindow_Draw, (NoticeWindow *self, Surface *target)) {
    if (self->panel.page == 1) {
        return;
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    CALL(Panel_GetOpeningRect, self, frame + 0x18, frame + 0x28, frame + 0x20, frame + 0x14);

    switch (self->panel.state) {
    case PANEL_OPENING:
    case PANEL_SWITCHING:
    case PANEL_CLOSING: {
        *(uint32_t *)(frame + 0x10) = self->panel.page;
        VCALL(self->panel.pictures.list.ref.obj, 0, frame + 0x10);

        uint32_t id = *(uint32_t *)(frame + 0x10);
        VCALL(&self->panel.pictures, 8, id, -1);

        id = *(uint32_t *)(frame + 0x10);
        *(uint32_t *)(uintptr_t)(FIELD(uint32_t, self, 0x38) + id * 4u) = 0;

        uint32_t y_offset = ORIG_STACK(uint32_t, 0x1c);
        uint32_t height = ORIG_STACK(uint32_t, 0x14);
        uint32_t draw_y = self->panel.y + y_offset;
        uint32_t x_offset = ORIG_STACK(uint32_t, 0x18);
        uint32_t draw_x = self->panel.x + x_offset;
        id = ORIG_STACK(uint32_t, 0x10);
        uint32_t picture = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, self, 0x70) + id * 8u + 4u);

        VCALL(target, 0x10, picture, draw_x, draw_y, height, frame + 0x28, frame + 0x20, 0);
        return;
    }
    case PANEL_OPEN: {
        *(uint32_t *)(frame + 0x10) = self->panel.page;
        VCALL(self->panel.pictures.list.ref.obj, 0, frame + 0x10);

        uint32_t id = *(uint32_t *)(frame + 0x10);
        VCALL(&self->panel.pictures, 8, id, -1);

        id = *(uint32_t *)(frame + 0x10);
        *(uint32_t *)(uintptr_t)(FIELD(uint32_t, self, 0x38) + id * 4u) = 0;

        uint32_t y = self->panel.y;
        uint32_t x = self->panel.x;
        id = *(uint32_t *)(frame + 0x10);
        uint32_t picture = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, self, 0x70) + id * 8u + 4u);

        VCALL(target, SURFACE_COPY_KEYED, picture, x, y, 0, 0, 0);

        int32_t count = NoticeWindow_ButtonCount(self);
        if (count <= 0) {
            return;
        }

        int32_t i = 0;
        Button *button = &self->ok;
        for (;;) {
            VCALL(button, BUTTON_DRAW, target);
            i++;
            button++;
            count = NoticeWindow_ButtonCount(self);
            if (i >= count) {
                return;
            }
        }
    }
    }
}
