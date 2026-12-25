#include "../types/card_view.h"
#include "../types/help_tip.h"
#include "../pictures.h"

/* Exact arithmetic shift right by n bits. */
static int32_t sar_32_exact(int32_t v, uint32_t n) {
    uint32_t sh = n & 31;
    uint32_t u = (uint32_t)v;
    if (v < 0) {
        return (int32_t)~((~u) >> sh);
    }
    return (int32_t)(u >> sh);
}

/* Division by 2 rounding towards zero, the way the compiler writes it. */
static int32_t div2_trunc(int32_t v) {
    uint32_t u = (uint32_t)v;
    uint32_t adjusted = u + (u >> 31);
    return sar_32_exact((int32_t)adjusted, 1);
}

/* The picture of an image list's OwnedPtr slot, read straight out of the vector. */
static Surface *list_picture(ImageList *list, int32_t index) {
    return (Surface *)((uint32_t *)list->images.first)[index * 2 + 1];
}

/* The stack slots this function shares with the calls it hands pointers to. */
struct DrawSlots {
    uint32_t unused_00;     /* 0x00 */
    uint32_t index;         /* 0x04  which picture the card art picked */
    int32_t height;         /* 0x08 */
    int32_t width;          /* 0x0c */
    uint32_t unused_10;     /* 0x10 */
    int32_t top;            /* 0x14 */
    int32_t draw_width;     /* 0x18 */
    int32_t draw_height;    /* 0x1c */
};

/* Draws the picture for the shown help text over the duel, sliding in from the left while fading. */
GAME_FN(0x45e4a0, THISCALL, uint32_t, HelpTip_Draw, (HelpTip *self, Surface *target)) {
    struct DrawSlots *slot = (struct DrawSlots *)guest_frame();
    if (self->shown < 0)
        return self->shown;

    CardSpot spot;
    spot.word = self->spot;
    uint64_t pos = CALL64(Place_GetScreenPos, spot.player, spot.place, spot.index);
    int32_t x = (int32_t)pos;
    int32_t y = (int32_t)(pos >> 32);

    /* place 11 uses the full-sized card; the spot is read again after the call */
    CardSpot placed;
    placed.word = self->spot;
    int32_t card_height = (placed.place == 11) ? div2_trunc(CardArt_FullHeight) : CardArt_MiniHeight;

    slot->top = y - div2_trunc(card_height);

    int32_t fade = 0x100;
    if (self->time < 0x10) {
        uint32_t angle = ((uint32_t)self->time * 8 - 0x80) & 0x1ff;
        fade = sar_32_exact(Math_Cosines[angle], 8);
    }

    slot->index = self->shown;
    Surface *measure_picture = (Surface *)picture(&self->pictures.list, (int *)&slot->index);
    VCALL(measure_picture, SURFACE_GET_SIZE, &slot->width, &slot->height);

    int32_t limit = 800 - div2_trunc(slot->width);
    if (x >= limit)
        x = limit;

    if (slot->top <= slot->height)
        slot->top = slot->height;

    uint32_t product = (uint32_t)slot->height * (uint32_t)fade;
    uint32_t rounding = (product >> 31) ? 0xff : 0;
    slot->draw_width = slot->width;
    slot->draw_height = sar_32_exact(product + rounding, 8);

    slot->index = self->shown;
    Surface *draw_picture = (Surface *)picture(&self->pictures.list, (int *)&slot->index);

    int32_t scaled_height = div2_trunc(slot->draw_height);
    int32_t height_half = div2_trunc(slot->height);
    int32_t draw_y = slot->top - height_half - scaled_height;
    int32_t draw_x = x - div2_trunc(slot->draw_width);

    draw_picture = list_picture(&self->pictures.list, slot->index);

    return CALL_THIS(VIRTUAL(target, 0x4c), target, draw_picture, draw_x, draw_y, 0, &slot->draw_width, 0);
}
