#include "../types/card_view.h"

/* constructs the dialog, loads its text and lays its two card views out */
GAME_FN(0x4404e0, THISCALL, uint8_t *, PositionDialog_Construct,
        (uint8_t *self, uint32_t text_id, uint32_t card_id, uint32_t face_up))
{
    uint32_t i;
    int32_t width;
    uint32_t height;

    CALL(Popup_Construct, self);
    CALL(Vector_ConstructWithAlloc, self + 0x34, (uint8_t *)guest_frame() + 0x13);
    /* the text style holder sits at 0x48, not where the header's text_style member lands */
    CALL(TextStyle_ConstructHolder, self + 0x48);
    CALL(Layout_Construct, self + 0x5c);

    *(uint32_t *)self = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, text_id, 0);

    CALL(Array_ConstructEach, (uint32_t)(self + 0xe8), sizeof(CardView), 2, AT_PositionDialog_ConstructCard, AT_CardView_Destruct);

    width = *(int32_t *)(self + 0x2c);
    *(uint32_t *)self = ADDR(PositionDialog_Vtable);
    if (width <= 200) width = 200;
    height = *(uint32_t *)(self + 0x30) + 100;
    CALL(Dialog_FitSize, self, (uint32_t)width, height);

    for (i = 0; i < 2; i++) {
        CardView *card = (CardView *)(self + 0xe8 + 0xb8 * i);
        uint32_t vtable = card->vtbl;
        uint32_t face_up_bit;
        uint16_t spot_word;
        CardSpot *spot;
        uint32_t card_y;
        uint32_t card_x;

        CALL_THIS(*(uint32_t *)(vtable + 0x10), card, card_id);

        /* place 31 on the player the screen shows, the second card sideways, the first always face up */
        face_up_bit = (i == 0) ? 1u : (face_up & 1u);
        spot_word = (uint16_t)(((((face_up_bit & 1u) << 1) | (i & 1u)) << 14) |
                               (Duel_Seats & 1u) | 0x3eu);

        spot = (CardSpot *)((uint8_t *)guest_frame() + 0x28);
        spot->word = spot_word;
        CALL(CardView_MoveTo, card, spot);
        CALL(CardView_SnapToSpot, card);

        card_y = (uint32_t)(*(int32_t *)(self + 0x30) / 2) + *(uint32_t *)(self + 0x20) - 50u;
        card->to_y = card_y;
        card->target_fixed = 1;
        card_x = *(uint32_t *)(self + 0x1c) + i * 100u - 50u;
        card->to_x = card_x;
        card->x = card_x;
        card->from_x = card_x;
        card->from_y = card_y;
        card->y = card_y;
        card->layer = 0x701;
        card->active = 0;
    }

    return self;
}
