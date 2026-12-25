#include "../types/duel_list.h"
#include "../pictures.h"

/* builds the deck-construction scroll bar and loads its pictures from "Mege/y/deck_c/kaban_bar.txt" */
GAME_FN(0x46dfa0, THISCALL, void *, TrunkBar_Construct, (ScrollBar *bar)) {
    SharedRef mouse_ref = {0};
    uint32_t path[4] = {0};
    String file_name = {0};
    String prefix_name = {0};
    /* the allocator bytes the original leaves to whatever the stack holds there */
    uint8_t alloc_name = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc_prefix = ORIG_STACK(uint8_t, 0x13);
    uint32_t knob_x = 0, knob_y = 0;
    uint32_t track_x = 0, track_y = 0;

    CALL(SharedRef_ConstructMouse, &bar->control.game, 0, 0);
    bar->control.y = 0;
    bar->control.x = 0;
    bar->control.origin_y = 0;
    bar->control.origin_x = 0;
    bar->drag_mode = -1;
    bar->unknown_34 = 0xffffffff;
    bar->control.vtbl = ADDR(ScrollBar_Vtable);
    bar->reported_part = 0;
    bar->shown = 0;
    bar->height = 0x10;
    bar->arrow_width = 0x10;
    bar->knob_width = 0x10;
    bar->track_width = 0x80;
    FIELD(uint8_t, bar, 0x50) = 0;
    bar->minimum = 0;
    bar->maximum = 0x70;
    bar->value = 0;

    uint32_t mouse = CALL(Mouse_Get);
    CALL(SharedRef_ConstructMouse, &mouse_ref, mouse, 0);
    CALL(Control_SetMouse, &bar->control, mouse_ref.vtbl, mouse_ref.obj, mouse_ref.next, mouse_ref.prev);

    CALL(ImageList_Construct, &bar->pictures.list);
    bar->pictures.name.alloc = alloc_name;
    CALL(String_Tidy, &bar->pictures.name, 0);
    bar->pictures.list.vtbl = ADDR(Layout_Vtable);
    bar->control.vtbl = ADDR(TrunkBar_Vtable);

    uint8_t *file_string = (uint8_t *)CALL(String_Construct, &file_name, STR(0x5ec40c, "deck_c/kaban_bar.txt"), &alloc_name);
    uint8_t *prefix_string = (uint8_t *)CALL(String_Construct, &prefix_name, STR(0x5eb5e0, "Mege/y/"), &alloc_prefix);
    CALL(String_Concat, &path, prefix_string, file_string);
    VCALL(&bar->pictures, 0, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &prefix_name, 1);
    CALL(String_Tidy, &file_name, 1);

    void *picture = (void *)CALL(ImageList_Get, &bar->pictures.list, 0);
    VCALL(picture, 0x38, &knob_x, &knob_y);
    picture = (void *)CALL(ImageList_Get, &bar->pictures.list, 2);
    VCALL(picture, 0x38, &track_x, &track_y);

    bar->height = track_y;
    bar->arrow_width = track_y;
    uint8_t shown = bar->shown;
    bar->knob_width = knob_y;
    bar->track_width = 0x1d2;
    bar->unknown_60 = 5;
    FIELD(uint8_t, bar, 0x50) = 0;
    if (shown != 1) {
        bar->shown = 1;
        bar->unknown_34 = 0xffffffff;
    }
    bar->value = 0;
    bar->control.origin_x = 0x307;
    bar->control.origin_y = 0x32;
    bar->control.x = 0;
    bar->control.y = 0;
    return bar;
}
