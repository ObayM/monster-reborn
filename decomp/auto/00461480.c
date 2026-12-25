#include "../types/panel.h"

/* constructs a panel and its picture list, and remembers the current mouse position as the exit point */
GAME_FN(0x461480, THISCALL, uint8_t *, Panel_Construct, (Panel *self)) {
    uint8_t uninit_byte = ORIG_STACK(uint8_t, 0xf);
    uint32_t mouse_x = 0, mouse_y = 0;
    Layout *pictures = &self->pictures;

    CALL(ScreenObject_Construct, self, 1);
    CALL(AssetList_Construct, pictures);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = uninit_byte;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->dragging = 0;
    self->page = 0;
    self->progress = 0x80;
    self->state = PANEL_HIDDEN;
    self->unknown_c8 = 1;
    self->idle_frames = 0x3e8;
    self->unknown_d8 = 0;
    self->unknown_d9 = 0;
    self->buttons.alloc = uninit_byte;
    self->buttons.first = 0;
    self->buttons.last = 0;
    self->buttons.end = 0;
    self->draw_style = 0;
    self->base.vtbl = ADDR(Panel_Vtable);
    self->drag_y = 0;
    self->drag_x = 0;
    uint32_t mouse = (uint32_t)Mouse_Object;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, mouse, 0), 0x04), mouse, &mouse_x, &mouse_y);
    self->return_x = mouse_x;
    self->return_y = mouse_y;
    return (uint8_t *)self;
}
