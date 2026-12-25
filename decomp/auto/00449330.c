#include "../types/asset_list.h"
#include "../types/field_view.h"

static void Layout_Init(Layout *layout, uint8_t *alloc)
{
    CALL(ImageList_ConstructBase, layout);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &layout->name, alloc);
    layout->list.vtbl = ADDR(Layout_Vtable);
}

/* builds the field view and loads the field and terrain effect pictures */
GAME_FN(0x449330, THISCALL, FieldView *, FieldView_Construct, (FieldView *self)) {
    uint8_t alloc[2];
    alloc[0] = ORIG_STACK(uint8_t, 0x12);
    alloc[1] = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);
    Layout_Init(&self->pictures, &alloc[0]);
    Layout_Init(&self->ground_pictures, &alloc[0]);

    TerrainFade *fade = &self->fade;
    CALL(ScreenObject_Construct, fade, 1);
    fade->vtbl = ADDR(TerrainFade_Vtable);
    fade->pictures = (uint32_t)&self->pictures;
    fade->active = 0;
    FIELD(uint32_t, fade, 0x0c) = 0xf00;    /* the layer */

    self->current.obj = NULL;
    self->current.vtbl = ADDR(LayerRef_Vtable);
    self->current.prev = NULL;
    self->current.next = NULL;

    self->vtbl = ADDR(FieldView_Vtable);
    FieldView_Instance = self;
    FIELD(uint32_t, self, 0x0c) = 0xffffff00;

    uint32_t name[4];
    uint32_t folder[4];
    uint32_t path[4];
    uint32_t name_string = CALL(String_Construct, name, STR(0x5ebb24, "duel/field/field.txt"), &alloc[0]);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &alloc[1]);
    CALL(String_Concat, path, folder_string, name_string);
    VCALL(&self->pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, name, 1);

    name_string = CALL(String_Construct, folder, STR(0x5ebb0c, "duel/effect/chinka.txt"), &alloc[1]);
    folder_string = CALL(String_Construct, name, STR(0x5eb5e0, "Mege/y/"), &alloc[0]);
    CALL(String_Concat, path, folder_string, name_string);
    VCALL(&self->ground_pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, name, 1);
    CALL(String_Tidy, folder, 1);

    self->terrain = 0;
    self->next_terrain = 0;
    self->time = 0;
    self->counter = 0;
    FIELD(uint32_t, self, 0x20) = 0xffffffff;   /* marked_player and marked_zone */
    self->blocked = 0;

    return self;
}
