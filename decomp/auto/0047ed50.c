#include "../types/asset_list.h"
#include "../types/card_album.h"
#include "../types/game_mouse.h"
#include "../pictures.h"

/* the two halves of ImageList_Get written out: has the picture loaded and notes that it was just used */
static inline void Layout_Load(Layout *layout, int32_t *index) {
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
}

static inline Surface *Layout_Image(Layout *layout, int32_t index) {
    return ((OwnedPtr *)layout->list.images.first)[index].ptr;
}

/* draws the album's page arrows, the sparkle over the newest card and the page numbers */
GAME_FN(0x47ed50, THISCALL, uint32_t, CardAlbum_DrawDecorations, (CardAlbum *self, Surface *target)) {
    /* which extra picture the sparkle shows in each step of its 32 step cycle, 0 for none */
    int32_t sparkle[32] = {
        0, 0, 0, 0, 0, 0, 0, 0,
        2, 2, 0, 1, 0, 1, 0, 1,
        1, 0, 1, 0, 1, 0, 1, 0,
        2, 2, 2, 2, 0, 2, 1, 2
    };
    Layout *layout = &self->pictures;

    self->sparkle_time++;
    if ((uint8_t)self->sparkle_time == 0x10) {
        uint32_t roll_a = CALL(Random_Next, Rand_Twister);
        uint32_t roll_b = CALL(Random_Next, Rand_Twister);
        self->sparkle_time += ((roll_a & 3) << 8) + (roll_b & 0x7f);
    }
    int32_t time = self->sparkle_time;
    int32_t entry = 0;
    if ((time & 0xff) < 0x10) {
        int32_t step = ((time >> 1) & 0x7f) + (((time + ((time >> 31) & 0xff)) >> 8) & 3) * 8;
        if (sparkle[step] != 0)
            entry = sparkle[step] + 0x12;
    }

    /* the list file gives a position with each name, x * 1000 + y */
    struct { int32_t picture, x, alpha, y; } draw;
    draw.picture = entry;
    draw.alpha = entry;
    int32_t position = ((AssetList *)layout)->entries[entry].priority;
    Layout_Load(layout, &draw.picture);
    draw.y = position % 1000;
    draw.x = position / 1000;
    VCALL(target, SURFACE_DRAW, Layout_Image(layout, draw.picture), position / 1000, position % 1000, 0, 0, 0);

    if (draw.alpha == 0) {
        draw.alpha = 0xff;
        int32_t wave = (EASE((int32_t)Game_FrameCount * 8 - 0x80) >> 9) + 0x80;
        if (wave <= 0xff)
            draw.alpha = wave;
        draw.picture = 0x13;
        Layout_Load(layout, &draw.picture);
        VCALL(target, 0x18, Layout_Image(layout, draw.picture), draw.x, draw.y, draw.alpha, 0, 0, 0);
    }

    int32_t pointed = self->pointed;
    draw.alpha = ((AssetList *)layout)->entries[1].priority;
    draw.picture = (pointed == ALBUM_BACK) + 1;
    Layout_Load(layout, &draw.picture);
    VCALL(target, SURFACE_DRAW, Layout_Image(layout, draw.picture), draw.alpha / 1000, draw.alpha % 1000, 0, 0, 0);

    if (self->pointed == ALBUM_PREVIOUS && self->page > 0) {
        position = ((AssetList *)layout)->entries[5].priority;
        GameMouse *mouse = Mouse_Object;
        draw.x = position;
        draw.picture = (VCALL(mouse, 0xc) & 0xff) + 5;
        Layout_Load(layout, &draw.picture);
        int32_t x = draw.x / 1000;
        draw.x = target->vtbl;
        VCALL(target, SURFACE_COPY_KEYED, Layout_Image(layout, draw.picture), x, position % 1000, 0, 0, 0);
    }

    if (self->pointed == ALBUM_NEXT && self->page < self->page_count - 1) {
        position = ((AssetList *)layout)->entries[7].priority;
        GameMouse *mouse = Mouse_Object;
        draw.x = position;
        draw.picture = (VCALL(mouse, 0xc) & 0xff) + 7;
        Layout_Load(layout, &draw.picture);
        int32_t x = draw.x / 1000;
        draw.x = target->vtbl;
        VCALL(target, SURFACE_COPY_KEYED, Layout_Image(layout, draw.picture), x, position % 1000, 0, 0, 0);
    }

    /* the strip of digit pictures for the two numbers, then the page and the card count */
    draw.picture = 3;
    Layout_Load(layout, &draw.picture);
    Surface *digits = Layout_Image(layout, draw.picture);
    self->digits.columns = 10;
    self->digits.glyphs = digits;

    int32_t page_position = ((AssetList *)layout)->entries[3].priority;
    int32_t page = self->page;
    if (page < 0)
        page = self->previous_page;
    CALL(NumberFont_DrawCentered, &self->digits, target, page_position / 1000, page_position % 1000, page + 1, 0, 0);

    int32_t count_position = ((AssetList *)layout)->entries[4].priority;
    int32_t page_count = self->page_count;
    return CALL(NumberFont_DrawCentered, &self->digits, target, count_position / 1000, count_position % 1000,
                page_count, 0, 0);
}
