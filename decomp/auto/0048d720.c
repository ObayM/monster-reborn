#include "../types/card_view.h"
#include "../types/tutorial.h"

/* Once a frame during a lesson: the talker's mouth, the balloon's side, and the pointing hand on the card the lesson
 * wants picked */
GAME_FN(0x48d720, THISCALL, uint32_t, Tutorial_Update, (Tutorial *self)) {
    volatile Tutorial *tutorial = self;   /* every field is read afresh */
    /* on the original's stack */
    uint8_t *frame = (uint8_t *)guest_frame();

    void *text = self->balloon.text_layout;
    uint32_t text_done = *(volatile uint32_t *)(*(volatile uint32_t *)text + 0x14);
    uint32_t done = CALL_THIS(text_done, text);
    self->bust_up.unknown_24 = (uint8_t)done == 0;

    if ((int32_t)tutorial->balloon.unknown_c0 < 4) {
        int32_t code = -1;
        if (tutorial->bust_up.shown) {
            int32_t high = (int32_t)tutorial->balloon.y < 300;
            code = high + tutorial->bust_up.side * 2;
        }
        tutorial->balloon.unknown_c0 = code;
    }

    uint32_t card = Cursor_CardObject;
    if (card != 0) {
        if (tutorial->allowed_places != 0) {
            volatile CardSpot *found = (volatile CardSpot *)(uintptr_t)CALL(CardView_GetSpot, card, (CardSpot *)(frame + 0xc));
            FIELD(volatile uint16_t, frame, 0xc) = found->word;
            uint32_t word = FIELD(volatile uint32_t, frame, 0xc) & 0xffff;
            /* the card's place in the answer mask: its index, place and player */
            uint32_t answer = ((word >> 6) & 0xff) + ((word >> 1) & 0x1f) + ((word & 1) << 4);
            if (tutorial->allowed_places & (1u << (answer & 31))) {
                CardView_HoverGlow = 1;
                if (CALL(Input_HasConfirm) != 0) {
                    CALL(Dialog_SetAnswer, answer);
                    tutorial->allowed_places = 0;
                }
            }
        }
        if (tutorial->unknown_18 != 0) {
            volatile CardSpot *found = (volatile CardSpot *)(uintptr_t)CALL(CardView_GetSpot, card, (CardSpot *)(frame + 0xc));
            if (((found->word ^ FIELD(volatile uint16_t, self, 0x10)) & 0x3fff) == 0) {
                uint32_t object = Pointer_Object;
                CardView_HoverGlow = 1;
                FIELD(volatile uint32_t, object, 0x108) = tutorial->unknown_18;
                FIELD(volatile uint8_t, object, 0x10c) = 1;
                return object;
            }
        }
    }

    uint32_t object = Pointer_Object;
    FIELD(volatile uint32_t, object, 0x108) = 0;
    FIELD(volatile uint8_t, object, 0x10c) = 1;
    return object;
}
