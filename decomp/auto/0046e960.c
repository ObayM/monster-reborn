#include "../types/duel_list.h"

/* Builds the deck detail bar: a scroll bar whose pictures come from deck_c/detail_bar.txt. */
GAME_FN(0x46e960, THISCALL, uint32_t, DetailBar_Construct, (ScrollBar *self)) {
    uint32_t mouse_ref[4];
    uint32_t path[4];
    String file_name;
    String directory;
    uint32_t first_width = 0, entry_width = 0;
    uint8_t name_alloc = ORIG_STACK(uint8_t, 0x11);
    uint8_t file_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t directory_alloc = ORIG_STACK(uint8_t, 0x13);
    uint32_t index, entry_height = 0, first_height = 0;
    Layout *layout = (Layout *)((uint8_t *)self + 0x64);
    uint32_t file_string, directory_string, object;
    uint32_t *vtbl;

    CALL(SharedRef_ConstructMouse, &self->control.game, 0, 0);
    self->control.y = 0;
    self->control.x = 0;
    self->control.origin_y = 0;
    self->control.origin_x = 0;
    self->drag_mode = -1;
    self->unknown_34 = -1;
    self->control.vtbl = ADDR(ScrollBar_Vtable);
    self->reported_part = 0;
    self->shown = 0;
    self->height = 0x10;
    self->arrow_width = 0x10;
    self->knob_width = 0x10;
    self->track_width = 0x80;
    FIELD(uint8_t, self, 0x50) = 0;
    self->minimum = 0;
    self->maximum = 0x70;
    self->value = 0;

    object = CALL(Mouse_Get);
    CALL(SharedRef_ConstructMouse, mouse_ref, object, 0);
    CALL(Control_SetMouse, self, mouse_ref[0], mouse_ref[1], mouse_ref[2], mouse_ref[3]);

    CALL(ImageList_ConstructBase, layout);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &layout->name, &name_alloc);
    layout->list.vtbl = ADDR(Layout_Vtable);
    self->control.vtbl = ADDR(DetailBar_Vtable);

    file_string = CALL(String_Construct, &file_name, STR(0x5ec460, "deck_c/detail_bar.txt"), &file_alloc);
    directory_string = CALL(String_Construct, &directory, STR(0x5eb5e0, "Mege/y/"), &directory_alloc);
    CALL(String_Concat, path, directory_string, file_string);
    VCALL(layout, 0, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &directory, 1);
    CALL(String_Tidy, &file_name, 1);

    object = CALL(ImageList_Get, layout, 0);
    VCALL(object, 0x38, &first_width, &first_height);

    index = 2;
    object = (uint32_t)layout->list.ref.obj;
    VCALL(object, 0, &index);
    VCALL(layout, 8, index, -1);
    FIELD(uint32_t, FIELD(uint32_t, layout, 0x28), index * 4) = 0;

    object = FIELD(uint32_t, FIELD(uint32_t, layout, 0x60), index * 8 + 4);
    VCALL(object, 0x38, &entry_width, &entry_height);

    self->height = entry_height;
    self->arrow_width = entry_height;
    self->knob_width = first_height;
    self->track_width = 0x6e;
    self->unknown_60 = 0x13;
    FIELD(uint8_t, self, 0x50) = 0;
    self->control.origin_x = 0xbf;
    self->control.origin_y = 0x187;
    return (uint32_t)self;
}
