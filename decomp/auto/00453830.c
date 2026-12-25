#include "../types/card_view.h"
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
