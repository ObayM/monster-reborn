/* Trunk and card text scroll bars */
#include "../types/asset_list.h"
#include "../types/deck_table.h"
#include "../types/duel_list.h"
#include "../types/game_mouse.h"
#include "../pictures.h"
#include "../types/thin_scroll_bar.h"

/* destructor */
GAME_FN(0x46c940, THISCALL, void, TrunkBar_Destruct, (ThinScrollBar *self)) {
    Layout *pictures = &self->pictures;
    char *text = pictures->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);
    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);

    self->control.vtbl = ADDR(Control_Vtable);
    SharedRef *game = &self->control.game;
    game->vtbl = ADDR(MouseRef_Vtable);
    SHARED_REF_LEAVE(game, VCALL(obj, 0x24, 1))
    game->vtbl = ADDR(BaseRef_Vtable);
}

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

GAME_DELETE(0x46e170, TrunkBar_Delete, TrunkBar_Destruct)

/* Trunk scroll bar wheel: turns the value while the pointer is over the card field and nothing is animating */
GAME_FN(0x46e190, THISCALL, uint32_t, TrunkBar_HandleWheel, (ScrollBar *self)) {
    if (DeckTable_CardsMoving != 0)
        return 0;
    DeckTable *table = DeckTable_Current;
    if (table->anim_state != 0)
        return 0;
    if (table->held != 0)
        return 0;

    uint8_t *frame = (uint8_t *)guest_frame();
    GameMouse *mouse = Mouse_Object;
    uint32_t vtbl = *(uint32_t *)mouse;
    CALL_THIS(*(uint32_t *)(vtbl + 4), mouse, frame + 4, frame + 8);
    int32_t x = *(int32_t *)(frame + 4);
    int32_t y = *(int32_t *)(frame + 8);

    if (x > 0xde && x < 0x307 && y > 0x32 && y < 0x22d) {
        mouse = Mouse_Object;
        vtbl = *(uint32_t *)mouse;
        int32_t wheel = (int32_t)CALL_THIS(*(uint32_t *)(vtbl + 0x44), mouse);
        if (wheel < 0) {
            if (self->shown != 0) {
                int32_t value = self->value;
                uint32_t step = (value < self->maximum) ? 1u : 0u;
                self->value = (int32_t)((uint32_t)value + step);
            }
        } else if (wheel > 0) {
            if (self->shown != 0) {
                int32_t value = self->value;
                uint32_t step = (value > self->minimum) ? 1u : 0u;
                self->value = (int32_t)((uint32_t)value - step);
                CALL(ScrollBar_Update, self);
                return 0;
            }
        }
    }
    CALL(ScrollBar_Update, self);
    return 0;
}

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

GAME_DELETE(0x46eb60, DetailBar_Delete, DetailBar_Destruct)

/* destructor */
GAME_FN(0x46eb80, THISCALL, void, DetailBar_Destruct, (ThinScrollBar *self)) {
    Layout *pictures = &self->pictures;
    char *text = pictures->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);
    Vector *images = &pictures->list.images;
    uint8_t *last = images->last;
    uint8_t *first = images->first;
    CALL(OwnVec_Erase, images, first, last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);

    self->control.vtbl = ADDR(Control_Vtable);
    SharedRef *game = &self->control.game;
    game->vtbl = ADDR(MouseRef_Vtable);
    SHARED_REF_LEAVE(game, VCALL(obj, 0x24, 1))
    game->vtbl = ADDR(BaseRef_Vtable);
}

/* draws the lit arrow while the pointer is on one, then the thumb */
GAME_FN(0x46eca0, THISCALL, uint32_t, DetailBar_Draw, (ThinScrollBar *self, uint32_t *target)) {
    volatile int32_t number;
    int32_t offset = 3;

    if (!self->enabled)
        return 0;
    Layout *pictures = &self->pictures;
    int32_t part = self->pointed_part;

    if (part == -1 || part == 1) {
        number = part == -1 ? 2 : 3;
        VCALL(self->pictures.list.ref.obj, 0, &number);
        VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
        FIELD(int32_t *, pictures, 0x28)[number] = 0;

        int32_t y;
        if (part == 1)
            y = self->track_height + self->arrow_height + self->control.y + self->control.origin_y;
        else
            y = self->control.y + self->control.origin_y;
        int32_t x = self->control.x + self->control.origin_x;
        VCALL(target, SURFACE_COPY_KEYED, ((OwnedPtr *)pictures->list.images.first)[number].ptr, x, y, 0, 0, 0);
    }

    /* unknown_2c == 3 keeps the thumb at unknown_30, otherwise it follows the value */
    if (self->unknown_2c == 3) {
        offset = self->unknown_30;
    } else {
        int32_t room = self->track_height - self->thumb_height;
        int32_t passed = self->value - self->min;
        int32_t range = self->max - self->min;
        offset = (int32_t)((int64_t)(range / 2 + room * passed) / range);
    }

    number = 0;
    VCALL(self->pictures.list.ref.obj, 0, &number);
    VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
    FIELD(int32_t *, pictures, 0x28)[number] = 0;
    int32_t y = self->arrow_height + self->control.y + self->control.origin_y + offset;
    int32_t x = self->control.x + self->control.origin_x;
    VCALL(target, SURFACE_COPY_KEYED, ((OwnedPtr *)pictures->list.images.first)[number].ptr, x, y, 0, 0, 0);
    return 0;
}
