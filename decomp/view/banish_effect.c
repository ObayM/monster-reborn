/* Animation of a card being banished */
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

GAME_DELETE(0x43da90, BanishEffect_Delete, BanishEffect_Destruct)

/* Frees the picture layout's name string, clears its image list, and drops the shared card art lists when no one else uses them. */
GAME_FN(0x43dab0, THISCALL, uint32_t, BanishEffect_Destruct, (BanishEffect *self)) {
    Layout *pictures = &self->pictures;

    uint32_t name_text = FIELD(uint32_t, self, 0xa0);
    if (name_text != 0) {
        uint8_t *block = (uint8_t *)name_text - 1;
        uint8_t users = *block;
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, block);
        } else {
            *block = (uint8_t)(users - 1);
        }
    }
    pictures->name.text = NULL;
    pictures->name.length = 0;
    pictures->name.room = 0;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    OwnedPtr *last = (OwnedPtr *)pictures->list.images.last;
    OwnedPtr *first = (OwnedPtr *)pictures->list.images.first;
    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, first, last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);
    FIELD(uint32_t, self, 0x1c) = ADDR(CardArt_Vtable);

    uint32_t count = CardArt_Users - 1;
    CardArt_Users = count;
    if (count == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }
    return CALL(ScreenObject_Destruct, self);
}

/* always false */
GAME_FN(0x43dbd0, THISCALL, uint8_t, BanishEffect_ReturnFalse, (BanishEffect *self)) {
    return 0;
}

/* draws a card being summoned: the card until 0x80, then a flash that grows out of it, three rays and a ring around it */
GAME_FN(0x43dbe0, THISCALL, void, BanishEffect_Draw, (BanishEffect *self, uint32_t dst))
{
    Layout *list = &self->pictures;
    int time = self->time + 8, i, w, h, size[2];
    uint32_t spot = self->spot, pic;
    self->time = time;
    uint64_t at = CALL64(Place_GetScreenPos, spot & 1, spot >> 1 & 0x1f, spot >> 6 & 0xff);
    int x = (uint32_t)at, y = at >> 32, card_w = CardArt_MiniWidth, card_h = CardArt_MiniHeight;
    if (self->time < 0x80) {
        pic = CALL(ImageList_Get, PICTURES, self->picture);
        CALL(Sprite_DrawRotated, dst, pic, x - card_w / 2, y - card_h / 2, ((Duel_Seats ^ self->spot) & 1) * 180, 0x10000);
    }
    if (self->time > 0x80) {
        i = 2;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        time = self->time;
        int bright = EASE(time - 0x80), scale = time > 0x80 ? (bright >> 9) + 0x80 : 0x100;
        size[0] = w * scale >> 8;
        size[1] = h * scale >> 8;
        i = time / 8 % 6 + 2;
        pic = picture(list, &i);
        DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, bright >> 7, 0, size);
    }
    if (self->time <= 0x80) {
        i = 1;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        int alpha = EASE(self->time * 2 - 0x100) >> 8;
        size[0] = alpha * w >> 8;
        size[1] = h;
        for (int ray = -1; ray <= 1; ray++) {
            int middle = ray * (w + 1) + x;
            i = 1;
            pic = picture(list, &i);
            DRAW_FADED(dst, pic, middle - size[0] / 2, y - size[1] / 2, alpha, 0, size);
        }
    }
    if (self->time >= 0x60) {
        i = 0;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        time = self->time;
        int alpha = (time > 0x80 ? EASE(time - 0x80) : EASE(time * 4)) >> 8;
        int scale = time > 0x80 ? (EASE(time - 0x80) >> 9) + 0x80 : 0x100;
        size[0] = w * scale >> 8;
        size[1] = h * scale >> 8;
        i = 0;
        pic = picture(list, &i);
        DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, alpha, 0, size);
    }
    if (self->time >= 0x100) {
        CALL_THIS(VIRTUAL(PICTURES, 0xc), PICTURES, self->picture);
        self->active = 0;
    }
}
