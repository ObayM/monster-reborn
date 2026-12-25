#include "../types/deck_windows.h"
#include "../pictures.h"

/* draws the question window onto target: the picture of its current page, and its buttons once it is fully open */
GAME_FN(0x473b80, THISCALL, void, QuestionWindow_Draw, (QuestionWindow *self, void *target))
{
    uint32_t page;
    int32_t unknown;
    int32_t offset[2];
    int32_t size[2];
    int32_t rect[4];
    void *image_list = self->panel.pictures.list.ref.obj;
    page = self->panel.page;
    VCALL(image_list, 0, &page);
    Layout *layout = &self->panel.pictures;
    VCALL(layout, 8, page, -1);
    uint32_t *page_flags = FIELD(uint32_t *, self, 0x38);
    page_flags[page] = 0;
    OwnedPtr *page_pictures = (OwnedPtr *)self->panel.pictures.list.images.first;
    Surface *picture = (Surface *)page_pictures[page].ptr;
    VCALL(picture, SURFACE_SET_KEY_BYTES, 0, 0xff, 0);

    if (self->panel.page == 1)
        return;

    CALL(Panel_GetOpeningRect, self, offset, rect, size, &unknown);
    int32_t state = self->panel.state;

    if (state == PANEL_OPEN) {
        page = self->panel.page;
        image_list = self->panel.pictures.list.ref.obj;
        VCALL(image_list, 0, &page);
        VCALL(layout, 8, page, -1);
        page_flags = FIELD(uint32_t *, self, 0x38);
        page_flags[page] = 0;
        int32_t x = self->panel.x;
        int32_t y = self->panel.y;
        page_pictures = (OwnedPtr *)self->panel.pictures.list.images.first;
        picture = (Surface *)page_pictures[page].ptr;
        VCALL(target, 8, picture, x, y, 0, 0, 0);

        int32_t count = QuestionWindow_ButtonCounts[self->kind];
        for (int32_t i = 0; i < count; i++) {
            VCALL(&self->buttons[i], BUTTON_DRAW, target);
            count = QuestionWindow_ButtonCounts[self->kind];
        }
        return;
    }

    if (state == PANEL_OPENING || state == PANEL_SWITCHING || state == PANEL_CLOSING) {
        page = self->panel.page;
        image_list = self->panel.pictures.list.ref.obj;
        VCALL(image_list, 0, &page);
        VCALL(layout, 8, page, -1);
        page_flags = FIELD(uint32_t *, self, 0x38);
        page_flags[page] = 0;
        int32_t y = self->panel.y + offset[1];
        int32_t x = self->panel.x + offset[0];
        page_pictures = (OwnedPtr *)self->panel.pictures.list.images.first;
        picture = (Surface *)page_pictures[page].ptr;
        VCALL(target, 0x10, picture, x, y, unknown, rect, size, 0);
    }
}
