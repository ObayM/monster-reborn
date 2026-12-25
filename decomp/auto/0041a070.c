#include "../types/asset_list.h"
#include "../types/card_view.h"

/* Draws the turn counter on a card: an icon with the number beside it, and with effect 3 a second strip once
 * the effect's timer has passed 0x100. */
GAME_FN(0x41a070, THISCALL, void, CardView_DrawTurnCounter, (CardView *self, uint32_t target)) {
    uint32_t spot = self->spot.word;
    uint32_t place = ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f);    /* the place plus the index */
    uint32_t offset = place * 0x90 + (spot & 1) * 0xd44;
    int32_t tile = (FIELD(uint8_t, ADDR(Place_Flags), offset) >> 2) & 0xf;
    int32_t flip = ((~Duel_Seats) & 1) ^ ((~spot) & 1);
    int32_t size = CardArt_MiniWidth;
    int32_t y = (1 - flip * 2) * (CardArt_MiniHeight / 2 - 5) + self->y;

    int32_t index, width, turns, height, x, frame;
    int32_t rect[4];
    turns = tile;
    if (tile == 0 && self->effect != 3) return;

    Layout *icons = CardView_Icons;
    index = 6;
    void *loader = icons->list.ref.obj;
    VCALL(loader, 0, &index);
    VCALL(icons, ASSETLIST_USE, index, -1);
    FIELD(uint32_t *, icons, 0x28)[index] = 0;
    void *image = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    VCALL(image, SURFACE_GET_SIZE, &width, &height);

    icons = CardView_Icons;
    /* the picture holds as many frames side by side as its entry says */
    width = width / ((AssetEntry *)icons->list.names)[6].priority;
    if (self->effect == 3 && self->effect_timer < 0x100) {
        int32_t timer = self->effect_timer;
        frame = ((timer + ((timer >> 31) & 0x3f)) >> 6) + 2;    /* timer / 64 + 2 */
    } else {
        frame = (Game_FrameCount >> 4) % 3;
    }
    x = self->x;
    rect[0] = frame * width;
    rect[3] = height;
    rect[2] = (frame + 1) * width;
    rect[1] = 0;
    x -= size / 2;
    index = 6;
    loader = icons->list.ref.obj;
    VCALL(loader, 0, &index);
    VCALL(icons, ASSETLIST_USE, index, -1);
    FIELD(uint32_t *, icons, 0x28)[index] = 0;
    size = FIELD(int32_t, target, 0);
    image = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    CALL_THIS(FIELD(uint32_t, size, 0x4c), target, image, x, y - (height + 1) / 2, rect, 0, 0);

    x += width;
    self->number_digits = CALL(ImageList_Get, NumberFont_Pictures, 8);
    uint32_t digit_width = ((AssetEntry *)NumberFont_Pictures->list.names)[8].priority;
    self->number_width = digit_width;
    if (digit_width == 0) digit_width = 10;
    self->number_width = digit_width;
    CALL(NumberFont_DrawCentered, &self->number_vtbl, target, x + 6, y, turns, 0, 0);

    if (self->effect == 3 && self->effect_timer >= 0x100) {
        icons = CardView_Icons;
        index = 7;
        loader = icons->list.ref.obj;
        VCALL(loader, 0, &index);
        VCALL(icons, ASSETLIST_USE, index, -1);
        FIELD(uint32_t *, icons, 0x28)[index] = 0;
        image = ((OwnedPtr *)icons->list.images.first)[index].ptr;
        /* the strip's size goes into two variables that are done with */
        VCALL(image, SURFACE_GET_SIZE, &turns, &size);

        icons = CardView_Icons;
        index = 7;
        int32_t step_width = turns / ((AssetEntry *)icons->list.names)[7].priority;
        uint32_t step = (-self->effect_timer >> 4) & 7;
        turns = step_width;
        rect[0] = step * step_width;
        rect[1] = 0;
        rect[2] = (step + 1) * step_width;
        rect[3] = size;
        loader = icons->list.ref.obj;
        VCALL(loader, 0, &index);
        VCALL(icons, ASSETLIST_USE, index, -1);
        FIELD(uint32_t *, icons, 0x28)[index] = 0;
        y -= size / 2;
        x -= turns / 2;
        x += 6;
        image = ((OwnedPtr *)icons->list.images.first)[index].ptr;
        VCALL(target, 0x4c, image, x, y, rect, 0, 0);
    }
}
