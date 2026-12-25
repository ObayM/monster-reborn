#include "../types/bust_up.h"
#include "../types/game.h"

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
