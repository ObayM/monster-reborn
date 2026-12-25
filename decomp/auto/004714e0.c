#include "../types/asset_list.h"
#include "../types/list_screen.h"
#include "../types/thin_scroll_bar.h"

/* moves the scroll bar on the mouse wheel over the window and fits it to the number of names */
GAME_FN(0x4714e0, THISCALL, uint32_t, ListScreen_HandleWheel, (ListScreen *self)) {
    int32_t number = 0, width = 0, height = 0, mouse_x = 0, mouse_y = 0;

    VCALL(self->panel.pictures.list.ref.obj, 0, &number);
    Layout *pictures = &self->panel.pictures;
    VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
    FIELD(int32_t *, pictures, 0x28)[number] = 0;
    Surface *window = (Surface *)((OwnedPtr *)pictures->list.images.first)[number].ptr;
    VCALL(window, SURFACE_GET_SIZE, &width, &height);

    int32_t top = self->top;
    int32_t left = self->left;
    int32_t bottom = height + top;
    int32_t right = left + width;
    VCALL(self->panel.mouse, 4, &mouse_x, &mouse_y);

    ThinScrollBar *bar = (ThinScrollBar *)self->scroll;
    if (mouse_x > left && mouse_x < right && mouse_y > top && mouse_y < bottom) {
        int32_t wheel = VCALL(self->panel.mouse, 0x44);
        if (wheel > 0) {
            if (bar->enabled)
                bar->value -= bar->value > bar->min;
        } else if (wheel < 0) {
            if (bar->enabled)
                bar->value += bar->value < bar->max;
        }
    }

    /* six names fit */
    int32_t count = 0;
    int too_many = 0;
    if (self->names.first != 0) {
        count = (int32_t)((uint32_t)self->names.last - (uint32_t)self->names.first) >> 4;
        too_many = (uint32_t)count > 6;
    }
    if (too_many) {
        bar->min = 0;
        bar->max = count - 6;
    } else if (bar->enabled) {
        bar->enabled = 0;
        bar->unknown_34 = -1;
    }
    return VCALL(bar, 0x34);
}
