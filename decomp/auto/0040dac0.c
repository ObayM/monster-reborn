#include "../types/affect_marks.h"
#include "../types/asset_list.h"
#include "../pictures.h"

/* Builds the object and loads the layout "Mege/y/duel/effect/affect.txt". */
GAME_FN(0x40dac0, THISCALL, uint32_t, AffectMarks_Construct, (AffectMarks *self)) {
    uint8_t path_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t folder_alloc = ORIG_STACK(uint8_t, 0x13);
    uint32_t path[4], folder[4], full[4], query[3];

    CALL(ScreenObject_Construct, self, 1);
    Layout *layout = &self->layout;
    self->phase = 0;
    CALL(AssetList_Construct, layout);
    ORIG_STACK(uint32_t, -0x24) = (uint32_t)(uintptr_t)self;
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = path_alloc;
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);
    Surface *strip = &self->strip;
    CALL(Surface_Construct, strip);
    self->card_view = 0;
    self->vtbl = ADDR(AffectMarks_Vtable);
    self->unknown_0c = 0x101;

    uint32_t path_string = CALL(String_Construct, path, STR(0x5eb5e8, "duel/effect/affect.txt"), &path_alloc);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &folder_alloc);
    CALL(String_Concat, full, folder_string, path_string);
    VCALL(layout, ASSETLIST_LOAD_FROM_FILE, full[0], full[1], full[2], full[3]);
    CALL(String_Tidy, folder, 1);
    uint8_t *text = (uint8_t *)path[1];
    if (text != 0) {
        uint8_t *users = text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) CALL(Mem_Free, users);
        else *users = count - 1;
    }

    query[0] = 1;
    query[1] = ORIG_STACK(uint32_t, 0x18);
    query[2] = ORIG_STACK(uint32_t, 0x1c);
    void *holder = layout->list.ref.obj;
    VCALL(holder, 0, &query[0]);
    VCALL(layout, ASSETLIST_USE, query[0], 0xffffffff);
    FIELD(uint32_t *, layout, 0x28)[query[0]] = 0;
    OwnedPtr *pictures = (OwnedPtr *)layout->list.images.first;
    void *picture = pictures[query[0]].ptr;
    VCALL(picture, SURFACE_GET_SIZE, &query[2], &query[1]);
    VCALL(strip, SURFACE_CREATE_CLEARED, query[2], query[1], 1);
    return (uint32_t)self;
}
