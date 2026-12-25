#include "../types/affect_marks.h"

typedef struct StripRect {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
} StripRect;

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

/* scrolls the layout's tile picture through the strip, wrapping around its bottom edge, then mixes the strip into
 * another picture */
GAME_FN(0x40e040, THISCALL, uint32_t, AffectMarks_DrawStrips, (AffectMarks *self, int32_t target)) {
    int32_t strip_width, strip_height, tile_width, tile_height, slot;
    StripRect source, wrapped;
    ImageList *pictures = &self->layout.list;

    VCALL(&self->strip, SURFACE_GET_SIZE, &strip_width, &strip_height);
    void *reader = pictures->ref.obj;
    slot = 0;
    claim_picture(pictures, reader, &slot);
    VCALL(picture_image(pictures, slot), SURFACE_GET_SIZE, &tile_width, &tile_height);

    int32_t offset = (int32_t)self->phase / 8;
    int32_t divisor = tile_height;
    source.left = 0;
    int32_t top = offset % divisor;
    source.right = strip_width;
    source.top = top;
    int32_t bottom = (offset + strip_height) % divisor;
    source.bottom = bottom;

    if (bottom < top) {
        reader = pictures->ref.obj;
        wrapped.right = strip_width;
        wrapped.left = 0;
        wrapped.top = 0;
        wrapped.bottom = bottom;
        slot = 0;
        claim_picture(pictures, reader, &slot);
        int32_t first_rows = tile_height - source.top;
        CALL(Surface_BlitConvert, &self->strip, picture_image(pictures, slot), 0, first_rows, &wrapped, 0, 0);
        source.bottom = tile_height;
    }

    reader = pictures->ref.obj;
    slot = 0;
    claim_picture(pictures, reader, &slot);
    CALL(Surface_BlitConvert, &self->strip, picture_image(pictures, slot), 0, 0, &source, 0, 0);

    int32_t into = target;
    VCALL(pictures->ref.obj, 0, &into);
    int32_t index = into;
    VCALL(pictures, 8, index, -1);
    FIELD(uint32_t *, pictures, 0x28)[index] = 0;
    return VCALL(&self->strip, 0x94, picture_image(pictures, index), 0, 0xff, 0, 0xff, 0);
}
