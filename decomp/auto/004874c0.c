#include "../types/card_view.h"
#include "../types/duel.h"
#include "../types/place_marks.h"

/* Text_Release() taking the address as a number, which is what this function needs to compile as before */
static void Release_Path(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = (uint8_t)(count - 1);
    }
}

/* builds the mark over a card picked as fusion material and loads duel/effect/fusion.txt */
GAME_FN(0x4874c0, THISCALL, FusionMark *, FusionMark_Construct, (FusionMark *self, CardSpot *spot, uint32_t released)) {
    String file = {0}, directory = {0}, path = {0};
    uint32_t file_allocator, directory_allocator;

    CALL(ScreenObject_Construct, &self->object, 1);
    self->object.vtbl = ADDR(PlaceMark_BaseVtable);
    Layout *pictures = &self->pictures;
    self->released = released;
    self->time = 0;
    self->angle = 0;

    file_allocator = (uint32_t)pictures;    /* the allocator bytes are whatever these hold */
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)(uint32_t)pictures;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->object.vtbl = ADDR(FusionMark_Vtable);

    if (spot->place == PLACE_HAND)
        self->object.layer = (spot->index << 4) + 0x201;
    else
        self->object.layer = 0x110;
    self->spot = spot->word;
    self->place = CALL(CardViews_Get, spot->player, spot->place, spot->index);

    directory_allocator = (uint32_t)spot;
    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ebd98, "duel/effect/fusion.txt"), &file_allocator);
    uint32_t directory_string = CALL(String_Construct, &directory, STR(0x5eb5e0, "Mege/y/"), &directory_allocator);
    CALL(String_Concat, &path, directory_string, file_string);
    VCALL(pictures, 0, FIELD(uint32_t, &path, 0), path.text, path.length, path.room);
    CALL(String_Tidy, &directory, 1);
    Release_Path((uint32_t)file.text);

    self->object.active = self->place != 0;
    return self;
}
