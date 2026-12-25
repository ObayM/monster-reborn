/* Normal and special summon effects */
#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/screen_effect.h"

/* constructor of the summon effect; the first user of the card art loads the two card lists */
GAME_FN(0x44f630, THISCALL, ScreenEffect *, SummonEffect_Construct, (ScreenEffect *self, uint32_t card, CardSpot *spot)) {
    uint8_t full_alloc = 0, mini_alloc = 0;
    uint32_t list_path[4] = {0, 0, 0, 0};
    uint32_t path[4] = {0};
    uint32_t name[4] = {0};
    uint32_t folder[4] = {0};

    CALL(ScreenObject_Construct, self, 1);
    self->time = 0;
    FIELD(uint32_t, self, 0x24) = ADDR(CardArt_Vtable);
    if (CardArt_Users++ == 0) {
        Layout *full = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (full) {
            CALL(ImageList_Construct, full);
            CALL(Vector_ConstructWithAlloc, &full->name, &full_alloc);
            full->list.vtbl = ADDR(Layout_Vtable);
        } else {
            full = NULL;
        }
        CardArt_FullList = full;

        Layout *mini = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (mini) {
            CALL(ImageList_Construct, mini);
            CALL(Vector_ConstructWithAlloc, &mini->name, &mini_alloc);
            mini->list.vtbl = ADDR(Layout_Vtable);
        } else {
            mini = NULL;
        }
        CardArt_MiniList = mini;

        {
            Layout *list = CardArt_FullList;
            CALL(String_Construct, list_path, STR(0x5eb89c, "Mege/card/list_card.txt"), &mini_alloc);
            VCALL(list, ASSETLIST_LOAD_FROM_FILE, list_path[0], list_path[1], list_path[2], list_path[3]);
        }
        {
            Layout *list = CardArt_MiniList;
            CALL(String_Construct, list_path, STR(0x5eb884, "Mege/mini/list_card.txt"), &mini_alloc);
            VCALL(list, ASSETLIST_LOAD_FROM_FILE, list_path[0], list_path[1], list_path[2], list_path[3]);
        }
        {
            Layout *list = CardArt_FullList;
            uint32_t picture = CALL(ImageList_Get, list, 0);
            VCALL(picture, SURFACE_GET_SIZE, &CardArt_FullWidth, &CardArt_FullHeight);
        }
        {
            Layout *list = CardArt_MiniList;
            uint32_t picture = CALL(ImageList_Get, list, 0);
            VCALL(picture, SURFACE_GET_SIZE, &CardArt_MiniWidth, &CardArt_MiniHeight);
        }
    }

    Layout *pictures = (Layout *)((uint8_t *)self + 0x28);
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

    self->vtbl = ADDR(SummonEffect_Vtable);
    self->layer = 0x110;
    uint64_t position = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    FIELD(uint32_t, self, 0x14) = (uint32_t)position;
    FIELD(uint32_t, self, 0x18) = (uint32_t)(position >> 32);
    FIELD(uint32_t, self, 0x20) = card;
    FIELD(uint16_t, self, 0x1c) = spot->word;

    uint32_t name_string = CALL(String_Construct, name, STR(0x5ebce0, "duel/effect/summon.txt"), &spot);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &card);
    CALL(String_Concat, path, folder_string, name_string);
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, name, 1);
    return self;
}

GAME_DELETE(0x44f8b0, SummonEffect_Delete, SummonEffect_Destruct)

static void Name_Free(String *name)
{
    char *text = name->text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }
    String_Reset(name);
}

static void Layout_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    CALL(OwnVec_Erase, &layout->list.images, layout->list.images.first, layout->list.images.last);
    CALL(OwnVec_Clear, &layout->list.images);
    CALL(AssetList_Destruct, layout);
}

/* the last user of the card art takes its two picture lists with it */
static void CardArt_Leave(void)
{
    if (--CardArt_Users != 0)
        return;
    if (CardArt_FullList) {
        VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
        CardArt_FullList = NULL;
    }
    if (CardArt_MiniList) {
        VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
        CardArt_MiniList = NULL;
    }
}

GAME_FN(0x44f8d0, THISCALL, uint32_t, SummonEffect_Destruct, (uint8_t *self)) {
    Layout_Destruct((Layout *)(self + 0x28));
    FIELD(uint32_t, self, 0x24) = ADDR(CardArt_Vtable);
    CardArt_Leave();
    return CALL(ScreenObject_Destruct, self);
}

/* Advances the summon animation by 8 and stays active while it has not reached its end */
GAME_FN(0x44f9f0, THISCALL, uint32_t, SummonEffect_Update, (uint8_t *self)) {
    uint32_t progress = FIELD(uint32_t, self, 0x10) + 8;
    FIELD(uint32_t, self, 0x10) = progress;
    uint8_t active = (int32_t)progress <= 0x100;
    FIELD(uint8_t, self, 0x4) = active;
    return (progress & 0xffffff00) | active;
}

/* draws the summon effect: the card blended in while it grows, then a scrolling close-up of its mini picture */
GAME_FN(0x44fa10, THISCALL, uint32_t, SummonEffect_Draw, (ScreenEffect *self, uint32_t target)) {
    CardSpot *spot = (CardSpot *)((uint8_t *)self + 0x1c);
    uint32_t time = self->time;
    uint32_t flags = spot->word;
    uint32_t side = (~Duel_Seats & 1) ^ (~flags & 1);
    int32_t angle = ((flags >> 14 & 1) + side * 2) << 7;
    int32_t size = (time + 0x40) << 8;
    int32_t slot;

    if (size <= 0x8000) {
        int32_t alpha = EASE(time + 0x38) >> 8;
        slot = FIELD(int32_t, self, 0x20);
        uint32_t card = picture(CardArt_FullList, &slot);
        return CALL(Sprite_DrawBlendedRotated, target, card, FIELD(uint32_t, self, 0x14), FIELD(uint32_t, self, 0x18),
                    angle, size, size, alpha);
    }

    int32_t alpha = EASE(time - 0xa0) * 3 >> 10;
    if (alpha > 0xff)
        alpha = 0xff;

    Layout *pictures = (Layout *)((uint8_t *)self + 0x28);
    void *picker = pictures->list.ref.obj;
    slot = 0;
    VCALL(picker, 0, &slot);
    VCALL(pictures, 8, slot, -1);
    FIELD(uint32_t *, pictures, 0x28)[slot] = 0;
    uint32_t image = FIELD(uint32_t *, pictures, 0x60)[slot * 2 + 1];
    int32_t width, height;
    VCALL(image, SURFACE_GET_SIZE, &width, &height);

    int32_t top = (int32_t)(self->time * 5u) / 8 % height;
    int32_t part_width = CardArt_MiniWidth;
    int32_t part_height = CardArt_MiniHeight;
    if (FIELD(uint8_t, self, 0x1d) & 0x40) {
        int32_t swap = part_width;
        part_width = part_height;
        part_height = swap;
    }

    /* the part shown wraps around the bottom of the picture */
    int32_t bottom = (top + part_height) % height;
    struct rect part = { 0, top, part_width, bottom };
    if (bottom < top) {
        struct rect wrapped = { 0, 0, part_width, bottom };
        slot = 0;
        image = picture(pictures, &slot);
        int32_t y = FIELD(int32_t, self, 0x18) - part_height / 2 - part.top + height;
        int32_t x = FIELD(int32_t, self, 0x14) - part_width / 2;
        VCALL(target, 0x18, image, x, y, alpha, &wrapped, 0, 0);
        part.bottom = height;
    }

    slot = 0;
    image = picture(pictures, &slot);
    int32_t y = FIELD(int32_t, self, 0x18) - part_height / 2;
    int32_t x = FIELD(int32_t, self, 0x14) - part_width / 2;
    return VCALL(target, 0x18, image, x, y, alpha, &part, 0, 0);
}

/* builds the special summon animation and draws the card's picture onto its canvas */
GAME_FN(0x44fcc0, THISCALL, uint32_t, SpSummonEffect_Construct, (SpSummonEffect *self, uint32_t card, uint16_t *spot))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t path[4] = {0, 0, 0, 0};

    CALL(ScreenObject_Construct, self, 1);
    self->effect.time = 0;

    CALL(CardArt_ConstructBase, &self->art);
    self->art.card = -1;
    self->art.field_turned[0].obj = NULL;
    self->art.field_turned[0].vtbl = ADDR(CardPictureRef_Vtable);
    self->art.field_turned[0].prev = NULL;
    self->art.field_turned[0].next = NULL;
    CALL(SharedRef_InitCardPicture, &self->art.field_turned[1], 0, 0);
    CALL(SharedRef_InitCardPicture, &self->art.field_turned[2], 0, 0);
    CALL(SharedRef_InitCardPicture, &self->art.hand, 0, 0);
    CALL(SharedRef_InitCardPicture, &self->art.hand_turned, 0, 0);

    CALL(ImageList_ConstructBase, &self->pictures.list);
    CALL(Vector_ConstructWithAlloc, &self->pictures.list.images, frame + 0x13);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    self->pictures.list.has_load_options = 0;
    self->pictures.list.load_option_c = 0;
    self->pictures.list.load_option_b = 0;
    self->pictures.list.load_option_a = 0;
    self->pictures.name.alloc = (uint8_t)(uintptr_t)spot;
    CALL(String_Tidy, &self->pictures.name, 0);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);

    CALL(Surface_Construct, &self->canvas);
    self->effect.vtbl = ADDR(SpSummonEffect_Vtable);
    self->effect.layer = 0x110;

    uint16_t word = *spot;
    uint64_t pos = CALL64(Place_GetScreenPos, word & 1, (word >> 1) & 0x1f, (word >> 6) & 0xff);
    self->x = (uint32_t)pos;
    self->y = (uint32_t)(pos >> 32);
    self->spot = word;
    self->card = (word & 0x8000) ? card : 0;

    uint32_t file = CALL(String_Construct, frame + 0x38, STR(0x5ebcf8, "duel/effect/sp_summon.txt"), frame + 0x5c);
    uint32_t base = CALL(String_Construct, frame + 0x28, STR(0x5eb5e0, "Mege/y/"), frame + 0x58);
    CALL(String_Concat, path, base, file);
    VCALL(&self->pictures, 0x00, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, frame + 0x28, 1);
    char *text = FIELD(char *, frame, 0x3c);
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }

    /* loads the four pictures of this side */
    int32_t *i = (int32_t *)(frame + 0x5c);
    for (*i = 0; *i < 4; ++*i) {
        VCALL(&self->pictures, 0x08, *i + ((self->spot >> 14) & 1) * 4, 0xffffffff);
    }

    CALL(CardArt_SetCard, &self->art, self->card);

    uint8_t seats = Duel_Seats;
    uint32_t turns = ((self->spot >> 14) & 1) + (((~seats & 1) ^ (~self->spot & 1)) * 2);
    uint32_t picture = CALL(CardArt_GetFieldPicture, &self->art, turns * 90);
    uint32_t *width = (uint32_t *)(frame + 0x1c);
    uint32_t *height = (uint32_t *)(frame + 0x18);
    VCALL(picture, SURFACE_GET_SIZE, width, height);

    VCALL(&self->canvas, SURFACE_CREATE_CLEARED, *width, *height, 0);
    CALL(Surface_BlitConvert, &self->canvas, picture, 0, 0, 0, 0, 0);
    VCALL(&self->canvas, SURFACE_ADD_MIX, picture, 0, 0, 0x40, 0, 0, 0);

    CALL(Sound_Play, 0x1000000e, 0);

    return (uint32_t)self;
}

GAME_DELETE(0x44ff80, SpSummonEffect_Delete, SpSummonEffect_Destruct)

/* destructor: frees the canvas, releases the layout's name and its picture list, then the card art and the base */
GAME_FN(0x44ffa0, THISCALL, uint32_t, SpSummonEffect_Destruct, (SpSummonEffect *self)) {
    OwnedPtr *item;

    CALL(Surface_Destruct, &self->canvas);

    char *text = self->pictures.name.text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint8_t *)(text - 1));
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
    String_Reset(&self->pictures.name);

    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);

    /* the original also has a first loop of OwnedPtr_MoveAssign calls before this one: cmp edi,edi
       always sets ZF, so it never runs */
    OwnedPtr *first = (OwnedPtr *)self->pictures.list.images.first;
    OwnedPtr *end = (OwnedPtr *)self->pictures.list.images.last;
    for (item = first; item != end; item++) {
        CALL(OwnedPtr_Delete, item, 0);
    }
    self->pictures.list.images.last = (uint8_t *)first;
    for (item = (OwnedPtr *)self->pictures.list.images.first; item != first; item++)
        CALL(OwnedPtr_Delete, item, 0);
    CALL(Mem_Free, self->pictures.list.images.first);
    self->pictures.list.images.first = NULL;
    self->pictures.list.images.last = NULL;
    self->pictures.list.images.end = NULL;

    CALL(AssetList_Destruct, (AssetList *)&self->pictures.list);
    CALL(CardArt_Destruct, &self->art);
    return CALL(ScreenObject_Destruct, self);
}

/* advances the timer; busy while it is below 0x140, and the timer's high bytes with the busy flag in the low byte */
GAME_FN(0x4500e0, THISCALL, uint32_t, SpSummonEffect_Update, (SpSummonEffect *self)) {
    self->effect.time += 8;
    self->effect.busy = self->effect.time <= 0x140;
    return (uint32_t)(self->effect.time & 0xffffff00) | self->effect.busy;
}

/* shakes the canvas in, then draws the burst picture for the spot */
GAME_FN(0x450100, THISCALL, void, SpSummonEffect_Draw, (SpSummonEffect *self, uint32_t target)) {
    struct {
        uint8_t unused[0x0c];
        int32_t height;         /* 0x0c */
        int32_t width;          /* 0x10 */
        uint32_t unused_14;
        int32_t slot;           /* 0x18 */
    } *scratch = (void *)guest_frame();

    if (self->effect.time >= 0x40 && self->effect.time < 0x140) {
        VCALL(&self->canvas, SURFACE_GET_SIZE, &scratch->width, &scratch->height);
        uint32_t limit = 0x100 - (Math_Cosines[(self->effect.time - 0xc0) & 0x1ff] >> 13);
        int32_t x = self->x - scratch->width / 2;
        int32_t y = self->y - scratch->height / 2;
        CALL(Wipe_JitterRows, target, &self->canvas, x, y, limit, 0, 0xff, 0);
    }

    if (self->effect.time < 0xc0) {
        CardSpot *spot = (CardSpot *)&self->spot;
        scratch->slot = self->effect.time / 16 % 4 + spot->defense * 4;
        uint32_t image = picture(&self->pictures, &scratch->slot);
        VCALL(image, SURFACE_GET_SIZE, &scratch->width, &scratch->height);

        int32_t alpha = Math_Cosines[(self->effect.time - 0x60) & 0x1ff] >> 8;
        if (alpha > 0xff)
            alpha = 0xff;

        int32_t x = self->x - scratch->width / 2;
        int32_t y = self->y - scratch->height / 2;
        DRAW_FADED(target, image, x, y, alpha, 0, 0);
    }
}
