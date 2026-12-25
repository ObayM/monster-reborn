#include "../types/button.h"

/* constructor: two bases, then the vtables and its own fields */
GAME_FN(0x447960, THISCALL, Button *, Button_Construct, (Button *self)) {
    Layout *pictures = &self->pictures;
    CALL(ScreenObject_Construct, self, 1);
    CALL(AssetList_Construct, pictures);
    pictures->list.images.alloc = 0;
    pictures->list.images.first = NULL;
    pictures->list.images.last = NULL;
    pictures->list.images.end = NULL;
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = 0;
    pictures->name.text = NULL;
    pictures->name.length = 0;
    pictures->name.room = 0;
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->input.obj = NULL;
    self->input.vtbl = ADDR(InputRef_Vtable);
    self->input.prev = NULL;
    self->input.next = NULL;
    self->offset_x = 0;
    self->offset_y = 0;
    self->draw_mode = 0;
    self->vtbl = ADDR(Button_Vtable);
    self->by_left = 1;
    self->by_right = 0;
    self->pointed_at = 0;
    self->is_default = 0;
    self->released = 0;
    self->down = 0;
    self->enabled = 1;
    self->clicked = 0;
    return self;
}
