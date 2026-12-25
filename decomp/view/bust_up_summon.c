/* Character cut-in when a monster is summoned */
#include "../types/bust_up.h"
#include "../types/game.h"

GAME_EMPTY_INIT(0x4149f0, BustUpSummon_StaticInit)

/* constructor for a bust-up summon object; loads its layout and registers with global DuelTransition_Instance */
GAME_FN(0x414a20, THISCALL, uint32_t, BustUpSummon_Construct, (BustUpSummon *self, uint32_t mode)) {
    CALL(ScreenObject_Construct, self, 2);

    Layout *pictures = &self->pictures;
    self->time = 0;

    CALL(ImageList_ConstructBase, &pictures->list);
    CALL(Vector_Construct, &pictures->list.images);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;

    pictures->name.alloc = (uint8_t)mode;
    CALL(String_Tidy, &pictures->name, 0);

    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->vtbl = ADDR(BustUpSummon_Vtable);

    const char *file = (mode == 0) ? (const char *)STR(0x5eb7ec, "bust_up/summon.txt") : (const char *)STR(0x5eb800, "bust_up/summon2.txt");

    /* the allocator byte in front of each string, left over from the caller's frame */
    uint8_t alloc_path = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc_prefix = ORIG_STACK(uint8_t, 0x13);

    String path_str;
    String prefix_str;
    uint32_t full[4];
    uint8_t *path = (uint8_t *)CALL(String_Construct, &path_str, file, &alloc_path);
    uint8_t *prefix = (uint8_t *)CALL(String_Construct, &prefix_str, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc_prefix);
    CALL(String_Concat, full, prefix, path);

    uint32_t vtbl = pictures->list.vtbl;
    CALL_THIS(((uint32_t *)vtbl)[0], pictures, full[0], full[1], full[2], full[3]);

    CALL(String_Tidy, &prefix_str, 1);
    CALL(String_Tidy, &path_str, 1);

    int32_t i = 0;
    vtbl = pictures->list.vtbl;
    int32_t count = (int32_t)CALL_THIS(((uint32_t *)vtbl)[9], pictures);
    while (i < count) {
        vtbl = pictures->list.vtbl;
        CALL_THIS(((uint32_t *)vtbl)[2], pictures, i, -1);
        vtbl = pictures->list.vtbl;
        i++;
        count = (int32_t)CALL_THIS(((uint32_t *)vtbl)[9], pictures);
    }

    self->mode = mode;

    uint8_t *transition = (uint8_t *)DuelTransition_Instance;
    if (transition != 0) {
        if (FIELD(uint8_t, transition, 4) == 0) {
            FIELD(uint8_t, transition, 5) = 1;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 8) = 6;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x10) = 0x20;
            transition = (uint8_t *)DuelTransition_Instance;
        }
        if (transition != 0) {
            FIELD(uint32_t, transition, 0x28) = (uint32_t)pictures;
        }
    }

    CALL(Audio_FadeOutMusic, 0);
    CALL(Sound_Play, 0x2000000b, 0);

    return (uint32_t)self;
}

GAME_DELETE(0x414bb0, BustUpSummon_Delete, BustUpSummon_Destruct)

/* frees the summon cut-in's name string and releases its image list */
GAME_FN(0x414bd0, THISCALL, uint32_t, BustUpSummon_Destruct, (BustUpSummon *self)) {
    ImageList *list = &self->pictures.list;

    char *text = self->pictures.name.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t users_count = *users;
        if (users_count == 0 || users_count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(users_count - 1);
        }
    }
    self->pictures.name.text = 0;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    uint8_t *first = list->images.first;
    uint8_t *last = list->images.last;
    uint8_t *image = first;
    while (image != last) {
        CALL(OwnedPtr_Delete, image, 0);
        image += 8;
    }
    list->images.last = first;

    image = list->images.first;
    while (image != first) {
        CALL(OwnedPtr_Delete, image, 0);
        image += 8;
    }

    CALL(Mem_Free, list->images.first);
    list->images.first = 0;
    list->images.last = 0;
    list->images.end = 0;

    CALL(AssetList_Destruct, list);
    return CALL(ScreenObject_Destruct, self);
}

/* Plays the summon sounds on their frames and makes the shared 800x600 stage surface on first use */
GAME_FN(0x414cf0, THISCALL, uint32_t, BustUpSummon_Update, (BustUpSummon *self)) {
    if (self->time == 0) {
        CALL(Sound_Play, 0x1000000b, 0);
    }
    self->time += 4;

    SharedRef *slot = &FIELD(SharedRef, Game_Instance, 0x3b0);
    if (slot->obj == NULL) {
        Surface *surface = (Surface *)(uintptr_t)CALL(Surface_MakeNew);
        CALL_THIS(*(uint32_t *)(uintptr_t)(slot->vtbl + 4), slot);
        if (surface != NULL) {
            slot->obj = surface;
            slot->prev = slot;
            slot->next = slot;
        }
        surface = (Surface *)(uintptr_t)slot->obj;
        VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
        surface = (Surface *)(uintptr_t)slot->obj;
        surface->keep_pixels = 1;
    }

    uint32_t handle = 0x1000002d + (self->mode != 0 ? 0x37 : 0);
    if (self->time == 96) {
        CALL(Sound_Play, handle, 0);
    }
    int32_t time = self->time;
    if (time > 352 && time < 65536) {
        uint32_t finished = CALL(Audio_IsFinished, handle);
        if ((uint8_t)finished != 0) {
            self->time = 65536;
        }
        return finished;
    }
    return time;
}

/* an entry of a picture list's name table: the file name and the number the layout gives it */
typedef struct PictureName {
    char *file_name;
    int32_t value;
} PictureName;

/* what the drawing keeps on the stack */
typedef struct SummonScratch {
    uint32_t unused_00;
    int32_t offset;         /* also the backdrop's height */
    int32_t x;              /* also the backdrop's width */
    int32_t y;
    uint32_t unused_10;
    int32_t slot;
} SummonScratch;

static int32_t picture_value(ImageList *list, int32_t index)
{
    return ((PictureName *)(uintptr_t)list->names)[index].value;
}

/* has the list's reader turn the slot into a picture number, loads that picture and marks it as just used */
static int32_t claim_picture(ImageList *list, void *reader, int32_t *slot)
{
    VCALL(reader, 0, slot);
    int32_t index = *slot;
    VCALL(list, 8, index, -1);
    FIELD(uint32_t *, list, 0x28)[index] = 0;
    return index;
}

static void *picture_image(ImageList *list, int32_t slot)
{
    return ((OwnedPtr *)(uintptr_t)list->images.first)[slot].ptr;
}

static uint32_t vtable_slot(uint32_t vtable, uint32_t slot)
{
    return FIELD(uint32_t, (void *)(uintptr_t)vtable, slot);
}

/* Draws the summon cut-in over the stage's third layer. */
GAME_FN(0x414dc0, THISCALL, void, BustUpSummon_Draw, (BustUpSummon *self, Surface *draw)) {
    if (self->time == 4) return;

    SummonScratch *scratch = (SummonScratch *)(uintptr_t)guest_frame();
    ImageList *pictures = &self->pictures.list;
    Game *game = Game_Instance;

    SharedRef *layer = &game->stage.layers[2];
    if (!layer->obj) {
        uint32_t made = CALL(Surface_MakeNew);
        VCALL(layer, 4);
        if (made) {
            layer->obj = (void *)(uintptr_t)made;
            layer->prev = layer;
            layer->next = layer;
        }
        Surface *surface = (Surface *)layer->obj;
        VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
        surface->keep_pixels = 1;
    }
    VCALL(draw, SURFACE_DRAW, layer->obj, 0, 0, 0, 0, 0);

    if (self->time >= 0x20) {
        int32_t at = picture_value(pictures, 2);
        uint32_t vtable = draw->vtbl;
        scratch->x = at / 1000;
        scratch->slot = vtable;
        scratch->y = at % 1000;
        void *image = (void *)(uintptr_t)CALL(ImageList_Get, pictures, 2);
        CALL_THIS(vtable_slot(scratch->slot, 0x4c), draw, image, at / 1000, at % 1000, 0, 0, 0);

        uint32_t which = self->time != 0x40 ? 4 : 3;
        int32_t offset = picture_value(pictures, which);
        scratch->offset = offset;
        if (offset != 0) {
            scratch->slot = which;
            int32_t y = offset % 1000 + scratch->y;
            int32_t x = offset / 1000 + scratch->x;
            vtable = draw->vtbl;
            image = (void *)(uintptr_t)CALL(ImageList_Get, pictures, scratch->slot);
            CALL_THIS(vtable_slot(vtable, 0x4c), draw, image, x, y, 0, 0, 0);
        }

        uint32_t frame = (uint32_t)(self->time + (self->time < 0 ? 7 : 0)) >> 3 & 3;
        if (frame != 0 && self->time < 0x10000) {
            scratch->slot = BustUpSummon_FrameTable[frame];
            int32_t target = picture_value(pictures, scratch->slot);
            scratch->offset = target;
            claim_picture(pictures, pictures->ref.obj, &scratch->slot);
            int32_t y = target % 1000 + scratch->y;
            scratch->offset = draw->vtbl;
            int32_t x = target / 1000 + scratch->x;
            image = picture_image(pictures, scratch->slot);
            CALL_THIS(vtable_slot(scratch->offset, 0x4c), draw, image, x, y, 0, 0, 0);
        }

        if (self->time < 0x60) {
            uint32_t angle = (self->time * 2 - 0x40) & 0x1ff;
            scratch->slot = 1;
            int32_t place = picture_value(pictures, 1);
            void *reader = pictures->ref.obj;
            int32_t wave = Math_Cosines[angle];
            uint32_t fade = (uint32_t)wave >> 8 | (wave < 0 ? 0xff000000 : 0);
            scratch->offset = place;
            claim_picture(pictures, reader, &scratch->slot);
            scratch->offset = draw->vtbl;
            image = picture_image(pictures, scratch->slot);
            CALL_THIS(vtable_slot(scratch->offset, SURFACE_DRAW_FADED), draw, image, place / 1000, place % 1000,
                      fade, 0, 0, 0);
        }
    }

    if (self->time >= 0x100) {
        int32_t height = self->time * 4 - 0x400;
        scratch->slot = 7;
        int32_t backdrop = claim_picture(pictures, pictures->ref.obj, &scratch->slot);
        VCALL(picture_image(pictures, backdrop), SURFACE_GET_SIZE, &scratch->x, &scratch->offset);
        scratch->slot = 7;
        claim_picture(pictures, pictures->ref.obj, &scratch->slot);
        int32_t y = 0x250 - scratch->offset;
        int32_t x = 0x190 - scratch->x / 2;
        CALL(Status_DrawGradientSpan, draw, picture_image(pictures, scratch->slot), x, y, height);
    }

    if (self->time >= 0x10060) {
        self->active = 0;
        if (DuelTransition_Instance != 0) FIELD(uint8_t, (void *)(uintptr_t)DuelTransition_Instance, 5) = 0;
        CALL(DuelField_UpdateMusic);
    }
}
