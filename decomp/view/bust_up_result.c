/* Character cut-in after winning, losing or drawing */
#include "../types/bust_up.h"
#include "../types/game.h"
#include "../pictures.h"

/* allocates a result screen object, constructs it and sets its vtable; returns NULL if allocation fails */
GAME_FN(0x415af0, CDECLCALL, uint32_t, BustUpResult_New, (void)) {
    uint32_t self = CALL(Mem_Alloc, sizeof(BustUpResult));
    if (self == 0) {
        return 0;
    }
    CALL(BustUpResult_Construct, self);
    FIELD(uint32_t, self, 0) = ADDR(BustUpResult_Vtable);
    return self;
}

GAME_DELETE(0x415b50, BustUpResult_Delete, BustUpResult_Destruct)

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
GAME_FN(0x415b70, THISCALL, uint32_t, BustUpResult_Destruct, (BustUpResult *self)) {
    Layout_Free(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* constructor for the duel result (bust-up) screen: loads the win/lose/draw bust-up script and seeds a random value */
GAME_FN(0x415c90, THISCALL, BustUpResult *, BustUpResult_Construct, (BustUpResult *self)) {
    /* empty std::allocator objects the strings are constructed with */
    uint8_t alloc_a = 0;
    uint8_t alloc_b = 0;
    uint8_t alloc_c = 0;
    Layout *pictures = &self->pictures;

    CALL(ScreenObject_Construct, self, 2);
    self->time = 0;
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_a = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_c = 0;
    CALL(Vector_ConstructWithAlloc, &pictures->name, &alloc_a);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->vtbl = ADDR(BustUpResult_BaseVtable);

    uint32_t match_result = CALL(Match_GetResult);
    const char *file_name;
    uint8_t *file_alloc;
    uint8_t *folder_alloc;
    uint32_t sound;
    if (match_result == 2) {
        file_name = (const char *)STR(0x5eb828, "bust_up/lose.txt");
        file_alloc = &alloc_c;
        folder_alloc = &alloc_b;
        sound = 0x10000059;
    } else if (match_result == 3) {
        file_name = (const char *)STR(0x5eb83c, "bust_up/draw.txt");
        file_alloc = &alloc_c;
        folder_alloc = &alloc_b;
        sound = 0x1000005c;
    } else {
        file_name = (const char *)STR(0x5eb850, "bust_up/win.txt");
        file_alloc = &alloc_b;
        folder_alloc = &alloc_c;
        sound = 0x1000005d;
    }

    String file;
    String folder;
    uint32_t combined[4];
    uint32_t file_str = CALL(String_Construct, &file, file_name, file_alloc);
    uint32_t folder_str = CALL(String_Construct, &folder, (const char *)STR(0x5eb5e0, "Mege/y/"), folder_alloc);
    CALL(String_Concat, combined, folder_str, file_str);
    VCALL(pictures, 0, combined[0], combined[1], combined[2], combined[3]);
    CALL(String_Tidy, &folder, 1);
    CALL(String_Tidy, &file, 1);
    self->sound = sound;

    for (uint32_t index = 0; (int32_t)index < (int32_t)VCALL(pictures, 0x24); index++)
        VCALL(pictures, 0x08, index, 0xffffffff);

    uint32_t rem = (uint32_t)(FIELD(int32_t, (uint32_t *)pictures->list.names, 4) % 1000);
    if (rem == 0) {
        self->random_offset = 0;
    } else {
        self->random_offset = CALL(Random_Next, ADDR(Rand_Twister)) % rem;
    }

    if (DuelTransition_Instance != 0 && FIELD(uint8_t, DuelTransition_Instance, 4) == 0) {
        FIELD(uint8_t, DuelTransition_Instance, 5) = 1;
        FIELD(uint32_t, DuelTransition_Instance, 8) = 3;
        FIELD(uint32_t, DuelTransition_Instance, 0x10) = 0x20;
    }
    return self;
}

GAME_DELETE(0x415f10, BustUpResult_DeleteBase, BustUpResult_DestructBase)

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
GAME_FN(0x415f30, THISCALL, uint32_t, BustUpResult_DestructBase, (BustUpResult *self)) {
    DestructBase_Layout_Free(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* an entry of a picture list's name table: the file name and the number the layout gives it */
typedef struct PictureName {
    char *file_name;
    int32_t value;
} PictureName;

/* value / 1000 the way the compiler wrote it, as a multiply */
static int32_t thousands(int32_t value)
{
    uint32_t high = (uint32_t)((uint64_t)((int64_t)value * 0x10624dd3) >> 32);
    uint32_t shifted = high >> 6 | (high & 0x80000000 ? 0xfc000000 : 0);
    return shifted + (shifted >> 31);
}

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

/* advances the result cut-in and finishes once its sound has stopped */
GAME_FN(0x416050, THISCALL, uint32_t, BustUpResult_Update, (BustUpResult *self)) {
    Game *game = Game_Instance;
    int32_t *slot = (int32_t *)((uint8_t *)guest_frame() + 0x10);
    int32_t *value = (int32_t *)((uint8_t *)guest_frame() + 0x14);      /* a picture's number, then the screen's vtable */
    ImageList *pictures = &self->pictures.list;
    Surface *screen = (Surface *)(uintptr_t)whole_screen((uint8_t *)&game->stage.layers[2]);

    if (self->time == 0) {
        *slot = 0;
        claim_picture(pictures, pictures->ref.obj, slot);
        VCALL(screen, SURFACE_DRAW, picture_image(pictures, *slot), 0, 0, 0, 0, 0);
        VCALL(pictures, 0xc, 0);
    }

    if (self->time == 0x60) {
        int32_t at = picture_value(pictures, 1);
        *slot = 1;
        *value = at;
        claim_picture(pictures, pictures->ref.obj, slot);
        int32_t y = at % 1000;
        uint32_t vtable = screen->vtbl;
        int32_t x = thousands(*value);
        *value = vtable;
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x4c), screen, picture_image(pictures, *slot),
                  x, y, 0, 0, 0);

        int32_t which = self->random_offset + 8;
        *slot = which;
        at = picture_value(pictures, which);
        void *reader = pictures->ref.obj;
        *value = at;
        claim_picture(pictures, reader, slot);
        y = at % 1000;
        vtable = screen->vtbl;
        x = thousands(*value);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtable, 8), screen, picture_image(pictures, *slot),
                  x, y, 0, 0, 0);
        CALL(Sound_Play, self->sound + self->random_offset, 0);
    }

    if (self->time > 0x1e0 && self->time < 0x10000) {
        uint32_t finished = CALL(Audio_IsFinished, self->random_offset + self->sound);
        if ((uint8_t)finished) self->time = 0x10000;
    }

    return self->time += 4;
}

/* draws the start of a duel: the character slides in over the picture of the table, then the lamp above and the name in a corner */
/* the layout's position of picture i: 1000 times how far across, plus how far down (the second word of its entry) */
#define OFFSET(i) ((const int *)self->pictures.list.names)[(i) * 2 + 1]

GAME_FN(0x416260, THISCALL, void, BustUpResult_Draw, (BustUpResult *self, uint32_t dst))
{
    uint32_t table = whole_screen(GAME_VAR(uint8_t *, ADDR(Game_Instance)) + 0x38c + 0x24);
    ImageList *list = &self->pictures.list;
    int time = self->time, i, w, h;

    DRAW_PART(dst, table, 0, 0, 0, 0);
    if (self->time >= 0x40) {
        int to = OFFSET(3), x, y = to % 1000;
        PICTURE_SIZE(CALL(ImageList_Get, list, 3), &w, &h);
        time = self->time - 0x40;
        if (time > 32) time = 32;
        if (OFFSET(0) / 1000 & 1) x = to / 1000 - (time * w >> 5) + w;
        else x = to / 1000 + (time * w >> 5) - w;
        i = 3;
        uint32_t pic = picture(list, &i);
        CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x, y, 0, 0, 0);

        int phase = self->time / 8;
        if (self->time >= 0x60 && phase & 3) {
            const int *lamps = (const int *)BustUpResult_LampOrder;
            int at;
            if (phase / 4 % 8 == 0 && (at = OFFSET(lamps[phase & 3] + 4))) {
                i = lamps[phase & 3] + 4;
                pic = picture(list, &i);
                DRAW_PART(dst, pic, at / 1000 + x, at % 1000 + y, 0, 0);
            }
            if (self->time < 0x10000 && (at = OFFSET(lamps[phase & 3] + 6))) {
                i = lamps[phase & 3] + 6;
                pic = picture(list, &i);
                DRAW_PART(dst, pic, at / 1000 + x, at % 1000 + y, 0, 0);
            }
        }
    }

    if (self->time > 0x60) {
        int x, y;
        i = 2;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        switch (OFFSET(2)) {   /* the corner */
        case 1: x = 0; y = 0; break;
        case 2: x = 800 - w; y = 0; break;
        case 3: x = 0; y = 600 - h; break;
        case 4: x = 800 - w; y = 600 - h; break;
        default: x = y = i;
        }
        time = self->time - 0x60;
        if (time > 0x40) time = 0x40;
        int hidden = w - ((int)((uint32_t)EASE(time * 2 - 0x80) * w) >> 16);
        x += w / 2 + x < 400 ? -hidden : hidden;
        i = 2;
        uint32_t pic = picture(list, &i);
        CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x, y, 0, 0, 0);
    }

    if (self->time >= 0x10080) {
        self->active = 0;
        uint32_t next = DuelTransition_Instance;
        if (next) FIELD(uint8_t, next, 5) = 0;
    }
}
