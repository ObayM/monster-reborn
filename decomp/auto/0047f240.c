#include "../types/card_album.h"
#include "../pictures.h"

/* draws the album's counter: how many cards are owned out of all, or every other 64 frames the percentage */
GAME_FN(0x47f240, THISCALL, uint32_t, CardAlbum_DrawCounter, (CardAlbum *self, uint32_t arg)) {
    NumberFont *font = &self->digits;
    Layout *pictures = &self->pictures;
    uint32_t x, slot, height, strip, width;
    struct rect part;

    /* picture() written out: the original sets the next slot in the middle of it */
    x = 0xb;            /* first the slot of the digit strip, the original has both in one local */
    VCALL(pictures->list.ref.obj, 0, &x);
    VCALL(pictures, 8, x, 0xffffffff);
    slot = 0xc;
    FIELD(uint32_t *, pictures, 0x28)[x] = 0;
    strip = (uint32_t)((OwnedPtr *)pictures->list.images.first)[(int)x].ptr;
    FIELD(uint32_t, font, 8) = 10;
    FIELD(uint32_t, font, 4) = strip;

    int32_t position = FIELD(int32_t, pictures->list.names, 0x5c);
    int32_t widths = FIELD(int32_t, pictures->list.names, 0x64);
    x = position / 1000;
    int32_t y = position % 1000;
    int32_t part_width = widths / 10000;
    int32_t middle_width = (widths / 100) % 100;
    int32_t last_width = widths % 100;

    uint32_t sheet = picture(pictures, (int *)&slot);
    VCALL(sheet, SURFACE_GET_SIZE, &width, &height);
    int32_t digit_height = CALL(NumberFont_GetHeight, font);
    int32_t text_y = -(((int32_t)height - digit_height) / 2);

    uint32_t target = arg;
    if (Game_FrameCount & 0x40) {
        int32_t end = CALL_FAST(AT_NumberFont_Draw, font, target, target, x, y, self->count, 0, 0);
        x = end - part_width;
        WIN32(SetRect, &part, 0, 0, part_width, height);
        slot = 0xc;
        sheet = picture(pictures, (int *)&slot);
        VCALL(target, SURFACE_COPY_KEYED, sheet, x, text_y + y, &part, 0, 0);
        return CALL_FAST(AT_NumberFont_Draw, font, target, target, x, y, self->owned_count, 0, 0);
    }

    int32_t percent_tenths = (int32_t)((uint32_t)self->owned_count * 1000u) / self->count;
    x -= last_width;
    int32_t left = middle_width + part_width;
    int32_t right = last_width + middle_width + part_width;
    WIN32(SetRect, &part, left, 0, right, height);
    slot = 0xc;
    sheet = picture(pictures, (int *)&slot);
    text_y += y;
    VCALL(target, SURFACE_COPY_KEYED, sheet, x, text_y, &part, 0, 0);
    int32_t end = CALL_FAST(AT_NumberFont_Draw, font, x, target, x, y, percent_tenths % 10, 0, 0);
    x = end - middle_width;
    WIN32(SetRect, &part, part_width, 0, left, height);
    arg = 0xc;      /* the last lookup uses the argument's slot */
    sheet = picture(pictures, (int *)&arg);
    VCALL(target, SURFACE_COPY_KEYED, sheet, x, text_y, &part, 0, 0);
    return CALL_FAST(AT_NumberFont_Draw, font, percent_tenths / 10, target, x, y, percent_tenths / 10, 0, 0);
}
