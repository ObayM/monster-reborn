#include "../types/duel.h"
#include "../types/screen_effect.h"

/* arithmetic shift right, written out on the unsigned value */
static int32_t Sar32(int32_t value, unsigned shift) {
    uint32_t result = (uint32_t)value >> shift;
    if (value < 0)
        result |= ~0u << (32 - shift);
    return result;
}

/* draws the five pieces flying off the card, then the card rippling apart */
GAME_FN(0x450fd0, THISCALL, uint32_t, BreakEffect_Draw, (ScreenEffect *self, uint32_t target)) {
    struct {
        uint8_t unused[0x10];
        int32_t value;          /* 0x10  first the picture's slot, then how far the pieces are */
        int32_t height;         /* 0x14 */
        int32_t width;          /* 0x18 */
        uint32_t piece;         /* 0x1c */
        uint32_t target_vtbl;   /* 0x20 */
    } *scratch = (void *)guest_frame();

    scratch->value = 0;
    void *picker = FIELD(void *, self, 0x70);
    VCALL(picker, 0, &scratch->value);
    int32_t index = scratch->value;
    ImageList *list = (ImageList *)((uint8_t *)self + 0x20);
    VCALL(list, 8, index, -1);
    index = scratch->value;
    FIELD(uint32_t *, self, 0x48)[index] = 0;
    uint32_t piece = FIELD(uint32_t *, self, 0x80)[index * 2 + 1];
    uint32_t get_size = FIELD(uint32_t, FIELD(uint32_t, piece, 0), SURFACE_GET_SIZE);
    scratch->piece = piece;
    CALL_THIS(get_size, piece, &scratch->width, &scratch->height);

    scratch->value = self->time / 8;
    for (int32_t i = 0; i < 0xa00; i += 0x200) {
        scratch->target_vtbl = FIELD(uint32_t, target, 0);
        int32_t turn = i / 5;
        uint32_t fade = (turn & ~0xff) | (uint8_t)(0xff - FIELD(uint8_t, self, 0x10));
        int32_t offset_y = Sar32(Math_Cosines[(turn - 0x80) & 0x1ff] * scratch->value, 16);
        int32_t offset_x = Sar32(Math_Cosines[turn & 0x1ff] * scratch->value, 16);
        int32_t half_height = scratch->height / 2;
        int32_t half_width = scratch->width / 2;
        int32_t y = FIELD(int32_t, self, 0x18) + offset_y - half_height;
        int32_t x = FIELD(int32_t, self, 0x14) + offset_x - half_width;
        uint32_t image = scratch->piece;
        uint32_t vtbl = scratch->target_vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_ADD_MIX), target, image, x, y, fade, 0, 0, 0);
    }

    CardSpot *spot = (CardSpot *)((uint8_t *)self + 0x1c);
    uint32_t spot_word = spot->word;
    uint32_t seat = Duel_Seats;
    uint32_t flipped = (~seat & 1) ^ (~spot_word & 1);
    uint32_t turn = ((spot_word >> 14 & 1) + flipped * 2) * 90;
    CardArt *art = (CardArt *)((uint8_t *)self + 0xac);
    uint32_t card;
    if ((spot_word & 0x3e) == PLACE_HAND << 1)
        card = CALL(CardArt_GetHandPicture, art, turn);
    else
        card = CALL(CardArt_GetFieldPicture, art, turn);
    VCALL(card, SURFACE_GET_SIZE, &scratch->width, &scratch->height);

    int32_t level = 0x100 - Sar32(Math_Cosines[(self->time / 2 - 0x80) & 0x1ff], 8);
    int32_t y = FIELD(int32_t, self, 0x18) - scratch->height / 2;
    int32_t x = FIELD(int32_t, self, 0x14) - scratch->width / 2;
    return CALL(Wipe_RippleWide, target, card, x, y, level, 0, 0xff, 0);
}
