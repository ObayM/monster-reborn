#include "../pictures.h"
#include "../types/screen_effect.h"

/* arithmetic shift right, written out on the unsigned value */
static int32_t Sar32(uint32_t value, int shift) {
    uint32_t shifted = value >> shift;
    if (value & 0x80000000u)
        shifted |= ~0u << (32 - shift);
    return shifted;
}

/* draws the card being set and the ring of eight marks closing around it */
GAME_FN(0x44f390, THISCALL, void, SetEffect_Draw, (SetEffect *self, uint32_t target)) {
    int32_t height = 0;
    int32_t width = 0;
    int32_t piece;

    int32_t time = self->effect.time;
    int32_t angle = Sar32(-EASE(time / 2), 8);
    int32_t scale = time < 0x80 ? 0x10000 : time << 9;
    int32_t fade = Sar32(EASE(time - 0x80) * 0xb0, 16);

    CardSpot *spot = (CardSpot *)&self->spot;
    uint32_t seat = ~Duel_Seats & 1;
    uint32_t spot_word = spot->word;
    uint32_t turn = ((spot_word >> 14 & 1) + 2 * (seat ^ (~spot_word & 1))) * 90;
    uint32_t card_picture = CALL(CardArt_GetFieldPicture, &self->art, turn);
    VCALL(card_picture, SURFACE_GET_SIZE, &width, &height);

    int32_t shrink = Sar32(EASE(self->effect.time - 0x80), 9);
    int32_t x = self->x - width / 2;
    int32_t y = self->y - height / 2;
    VCALL(target, SURFACE_ADD_MIX, card_picture, x, y, shrink, 0, 0, 0);

    piece = !self->is_monster;
    uint32_t glow = picture(&self->pictures, &piece);
    CALL(Sprite_DrawBlendedRotated, target, glow, self->x, self->y, angle, scale, scale, fade);

    piece = 2;
    uint32_t mark_picture = picture(&self->pictures, &piece);
    VCALL(mark_picture, SURFACE_GET_SIZE, &width, &height);

    int32_t *point = self->ring[0];
    for (int32_t delay = 0; delay < 0x80; delay += 0x10, point += 2) {
        int32_t age = self->effect.time - delay;
        int32_t step = age / 8;
        if (age >= 0) {
            piece = (step & 1) + 2 * !self->is_monster + 2;
            uint32_t mark = picture(&self->pictures, &piece);
            uint32_t vtbl = FIELD(uint32_t, target, 0);
            int32_t mark_y = point[1] - step * step / 16 - height / 2;
            int32_t mark_x = point[0] - width / 2;
            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_ADD_MIX_KEYED), target, mark, mark_x, mark_y, fade, 0, 0, 0);
        }
    }
}
