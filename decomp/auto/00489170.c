#include "../types/asset_list.h"
#include "../types/screen.h"

/* asks the layout's loader for the picture *index names and notes that it was just used */
static void Title_LoadPicture(Layout *layout, int32_t *index) {
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
}

static Surface *Title_Image(Layout *layout, int32_t index) {
    return ((OwnedPtr *)layout->list.images.first)[index].ptr;
}

/* Draws the menu while it comes in, phase 0 to 0x100: two heading strips slide past each other, then the third
 * picture fades in */
GAME_FN(0x489170, THISCALL, void, TitleScreen_DrawMenuSlide, (TitleScreen *self, Surface *target, int32_t phase)) {
    Layout *pictures = &self->pictures;
    uint32_t vtbl = target->vtbl; /* read before the picture is loaded */

    uint32_t back = CALL(ImageList_Get, pictures, 5);
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), target, back, 0, 0, 0, 0, 0);

    if (phase >= 0x80) {
        int32_t position = ((AssetList *)pictures)->entries[6].priority;
        int32_t alpha = phase * 4 - 0x200;
        if (alpha > 0x100)
            alpha = 0x100;

        int32_t index = 6;
        Title_LoadPicture(pictures, &index);
        VCALL(target, SURFACE_DRAW_FADED, Title_Image(pictures, index), position / 1000, position % 1000, alpha,
              0, 0, 0);

        if (self->state == 1 && self->time == 0xc0)
            self->time = 0x100;
        return;
    }

    int32_t in_weight = phase * 2;
    int32_t out_weight = (0x80 - phase) * 2;
    /* each strip is three pictures: a canvas, the text and its alpha */
    for (int32_t row = 22, name = 0xa8; name < 0xd8; row += 3, name += 0x18, in_weight += 0x10, out_weight -= 0x10) {
        int32_t index = row - 1;
        Title_LoadPicture(pictures, &index);
        Surface *canvas = Title_Image(pictures, index);
        int32_t x, y, width, height;
        canvas->keep_pixels = 1;
        VCALL(canvas, SURFACE_GET_SIZE, &x, &y);

        AssetEntry *names = ((AssetList *)pictures)->entries;
        x = 0x136;
        int32_t position = FIELD(int32_t, names, name + 0xc); /* names[row].priority */
        index = row;
        Title_LoadPicture(pictures, &index);
        VCALL(Title_Image(pictures, index), SURFACE_GET_SIZE, &width, &height);

        int32_t left = position / 1000;
        int32_t shift = ((left - x) * in_weight + (left + 0x230) * out_weight) / 256;
        CALL(Surface_FillRect, canvas, 0);

        index = row;
        Title_LoadPicture(pictures, &index);
        CALL(Surface_BlitConvert, canvas, Title_Image(pictures, index), left - shift, 0, 0, 0, 0);

        index = row + 1;
        Title_LoadPicture(pictures, &index);
        VCALL(canvas, 0x94, Title_Image(pictures, index), 0, 0xff, 0, 0xff, 0);

        VCALL(target, SURFACE_ADD_KEYED, canvas, shift, position % 1000, 0, 0, 0);
    }
}
