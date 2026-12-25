#include "../types/card_view.h"
#include "../pictures.h"

/* an empty layout on the heap. alloc is the byte the name's allocator is copied from */
static Layout *Layout_New(uint8_t *alloc)
{
    Layout *layout = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
    if (layout != NULL) {
        CALL(ImageList_Construct, &layout->list);
        CALL(Vector_ConstructWithAlloc, &layout->name, alloc);
        layout->list.vtbl = ADDR(Layout_Vtable);
    }
    return layout;
}

/* loads from a file, the name is passed by value */
static void Layout_Load(void *layout, const uint32_t *name)
{
    VCALL(layout, 0, name[0], name[1], name[2], name[3]);
}

static void Surface_GetSize(uint32_t surface, int32_t *width, int32_t *height)
{
    VCALL(surface, 0x38, width, height);
}

/* sets up a banished-card effect, loading the shared card art lists on first use */
GAME_FN(0x43d810, THISCALL, uint32_t, BanishEffect_Construct, (BanishEffect *self, uint32_t card, CardSpot *spot)) {
    uint32_t list_name[4];
    uint32_t exclusion_name[4];
    uint32_t folder_name[4];
    uint8_t alloc_bytes[4];
    alloc_bytes[0] = ORIG_STACK(uint8_t, 0x10);
    alloc_bytes[1] = ORIG_STACK(uint8_t, 0x11);
    alloc_bytes[2] = ORIG_STACK(uint8_t, 0x12);
    alloc_bytes[3] = ORIG_STACK(uint8_t, 0x13);
    uint32_t card_slot = card;
    uint32_t spot_slot = (uint32_t)spot;

    CALL(ScreenObject_Construct, self, 1);
    self->card_pictures = ADDR(CardArt_Vtable);

    uint32_t users = CardArt_Users;
    CardArt_Users = users + 1;
    if (users == 0) {
        CardArt_FullList = Layout_New(&alloc_bytes[0]);
        CardArt_MiniList = Layout_New(&alloc_bytes[1]);

        CALL(String_Construct, list_name, STR(0x5eb89c, "Mege/card/list_card.txt"), &alloc_bytes[2]);
        Layout_Load(CardArt_FullList, list_name);
        CALL(String_Construct, list_name, STR(0x5eb884, "Mege/mini/list_card.txt"), &alloc_bytes[3]);
        Layout_Load(CardArt_MiniList, list_name);

        uint32_t full = CALL(ImageList_Get, CardArt_FullList, 0);
        Surface_GetSize(full, &CardArt_FullWidth, &CardArt_FullHeight);
        uint32_t mini = CALL(ImageList_Get, CardArt_MiniList, 0);
        Surface_GetSize(mini, &CardArt_MiniWidth, &CardArt_MiniHeight);
    }

    Layout *pictures = &self->pictures;
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)(uint32_t)spot;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->vtbl = ADDR(BanishEffect_Vtable);
    self->picture = spot->face_up ? card : 0;
    self->spot = spot->word;
    self->time = 0x40;

    uint32_t exclusion = CALL(String_Construct, exclusion_name, STR(0x5eba34, "duel/effect/exclusion.txt"), &spot_slot);
    uint32_t folder = CALL(String_Construct, folder_name, STR(0x5eb5e0, "Mege/y/"), &card_slot);
    CALL(String_Concat, list_name, folder, exclusion);
    Layout_Load(pictures, list_name);
    CALL(String_Tidy, folder_name, 1);
    CALL(String_Tidy, exclusion_name, 1);

    FIELD(uint32_t, self, 0x0c) = 0x120;
    CALL(Sound_Play, 0x10000024, 0);
    return (uint32_t)self;
}
