#include "../types/card_view.h"
#include "../types/game_mouse.h"
#include "../types/help_tip.h"
#include "../types/keys.h"

/* Counts the tip's timer up and shows or hides the help text for the card under the cursor */
GAME_FN(0x45e3d0, THISCALL, uint32_t, HelpTip_Update, (HelpTip *tip)) {
    int32_t time = tip->time;
    tip->time = (int32_t)((uint32_t)time + (time < 0x100 ? 4u : 0u));

    CardView *card = (CardView *)Cursor_CardObject;
    if (card == NULL || CardView_HoverGlow != 0) {
        tip->shown = -1;
        Hint_Wanted = -1;
        return 0xffffffffu;
    }

    uint32_t spot_address = CALL(CardView_GetSpot, card, (uint16_t *)((uint8_t *)guest_frame() + 0xa));
    uint16_t card_spot = *(uint16_t *)(uintptr_t)spot_address;

    int32_t shown = tip->shown;
    if (shown >= 0) {
        if (shown != Hint_Wanted) {
            tip->shown = -1;
            Hint_Wanted = -1;
            return 0xffffffffu;
        }
        uint16_t changed = (uint16_t)(tip->spot ^ card_spot);
        if ((changed & 0x3f) != 0) {
            tip->shown = -1;
            Hint_Wanted = -1;
            return 0xffffffffu;
        }
        if ((changed & 0x3fc0) != 0) {
            tip->shown = -1;
            Hint_Wanted = -1;
            return 0xffffffffu;
        }
        Hint_Wanted = -1;
        return ((uint32_t)shown & 0xffff0000u) | (uint32_t)changed;
    }

    int32_t wanted = Hint_Wanted;
    if (wanted < 0) {
        Hint_Wanted = -1;
        return (uint32_t)wanted;
    }
    if (wanted != 9) {
        uint8_t seats = (uint8_t)(Duel_Seats ^ (uint8_t)card_spot);
        if (seats & 1) {
            Hint_Wanted = -1;
            return (uint32_t)wanted;
        }
    }

    if ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_PRESSED2) == 0) {
        uint32_t confirm = CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM);
        if ((uint8_t)confirm == 0) {
            Hint_Wanted = -1;
            return confirm;
        }
    }

    tip->spot = card_spot;
    int32_t result = Hint_Wanted;
    tip->shown = result;
    tip->time = 0;
    Hint_Wanted = -1;
    return (uint32_t)result;
}
