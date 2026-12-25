#include "../types/card_view.h"
#include "../types/dialogs.h"
#include "../types/keys.h"

static uint32_t GetVfunc(uint32_t obj, uint32_t off)
{
    uint32_t vtbl = *(uint32_t *)obj;
    return *(uint32_t *)(vtbl + off);
}

/* picks the card under the pointer, and on a click answers the dialog with its index */
GAME_FN(0x440820, THISCALL, void, PositionDialog_HandleInput, (PositionDialog *self, uint32_t input))
{
    uint32_t frame = (uint32_t)guest_frame();
    uint32_t *slot_this = (uint32_t *)(frame + 0x8);
    uint32_t *slot_arg = (uint32_t *)(frame + 0x10);

    *slot_this = (uint32_t)self;
    *slot_arg = input;

    /* the input object fills the two slots in; their meaning is not worked out yet */
    CALL_THIS(GetVfunc(input, 0x4), input, slot_this, slot_arg);

    if ((uint8_t)VCALL(self, POPUP_HIT_TEST) == 0)
        return;

    for (int i = 0; i < 2; i++) {
        CardView *card = (CardView *)self->cards[i];

        if ((uint8_t)VCALL(card, CARDVIEW_CONTAINS, *slot_this, *slot_arg) == 0)
            continue;

        Cursor_CardObject = (uint32_t)card;
        CALL(CardView_EnableHoverGlow);

        if ((uint8_t)CALL_THIS(GetVfunc(input, 0x2c), input) == 0 &&
            (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) == 0)
            continue;

        card->effect = 1;
        card->effect_timer = 0x100;
        self->dialog.popup.done = 1;
        self->dialog.popup.answer = i;
        CALL_THIS(GetVfunc(input, 0x18), input);
        CALL(Sound_PlayMenu, 1);
    }
}
