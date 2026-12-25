/* Character cut-in at the start of a duel */
#include "../types/asset_list.h"
#include "../types/bust_up.h"
#include "../types/game.h"
#include "../pictures.h"

/* allocates a BustUpStart, constructs it and sets its vtable; returns NULL if allocation fails */
GAME_FN(0x415130, CDECLCALL, uint32_t *, BustUpStart_New, (void)) {
    BustUpStart *self = (BustUpStart *)CALL(Mem_Alloc, sizeof(BustUpStart));
    if (!self) {
        return NULL;
    }
    CALL(BustUpStart_Construct, self);
    self->vtbl = ADDR(BustUpStart_Vtable);
    return (uint32_t *)self;
}

GAME_DELETE(0x415190, BustUpStart_Delete, BustUpStart_Destruct)

static void Name_Release(String *s)
{
    if (s->text) {
        uint8_t *users = (uint8_t *)s->text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(s);
}

static void Layout_Free(Layout *layout)
{
    Name_Release(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &layout->list, 0x7fffffff);

    Vector *images = &layout->list.images;
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    for (OwnedPtr *image = first; image != last; image++)
        CALL(OwnVec_DestroyElement, image);
    images->last = (uint8_t *)first;
    for (OwnedPtr *image = (OwnedPtr *)images->first; image != first; image++)
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &layout->list);
}

/* destructor: frees the pictures, then the base class */
GAME_FN(0x4151b0, THISCALL, uint32_t, BustUpStart_Destruct, (BustUpStart *self)) {
    Layout_Free(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* constructor: builds the screen object, loads "Mege/y/" + "bust_up/start.txt" through the layout vtable,
 * picks a random start variant 0..2, and flags the duel transition screen if one is waiting */
GAME_FN(0x4152d0, THISCALL, uint32_t, BustUpStart_Construct, (BustUpStart *self)) {
    uint8_t pad[2] = {0, 0};
    uint32_t file[4];   /* String buffers, passed around as words */
    uint32_t dir[4];
    uint32_t path[4];   /* dir + file, handed to the loader as four words */
    Layout *layout = &self->pictures;

    CALL(ScreenObject_Construct, self, 2);
    self->time = 0;
    CALL(ImageList_ConstructBase, layout);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = pad[0];
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);
    self->vtbl = ADDR(BustUpStart_BaseVtable);

    uint32_t fileStr = CALL(String_Construct, file, STR(0x5eb814, "bust_up/start.txt"), &pad[0]);
    uint32_t dirStr = CALL(String_Construct, dir, STR(0x5eb5e0, "Mege/y/"), &pad[1]);
    CALL(String_Concat, path, dirStr, fileStr);
    VCALL(layout, 0, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, dir, 1);
    CALL(String_Tidy, file, 1);

    for (uint32_t i = 0, count = VCALL(layout, 36); (int32_t)i < (int32_t)count; i++, count = VCALL(layout, 36)) {
        VCALL(layout, 8, i, 0xffffffff);
    }

    self->variant = CALL(Random_Next, ADDR(Rand_Twister)) % 3;

    if (DuelTransition_Instance != 0 && FIELD(uint8_t, DuelTransition_Instance, 4) == 0) {
        FIELD(uint8_t, DuelTransition_Instance, 5) = 1;
        FIELD(uint32_t, DuelTransition_Instance, 8) = 3;
        FIELD(uint32_t, DuelTransition_Instance, 0x10) = 0x20;
    }
    return (uint32_t)self;
}

GAME_DELETE(0x415440, BustUpStart_DeleteBase, BustUpStart_DestructBase)

static void DestructBase_Layout_Free(Layout *layout)
{
    Name_Release(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &layout->list, 0x7fffffff);

    Vector *images = &layout->list.images;
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    for (OwnedPtr *image = first; image != last; image++)
        CALL(OwnedPtr_Delete, image, 0);
    images->last = (uint8_t *)first;
    for (OwnedPtr *image = (OwnedPtr *)images->first; image != first; image++)
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &layout->list);
}

/* destructor of the base: frees the pictures, then the base class */
GAME_FN(0x415460, THISCALL, uint32_t, BustUpStart_DestructBase, (BustUpStart *self)) {
    DestructBase_Layout_Free(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* an entry of a picture list's name table: the file name and the number the layout gives it */
typedef struct PictureName {
    char *file_name;
    int32_t value;
} PictureName;

/* what the update keeps on the stack */
typedef struct StartScratch {
    uint32_t unused[4];
    int32_t millis;         /* also the screen's vtable, and the slot at time 0 */
    int32_t slot;
    int32_t key;
} StartScratch;

static int32_t picture_value(ImageList *list, int32_t index)
{
    return ((PictureName *)(uintptr_t)list->names)[index].value;
}

/* has the list's reader turn the slot into a picture number, loads that picture and marks it as just used */
static void claim_picture(ImageList *list, void *reader, int32_t *slot)
{
    VCALL(reader, 0, slot);
    VCALL(list, 8, *slot, -1);
    FIELD(uint32_t *, list, 0x28)[*slot] = 0;
}

static void *picture_image(ImageList *list, int32_t slot)
{
    return ((OwnedPtr *)(uintptr_t)list->images.first)[slot].ptr;
}

/* draws the picture of scratch->slot at the place its number in the layout gives, as x.yyy */
static void show_picture(ImageList *list, void *reader, Surface *screen, StartScratch *scratch, int32_t at)
{
    scratch->millis = at;
    claim_picture(list, reader, &scratch->slot);
    scratch->millis = screen->vtbl;
    void *image = picture_image(list, scratch->slot);
    VCALL(screen, 0x4c, image, at / 1000, at % 1000, 0, 0, 0);
}

/* runs the start cut-in: makes the stage's layer surface once, then shows the layout's pictures as the time goes by */
GAME_FN(0x415580, THISCALL, uint32_t, BustUpStart_Update, (BustUpStart *self)) {
    StartScratch *scratch = (StartScratch *)(uintptr_t)guest_frame();
    ImageList *pictures = &self->pictures.list;
    Game *game = Game_Instance;
    Surface *screen = (Surface *)(uintptr_t)whole_screen((uint8_t *)&game->stage.layers[2]);

    if (self->time == 0) {
        void *reader = pictures->ref.obj;
        scratch->millis = 0;
        claim_picture(pictures, reader, &scratch->millis);
        VCALL(screen, SURFACE_DRAW, picture_image(pictures, scratch->millis), 0, 0, 0, 0, 0);
    }

    if (self->time == 0x80) {
        int32_t at = picture_value(pictures, 1);
        void *reader = pictures->ref.obj;
        scratch->slot = 1;
        show_picture(pictures, reader, screen, scratch, at);
        VCALL(pictures, 0xc, 1);

        at = picture_value(pictures, 2);
        reader = pictures->ref.obj;
        scratch->slot = 2;
        show_picture(pictures, reader, screen, scratch, at);
        VCALL(pictures, 0xc, 2);

        int32_t key = self->variant + 7;
        PictureName *names = (PictureName *)(uintptr_t)pictures->names;
        scratch->key = key;
        scratch->slot = key;
        at = names[key].value;
        show_picture(pictures, pictures->ref.obj, screen, scratch, at);
        VCALL(pictures, 0xc, scratch->key);
        CALL(Sound_Play, self->variant + 0x10000025, 0);
    }

    if (self->time < 0x10000 && self->time > 0x180) {
        uint32_t finished = CALL(Audio_IsFinished, self->variant + 0x10000025);
        if ((uint8_t)finished) {
            self->time = 0x10000;
            return finished;
        }
    }

    return self->time += 4;
}

/* Draws the start cut-in: the second picture slides in, a third or fourth is laid on it, and after a long
 * while it ends itself. */
GAME_FN(0x415840, THISCALL, void, BustUpStart_Draw, (BustUpStart *self, uint32_t target))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *game = (uint8_t *)Game_Instance;

    FIELD(uint32_t, frame, 0x1c) = (uint32_t)self;

    if (FIELD(uint32_t, game, 0x3b4) == 0) {
        uint32_t surface = CALL(Surface_MakeNew);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, game, 0x3b0), 4), game + 0x3b0);
        if (surface != 0) {
            FIELD(uint32_t, game, 0x3b4) = surface;
            FIELD(uint8_t *, game, 0x3bc) = game + 0x3b0;
            FIELD(uint8_t *, game, 0x3b8) = game + 0x3b0;
        }
        VCALL(FIELD(uint32_t, game, 0x3b4), SURFACE_CREATE_CLEARED, 800, 600, 0);
        FIELD(uint8_t, FIELD(uint32_t, game, 0x3b4), 0x7a) = 1;
    }
    VCALL(target, SURFACE_DRAW, FIELD(uint32_t, game, 0x3b4), 0, 0, 0, 0, 0);
    PICTURE_SIZE(CALL(ImageList_Get, &self->pictures, 2), frame + 0x18, frame + 0x20);

    /* a layout entry's number holds its position, x * 1000 + y */
    int32_t anchor = ((AssetEntry *)self->pictures.list.names)[2].priority;
    int32_t slide = self->time - 0x40;
    if (slide > 0x20) slide = 0x20;
    FIELD(int32_t, frame, 0x28) = anchor;
    int32_t width = FIELD(int32_t, frame, 0x18);
    int32_t moved = slide * width;
    /* moved >> 5, written out the way it was compiled */
    int32_t step = (int32_t)(((uint32_t)moved >> 5) | (moved < 0 ? 0xf8000000 : 0));
    int32_t left = anchor / 1000 + step - width;
    FIELD(int32_t, frame, 0x14) = anchor % 1000;

    if (self->time <= 0x80) {
        void *helper = self->pictures.list.ref.obj;
        FIELD(uint32_t, frame, 0x28) = 2;
        VCALL(helper, 0, frame + 0x28);
        VCALL(&self->pictures, ASSETLIST_USE, FIELD(uint32_t, frame, 0x28), 0xffffffffu);
        FIELD(uint32_t *, self, 0x40)[FIELD(uint32_t, frame, 0x28)] = 0;
        uint32_t y = FIELD(uint32_t, frame, 0x14);
        uint8_t *pictures = self->pictures.list.images.first;
        uint32_t shown = FIELD(uint32_t, pictures, FIELD(uint32_t, frame, 0x28) * 8 + 4);
        DRAW_PICTURE(target, shown, left, y, 0);
    }

    if (self->time >= 0x80) {
        uint32_t index = (self->time != 0x80) + 3;
        int32_t spot = FIELD(int32_t, self->pictures.list.names, index * 8 + 4);
        FIELD(int32_t, frame, 0x28) = spot;
        if (spot != 0) {
            void *helper = self->pictures.list.ref.obj;
            FIELD(uint32_t, frame, 0x10) = index;
            VCALL(helper, 0, frame + 0x10);
            VCALL(&self->pictures, ASSETLIST_USE, FIELD(uint32_t, frame, 0x10), 0xffffffffu);
            FIELD(uint32_t *, self, 0x40)[FIELD(uint32_t, frame, 0x10)] = 0;
            spot = FIELD(int32_t, frame, 0x28);
            uint32_t y = spot % 1000 + FIELD(uint32_t, frame, 0x14);
            uint8_t *pictures = self->pictures.list.images.first;
            uint32_t x = spot / 1000 + left;
            uint32_t shown = FIELD(uint32_t, pictures, FIELD(uint32_t, frame, 0x10) * 8 + 4);
            DRAW_PICTURE(target, shown, x, y, 0);
        }
    }

    int32_t time = self->time;
    /* time / 8, rounding toward zero */
    uint32_t blink = ((uint32_t)(time + (time < 0 ? 7 : 0)) >> 3) & 3;
    if (blink != 0 && time < 0x10000) {
        uint32_t index = BustUpStart_FrameTable[blink];
        uint32_t names = self->pictures.list.names;
        FIELD(uint32_t, frame, 0x10) = index;
        int32_t spot = FIELD(int32_t, names, index * 8 + 4);
        void *helper = self->pictures.list.ref.obj;
        FIELD(int32_t, frame, 0x28) = spot;
        VCALL(helper, 0, frame + 0x10);
        VCALL(&self->pictures, ASSETLIST_USE, FIELD(uint32_t, frame, 0x10), 0xffffffffu);
        FIELD(uint32_t *, self, 0x40)[FIELD(uint32_t, frame, 0x10)] = 0;

        uint32_t y = spot % 1000 + FIELD(uint32_t, frame, 0x14);
        uint32_t vtbl = FIELD(uint32_t, target, 0);
        uint32_t x = FIELD(int32_t, frame, 0x28) / 1000 + left;
        FIELD(uint32_t, frame, 0x28) = vtbl;
        uint8_t *pictures = self->pictures.list.images.first;
        uint32_t shown = FIELD(uint32_t, pictures, FIELD(uint32_t, frame, 0x10) * 8 + 4);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, frame, 0x28), 8), target, shown, x, y, 0, 0, 0);
    }

    if (self->time >= 0x10100) {
        self->active = 0;
        if (DuelTransition_Instance != 0) FIELD(uint8_t, DuelTransition_Instance, 5) = 0;
    }
}
