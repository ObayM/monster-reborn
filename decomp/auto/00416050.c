#include "../types/bust_up.h"
#include "../types/game.h"
#include "../pictures.h"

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
