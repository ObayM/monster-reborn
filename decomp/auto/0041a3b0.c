#include "../types/card_view.h"
#include "../types/number_font.h"

/* Turns a kind into the index of its icon picture in the icon list and clears that picture's flag */
static int32_t Pick_Icon(Layout *icons, int32_t kind) {
    int32_t index = kind;
    void *ref_object = icons->list.ref.obj;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ref_object, 0), 0), ref_object, &index);
    CALL_THIS(FIELD(uint32_t, icons->list.vtbl, 8), icons, index, -1);
    FIELD(uint32_t, FIELD(void *, icons, 0x28), index * 4) = 0;
    return index;
}

/* Draws a counter badge with its number on a table card, and a flashing frame while the card flashes */
GAME_FN(0x41a3b0, THISCALL, void, CardView_DrawCounterBadge, (CardView *self, void *target)) {
    uint16_t spot = self->spot.word;
    if ((uint8_t)(spot & 0x3e) >= 10) return;

    int32_t mini_width = CardArt_MiniWidth;
    int32_t mini_height = CardArt_MiniHeight;
    uint32_t place_flags = *(uint16_t *)(ADDR(Place_Flags)
        + (((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f)) * 0x90 + (spot & 1) * 0xd44);
    uint32_t flip = (((uint32_t)~Duel_Seats) & 1) ^ (((uint32_t)~(uint32_t)spot) & 1);
    int32_t y = (1 - (int32_t)(flip * 2)) * (mini_height / 2 - 5) + self->y;
    int32_t counters = (place_flags >> 6) & 7;
    if (counters == 0 && self->effect != 4) return;

    Layout *icons = CardView_Icons;
    int32_t index = Pick_Icon(icons, 8);
    Surface *surf = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    int32_t width, height;
    VCALL(surf, SURFACE_GET_SIZE, &width, &height);
    icons = CardView_Icons;
    int32_t frame_w = width / FIELD(int32_t, FIELD(void *, icons, 8), 0x44);
    int32_t step;
    if (self->effect == 4 && self->effect_timer < 0x100) {
        int32_t timer = self->effect_timer;
        step = (timer + ((timer >> 31) & 0x3f)) >> 6;
    } else {
        step = 0;
    }
    int32_t rect[4];
    rect[0] = step * frame_w;
    rect[1] = 0;
    rect[2] = (step + 1) * frame_w;
    rect[3] = height;
    int32_t x = mini_width / 2 + self->x - 3;
    index = Pick_Icon(icons, 8);
    surf = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    CALL_THIS(FIELD(uint32_t, FIELD(void *, target, 0), 0x4c), target, surf, x - frame_w - 8, y - height / 2, rect, 0, 0);

    NumberFont *font = (NumberFont *)&self->number_vtbl;
    Layout *font_pictures = NumberFont_Pictures;
    font->glyphs = (Surface *)CALL(ImageList_Get, font_pictures, 8);
    font_pictures = NumberFont_Pictures;
    int32_t columns = FIELD(int32_t, FIELD(void *, font_pictures, 8), 0x44);
    font->columns = columns;
    if (columns == 0) columns = 10;
    font->columns = columns;

    int32_t text_height = (int32_t)CALL(NumberFont_GetHeight, font);
    CALL_FAST(AT_NumberFont_Draw, font, target, target, x, y - text_height / 2, counters, 0, 0);

    if (self->effect != 4) return;
    if (self->effect_timer < 0x100) return;

    icons = CardView_Icons;
    index = Pick_Icon(icons, 9);
    surf = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    int32_t flash_width, flash_height;
    VCALL(surf, SURFACE_GET_SIZE, &flash_width, &flash_height);
    icons = CardView_Icons;
    int32_t flash_frame_w = flash_width / FIELD(int32_t, FIELD(void *, icons, 8), 0x4c);
    int32_t phase = ((-self->effect_timer) >> 4) & 7;
    int32_t flash_rect[4];
    flash_rect[0] = phase * flash_frame_w;
    flash_rect[1] = 0;
    flash_rect[2] = (phase + 1) * flash_frame_w;
    flash_rect[3] = flash_height;
    index = Pick_Icon(icons, 9);
    int32_t flash_y = y - flash_height / 2;
    int32_t flash_x = x - flash_frame_w / 2 - 4;
    surf = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    CALL_THIS(FIELD(uint32_t, FIELD(void *, target, 0), 0x4c), target, surf, flash_x, flash_y, flash_rect, 0, 0);
}
