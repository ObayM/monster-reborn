/* Card activation and showing a card */
#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/screen_effect.h"

/* builds the activate animation: loads its pictures and makes the canvas the card is drawn on */
GAME_FN(0x450260, THISCALL, ActivateEffect *, ActivateEffect_Construct,
        (ActivateEffect *self, uint32_t card, uint16_t *spot_ptr))
{
    /* copied first, the parameter's own slot serves as a string allocator below */
    uint16_t *spot = spot_ptr;
    String file, folder;
    uint32_t path[4];

    CALL(ScreenObject_Construct, self, 1);
    self->effect.time = 0;
    CALL(ImageList_Construct, &self->pictures.list);
    self->pictures.name.alloc = (uint8_t)(uintptr_t)spot_ptr;
    CALL(String_Tidy, &self->pictures.name, 0);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);
    CALL(Surface_Construct, &self->canvas);
    self->effect.vtbl = ADDR(ActivateEffect_Vtable);

    uint16_t word = *spot;
    uint64_t pos = CALL64(Place_GetScreenPos, word & 1, (word >> 1) & 0x1f, (word >> 6) & 0xff);
    self->x = (uint32_t)pos;
    self->y = (uint32_t)(pos >> 32);

    uint32_t layer = 0x120;
    if ((*spot & 0x3e) == 0x16) {
        layer = (((*spot >> 6) & 0xff) << 4) + 0x201;
    }
    self->effect.layer = layer;
    self->is_monster = CALL(Card_IsMonster, card) != 0;

    uint32_t name = CALL(String_Construct, &file, STR(0x5ebd14, "duel/effect/activate.txt"), &spot_ptr);
    uint32_t base = CALL(String_Construct, &folder, STR(0x5eb5e0, "Mege/y/"), &card);
    CALL(String_Concat, path, base, name);
    VCALL(&self->pictures, 0x00, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &folder, 1);
    CALL(String_Tidy, &file, 1);

    int32_t width, height;
    if ((*spot & 0x3e) == 0x16) {
        width = CardArt_FullWidth / 2;
        height = CardArt_FullHeight / 2;
    } else if (!(*spot & 0x4000)) {
        width = CardArt_MiniWidth;
        height = CardArt_MiniHeight;
    } else {
        width = CardArt_MiniHeight;
        height = CardArt_MiniWidth;
    }
    VCALL(&self->canvas, SURFACE_CREATE_CLEARED, width, height, 0);
    self->canvas.keep_pixels = 1;
    CALL(Surface_SetFillColor, &self->canvas, 0xffffff);
    CALL(Surface_FillRect, &self->canvas, 0);

    return self;
}

GAME_FN(0x450440, THISCALL, uint32_t, ActivateEffect_Delete, (uint32_t self, uint8_t flags)) {
    CALL(ActivateEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* tears down the activate animation: its canvas, the picture list's name and pictures, then the screen object base */
GAME_FN(0x450460, THISCALL, uint32_t, ActivateEffect_Destruct, (ActivateEffect *self)) {
    CALL(Surface_Destruct, &self->canvas);

    char *name = self->pictures.name.text;
    if (name != NULL) {
        uint8_t *users = (uint8_t *)name - 1;
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    ImageList *list = &self->pictures.list;
    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    OwnedPtr *start = (OwnedPtr *)list->images.first;
    OwnedPtr *last = (OwnedPtr *)list->images.last;
    for (OwnedPtr *picture = start; picture != last; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    list->images.last = (uint8_t *)start;

    OwnedPtr *restart = (OwnedPtr *)list->images.first;
    for (OwnedPtr *picture = restart; picture != start; picture++)
        CALL(OwnedPtr_Delete, picture, 0);

    CALL(Mem_Free, list->images.first);
    list->images.first = NULL;
    list->images.last = NULL;
    list->images.end = NULL;

    CALL(AssetList_Destruct, (AssetList *)list);

    return CALL(ScreenObject_Destruct, self);
}

/* plays the sound on the first frame, then counts time up in steps of 0x10 until the effect is done */
GAME_FN(0x450590, THISCALL, uint32_t, ActivateEffect_Update, (ActivateEffect *self)) {
    if (self->effect.time == 0) {
        CALL(Sound_Play, 0x1000000d, 0);
    }
    self->effect.time += 0x10;
    self->effect.busy = self->effect.time <= 0x100;
    return (self->effect.time & 0xffffff00u) | self->effect.busy;
}

/* arithmetic shift right, written out on the unsigned value */
static int32_t Sar32(int32_t value, unsigned count)
{
    if (value < 0)
        return ~(~(uint32_t)value >> count);
    return (uint32_t)value >> count;
}

/* the picture the layout's picker chooses for the slot, loaded and marked as just used */
static uint32_t Picture_Pick(ImageList *list, uint32_t *slot)
{
    void *picker = list->ref.obj;
    VCALL(picker, 0, slot);
    uint32_t index = *slot;
    VCALL(list, 8, index, -1);
    FIELD(uint32_t *, list, 0x28)[index] = 0;
    return (uint32_t)((OwnedPtr *)list->images.first)[index].ptr;
}

/* draws the two card pictures with the activation canvas between them */
GAME_FN(0x4505d0, THISCALL, uint32_t, ActivateEffect_Draw, (ActivateEffect *self, uint32_t screen))
{
    int32_t height, width;
    uint32_t slot;
    VCALL(&self->canvas, SURFACE_GET_SIZE, &width, &height);

    int32_t scale = Math_Cosines[(self->effect.time - 0x80) & 0x1ff];
    int32_t alpha = (int32_t)(scale & 0xffffff00) < 0x10000 ? Sar32(scale, 8) : 0xff;

    ImageList *list = &self->pictures.list;
    slot = self->is_monster * 2 + 1;
    uint32_t picture = Picture_Pick(list, &slot);
    CALL(Sprite_DrawBlendedRotated, screen, picture, self->x, self->y, self->effect.time / 2, scale, scale, alpha);

    int32_t y = self->y - height / 2;
    int32_t x = self->x - width / 2;
    VCALL(screen, SURFACE_DRAW_FADED, &self->canvas, x, y, Sar32(scale, 9), 0, 0, 0);

    slot = self->is_monster * 2;
    picture = Picture_Pick(list, &slot);
    return CALL(Sprite_DrawBlendedRotated, screen, picture, self->x, self->y, self->effect.time, scale, scale, alpha);
}

/* makes an empty card picture list, or NULL if there was no room */
static Layout *make_card_list(void *allocator)
{
    Layout *list = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
    if (list) {
        CALL(ImageList_Construct, list);
        CALL(Vector_ConstructWithAlloc, &list->name, allocator);
        list->list.vtbl = ADDR(Layout_Vtable);
    }
    return list;
}

/* An activation effect with a given card's picture. */
GAME_FN(0x450730, THISCALL, uint32_t, ShowCardEffect_Construct, (uint8_t *self, uint32_t card))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    ShowCardEffect *effect = (ShowCardEffect *)self;
    uint32_t strbuf[4] = {0, 0, 0, 0};

    /* base-constructor descriptor and spilled self */
    FIELD(uint32_t, frame, 0x14) = (uint32_t)(uintptr_t)self;
    FIELD(uint16_t, frame, 0x12) = 0x8016;
    CALL(ActivateEffect_Construct, self, card, frame + 0x12);

    effect->art.vtbl = ADDR(CardArt_Vtable);

    /* the first user of the card pictures has both lists made and loaded */
    if (CardArt_Users++ == 0) {
        CardArt_FullList = make_card_list(frame + 0x2c);
        CardArt_MiniList = make_card_list(frame + 0x0f);

        /* first list: "Mege/card/list_card.txt" */
        CALL(String_Construct, strbuf, STR(0x5eb89c, "Mege/card/list_card.txt"), frame + 0x10);
        VCALL(CardArt_FullList, 0, strbuf[0], strbuf[1], strbuf[2], strbuf[3]);

        /* second list: "Mege/mini/list_card.txt" */
        CALL(String_Construct, strbuf, STR(0x5eb884, "Mege/mini/list_card.txt"), frame + 0x11);
        VCALL(CardArt_MiniList, 0, strbuf[0], strbuf[1], strbuf[2], strbuf[3]);

        /* the first picture of each list hands its size to two globals */
        Surface *picture = (Surface *)CALL(ImageList_Get, CardArt_FullList, 0);
        VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        picture = (Surface *)CALL(ImageList_Get, CardArt_MiniList, 0);
        VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    effect->activate.effect.vtbl = ADDR(ShowCardEffect_Vtable);
    effect->activate.x = GAME_VAR(uint32_t, 0x5db570);
    effect->activate.y = 0x12c;
    effect->activate.effect.layer = 0x110;
    effect->activate.effect.time = -128;
    effect->card = card;

    return (uint32_t)(uintptr_t)self;
}

/* the deleting destructor of a show-card effect */
GAME_FN(0x4508f0, THISCALL, uint32_t, ShowCardEffect_Delete, (uint32_t self, uint8_t flags)) {
    CALL(ShowCardEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* Destructor: gives back the card art, the canvas and the loaded effect pictures */
GAME_FN(0x450910, THISCALL, uint32_t, ShowCardEffect_Destruct, (ShowCardEffect *self)) {
    self->art.vtbl = ADDR(CardArt_Vtable);

    uint32_t count = CardArt_Users - 1;
    CardArt_Users = count;
    if (count == 0) {
        Layout *list = CardArt_FullList;
        if (list != NULL) {
            VCALL(list, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        list = CardArt_MiniList;
        if (list != NULL) {
            VCALL(list, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    CALL(Surface_Destruct, &self->activate.canvas);

    char *text = self->activate.pictures.name.text;
    if (text != NULL) {
        uint8_t shares = *(uint8_t *)(text - 1);
        if (shares == 0 || shares == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = shares - 1;
        }
    }
    self->activate.pictures.name.text = NULL;
    self->activate.pictures.name.length = 0;
    self->activate.pictures.name.room = 0;

    self->activate.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->activate.pictures.list, 0x7fffffff);

    Vector *images = &self->activate.pictures.list.images;
    uint8_t *first = images->first;
    CALL_THIS(AT_OwnVec_DestroyRange, images, first, images->last);
    images->last = first;
    for (uint8_t *it = images->first; it != first; it += 8) {
        CALL(OwnedPtr_Delete, (OwnedPtr *)it, 0);
    }
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, &self->activate.pictures.list);
    return CALL(ScreenObject_Destruct, self);
}

/* Plays the start sound once and advances the animation time by 0x10; busy while the time is at most 0x180 */
GAME_FN(0x450a90, THISCALL, uint32_t, ShowCardEffect_Update, (void *self)) {
    if (FIELD(int32_t, self, 0x10) == 0) {
        CALL(Sound_Play, 0x1000000d, 0);
    }
    int32_t time = FIELD(int32_t, self, 0x10) + 0x10;
    FIELD(int32_t, self, 0x10) = time;
    uint32_t busy = time <= 0x180;
    FIELD(uint8_t, self, 0x04) = (uint8_t)busy;
    return ((uint32_t)time & 0xffffff00u) | busy;
}

/* draws the card being shown, with its size and fade following the effect's time */
GAME_FN(0x450ad0, THISCALL, uint32_t, ShowCardEffect_Draw, (ShowCardEffect *self, uint32_t target))
{
    struct {
        uint8_t unused[0x10];
        uint32_t slot;          /* 0x10 */
        int32_t width;          /* 0x14 */
        int32_t height;         /* 0x18 */
        int32_t size[2];        /* 0x1c */
        uint32_t unused_24;
        uint32_t target_vtbl;   /* 0x28 */
    } *scratch = (void *)guest_frame();

    int32_t time = self->activate.effect.time;
    int32_t scale = time < 0 ? Math_Cosines[time & 0x1ff] >> 9 : 0x80;
    int32_t alpha = time < 0x100 ? scale + scale : Math_Cosines[(time - 0x100) & 0x1ff] >> 8;

    Layout *pictures = CardArt_FullList;
    scratch->slot = self->card;
    VCALL(pictures->list.ref.obj, 0, &scratch->slot);
    uint32_t index = scratch->slot;
    VCALL(pictures, 8, index, -1);
    FIELD(uint32_t *, pictures, 0x28)[index] = 0;
    void *image = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
    VCALL(image, SURFACE_GET_SIZE, &scratch->width, &scratch->height);

    scratch->size[0] = scratch->width * scale >> 8;
    scratch->size[1] = scratch->height * scale >> 8;

    pictures = CardArt_FullList;
    scratch->slot = self->card;
    VCALL(pictures->list.ref.obj, 0, &scratch->slot);
    index = scratch->slot;
    VCALL(pictures, 8, index, -1);
    FIELD(uint32_t *, pictures, 0x28)[index] = 0;

    int32_t x = self->activate.x - scratch->size[0] / 2;
    int32_t y = self->activate.y - scratch->size[1] / 2;
    uint32_t vtbl = FIELD(uint32_t, target, 0);
    image = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
    scratch->target_vtbl = vtbl;
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW_FADED), target, image, x, y, alpha, 0, scratch->size, 0);

    time = self->activate.effect.time;
    if (time >= 0 && time <= 0x100)
        return CALL(ActivateEffect_Draw, self, target);
    return time;
}
