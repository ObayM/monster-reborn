#include "../types/bust_up.h"
#include "../types/game.h"
#include "../pictures.h"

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
