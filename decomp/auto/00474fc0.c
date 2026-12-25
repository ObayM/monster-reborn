#include "../types/deck_windows.h"
#include "../types/keys.h"

/* Updates the warning window's buttons and scroll bar, then the panel itself. */
GAME_FN(0x474fc0, THISCALL, uint32_t, WarningWindow_Update, (WarningWindow *self)) {
    uint32_t x = 0;
    uint32_t y = 0;
    CALL(Panel_GetPosition, self, &x, &y);
    self->panel.y = y;
    self->panel.x = x;

    if (self->panel.state == PANEL_OPEN) {
        uint8_t pressed = CALL(Keys_IsPressed, (uint32_t)Game_Instance + 0x410, KEY_CANCEL);
        if (!pressed)
            pressed = VCALL(self->panel.mouse, 0x28);
        if (pressed) {
            if (self->panel.unknown_c8 == 0 && !(uint8_t)VCALL(self, PANEL_IS_ANIMATING)) {
                self->panel.progress = 0;
                self->panel.state = PANEL_CLOSING;
                CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
            }
            CALL(Sound_Play, 0x10000002, 0);
        }

        Button *button = &self->ok;
        for (int32_t i = 0; i < WarningWindow_ButtonCounts[self->panel.page]; i++, button++) {
            int32_t position = FIELD(int32_t, button->pictures.list.names, 4);
            VCALL(button, BUTTON_SET_POS, self->panel.x + position / 1000, self->panel.y + position % 1000);
            VCALL(button, BUTTON_UPDATE);
        }

        int32_t page = self->panel.page;
        int32_t count = WarningWindow_ButtonCounts[page];
        if (count > 0) {
            uint8_t *clicked = &self->ok.clicked;
            for (int32_t i = 0; i < count; i++, clicked += sizeof(Button)) {
                if (*clicked) {
                    FIELD(int32_t, self, 0x2b0 + page * 4) = i;
                    (&self->ok)[i].enabled = 0;
                    self->panel.progress = 0;
                    self->panel.state = PANEL_SWITCHING;
                    CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                    CALL(Sound_Play, 0x10000001, 0);
                    break;
                }
            }
        }
    }

    ScrollBar *scroll = &self->scroll;
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, KEY_RIGHT) && scroll->shown) {
        int32_t value = scroll->value + scroll->unknown_60;
        scroll->value = value >= scroll->maximum ? scroll->maximum : value;
    }
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, KEY_LEFT) && scroll->shown) {
        int32_t value = scroll->value - scroll->unknown_60;
        scroll->value = value <= scroll->minimum ? scroll->minimum : value;
    }
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, KEY_UP) && scroll->shown) {
        int32_t value = scroll->value;
        if (value > scroll->minimum)
            value--;
        scroll->value = value;
    }
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, KEY_DOWN) && scroll->shown) {
        int32_t value = scroll->value;
        if (value < scroll->maximum)
            value++;
        scroll->value = value;
    }

    VCALL(scroll, CONTROL_SET_ORIGIN, self->panel.x + 0x11b, self->panel.y + 0x29);
    VCALL(scroll, 0x34);
    return CALL(Panel_Update, self);
}
