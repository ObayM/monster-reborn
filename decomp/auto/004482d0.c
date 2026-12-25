#include "../types/duel_list.h"

/* constructs a scroll bar: its control base, measurements, mouse reference and picture layout */
GAME_FN(0x4482d0, THISCALL, uint32_t, ScrollBar_Construct, (ScrollBar *self)) {
    uint32_t mouse[4];
    uint32_t mouse_obj;
    uint8_t alloc;
    Layout *pictures;

    self->control.game.obj = NULL;
    self->control.game.vtbl = ADDR(MouseRef_Vtable);
    self->control.game.prev = NULL;
    self->control.game.next = NULL;
    self->control.y = 0;
    self->control.x = 0;
    self->control.origin_y = 0;
    self->control.origin_x = 0;
    self->drag_mode = -1;
    self->unknown_34 = 0xffffffff;
    self->control.vtbl = ADDR(ScrollBar_Vtable);
    self->reported_part = 0;
    self->shown = 0;
    self->height = 16;
    self->arrow_width = 16;
    self->knob_width = 16;
    self->track_width = 128;
    FIELD(uint8_t, self, 0x50) = 0;
    self->minimum = 0;
    self->maximum = 112;
    self->value = 0;

    mouse_obj = CALL(Mouse_Get);
    mouse[0] = ADDR(MouseRef_Vtable);
    mouse[1] = mouse_obj;
    mouse[2] = 0;
    mouse[3] = 0;
    CALL(Control_SetMouse, self, mouse[0], mouse[1], mouse[2], mouse[3]);

    pictures = &self->pictures;
    CALL(AssetList_Construct, pictures);

    alloc = ORIG_STACK(uint8_t, 0x0f);
    pictures->list.images.first = NULL;
    pictures->list.images.alloc = alloc;
    pictures->list.images.last = NULL;
    pictures->list.images.end = NULL;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;

    alloc = ORIG_STACK(uint8_t, 0x0f);
    pictures->name.alloc = alloc;
    CALL(String_Tidy, &pictures->name, 0);

    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->control.vtbl = ADDR(InputRef_Vtable) + 0x8;
    return (uint32_t)self;
}
