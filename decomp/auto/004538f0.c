#include "../types/duel.h"
#include "../pictures.h"
#include "../types/screen_effect.h"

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
