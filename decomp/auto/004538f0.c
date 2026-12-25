#include "../pictures.h"

/* draws the card's picture where it landed, fading it out and sliding it off its spot */
GAME_FN(0x4538f0, THISCALL, uint32_t, CardFadeEffect_Draw, (uint8_t *self, uint32_t target)) {
    int32_t half_width = CardArt_FullWidth / 2;
    int32_t half_height = CardArt_FullHeight / 2;

    uint32_t spot_out;
    uint16_t spot_word = *(uint16_t *)CALL(CardView_GetSpot, FIELD(uint32_t, self, 0x20), &spot_out);

    int32_t fade = FIELD(int32_t, self, 0x10);
    uint32_t alpha = 0xffu - (uint32_t)fade;
    uint8_t odd = (uint8_t)(~Duel_Seats ^ spot_word) & 1;
    int32_t shift = odd ? -(fade / 4) : fade / 4;

    uint8_t *card = FIELD(uint8_t *, self, 0x20);
    uint8_t place_bits = FIELD(uint8_t, card, 0x24) & 0x3e;
    uint32_t art = FIELD(int32_t, card, 0x48) >= 0x80 ? (uint32_t)(uintptr_t)(card + 0x54)
                                                      : CardView_BackPictures;
    uint32_t picture_angle = (uint32_t)(FIELD(int32_t, card, 0x40) / 128) * 90u;
    uint32_t picture = place_bits == 0x16 ? CALL(CardArt_GetHandPicture, art, picture_angle)
                                          : CALL(CardArt_GetFieldPicture, art, picture_angle);

    uint32_t vtable = FIELD(uint32_t, target, 0);
    uint32_t y = FIELD(uint32_t, self, 0x1c) - (uint32_t)(half_height / 2) + (uint32_t)shift;
    uint32_t x = FIELD(uint32_t, self, 0x18) - (uint32_t)(half_width / 2);

    return CALL_THIS(FIELD(uint32_t, vtable, 0x18), target, picture, x, y, alpha, 0u, 0u, 0u);
}
