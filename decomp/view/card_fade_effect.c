/* A card picture fading in */
#include "../types/duel.h"
#include "../pictures.h"
#include "../types/screen_effect.h"
#include "../types/screen_object.h"

/* a card picture that fades away where it landed (vtable CardFadeEffect_Vtable) */
typedef struct CardFadeEffect CardFadeEffect;

struct CardFadeEffect {
    ScreenObject object;    /* 0x00 */
    int32_t fade;           /* 0x10  counts up to 0x100 */
    uint32_t unknown_14;    /* 0x14 */
    int32_t x;              /* 0x18  where the card lies on the screen */
    int32_t y;              /* 0x1c */
    CardView *card;         /* 0x20  the card view being faded */
};

/* remembers where the card came to rest, so the effect can be drawn there */
GAME_FN(0x453830, THISCALL, CardFadeEffect *, CardFadeEffect_Construct,
        (CardFadeEffect *self, CardView *card)) {
    uint16_t *spot;
    uint32_t spot_bits;
    uint32_t player, place, index;
    uint32_t layer;
    uint64_t pos;

    CALL(ScreenObject_Construct, self, 1);

    self->fade = 0;
    self->object.vtbl = ADDR(CardFadeEffect_Vtable);
    self->card = card;

    spot = (uint16_t *)CALL(CardView_GetSpot, card, (uint16_t *)&card);
    spot_bits = *spot;

    index = (spot_bits >> 6) & 0xff;
    place = (spot_bits >> 1) & 0x1f;
    player = spot_bits & 1;

    pos = CALL64(Place_GetScreenPos, player, place, index);
    layer = (index << 4) + 0x201;

    self->x = (int32_t)pos;
    self->object.layer = layer;
    self->y = (int32_t)(pos >> 32);

    return self;
}

/* advances a counter by 8 and records whether the result is less than 0x100 */
GAME_FN(0x4538d0, THISCALL, void, CardFadeEffect_Update, (uint8_t *self)) {
    int32_t count = (int32_t)(FIELD(uint32_t, self, 0x10) + 8);
    FIELD(int32_t, self, 0x10) = count;
    FIELD(uint8_t, self, 0x4) = (uint8_t)(count < 0x100);
}

/* draws the card's picture where it landed, fading it out and sliding it off its spot */
GAME_FN(0x4538f0, THISCALL, uint32_t, CardFadeEffect_Draw, (ScreenEffect *self, uint32_t target)) {
    int32_t half_width = CardArt_FullWidth / 2;
    int32_t half_height = CardArt_FullHeight / 2;

    uint32_t scratch;
    uint16_t spot = *(uint16_t *)CALL(CardView_GetSpot, FIELD(uint32_t, self, 0x20), &scratch);

    int32_t time = self->time;
    uint32_t alpha = 0xff - time;
    int32_t shift = (~Duel_Seats ^ spot) & 1 ? -(time / 4) : time / 4;

    CardView *card = FIELD(CardView *, self, 0x20);
    uint8_t place = card->spot.place;
    uint32_t art = card->face >= 0x80 ? (uint32_t)&card->art : CardView_BackPictures;
    uint32_t angle = card->angle / 128 * 90;
    uint32_t picture = place == PLACE_HAND ? CALL(CardArt_GetHandPicture, art, angle)
                                           : CALL(CardArt_GetFieldPicture, art, angle);

    uint32_t vtbl = FIELD(uint32_t, target, 0);
    int32_t y = FIELD(int32_t, self, 0x1c) - half_height / 2 + shift;
    int32_t x = FIELD(int32_t, self, 0x18) - half_width / 2;

    return CALL_THIS(FIELD(uint32_t, vtbl, 0x18), target, picture, x, y, alpha, 0, 0, 0);
}
