#include "../types/deck_windows.h"

/* per-tick update of the question window: a click or the cancel key plays a sound and starts closing,
 * the buttons are laid out and polled, then the panel runs its own update */
GAME_FN(0x4739a0, THISCALL, uint32_t, QuestionWindow_Update, (QuestionWindow *self)) {
    uint32_t x = 0, y = 0;
    int32_t state;

    CALL(Panel_GetPosition, self, &x, &y);
    self->panel.y = y;
    state = self->panel.state;
    self->panel.x = x;

    if (state == PANEL_OPEN) {
        uint32_t pressed = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)((uint32_t)Game_Instance + 0x410), 0x14);
        if (pressed == 0) {
            uint8_t *mouse = (uint8_t *)self->panel.mouse;
            pressed = (uint8_t)CALL_THIS((*(uint32_t **)mouse)[10], mouse);
        }
        if (pressed != 0) {
            if (self->panel.unknown_c8 == 0 && (uint8_t)VCALL(self, PANEL_IS_ANIMATING) == 0) {
                self->panel.progress = 0;
                self->panel.state = PANEL_CLOSING;
                CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
            }
            CALL(Sound_Play, 0x10000002, 0);
        }

        {
            int32_t count = QuestionWindow_ButtonCounts[self->kind];
            int32_t i = 0;
            Button *button = self->buttons;
            while (i < count) {
                uint8_t *names = (uint8_t *)button->pictures.list.names;
                int32_t packed = *(int32_t *)(names + 4);
                int32_t button_x = packed / 1000;
                int32_t button_y = packed % 1000;
                VCALL(button, BUTTON_SET_POS, button_x + self->panel.x, button_y + self->panel.y);
                VCALL(button, BUTTON_UPDATE);
                i++;
                button++;
                count = QuestionWindow_ButtonCounts[self->kind];
            }
        }

        {
            int32_t count = QuestionWindow_ButtonCounts[self->kind];
            if (count > 0) {
                int32_t i = 0;
                while (self->buttons[i].clicked == 0) {
                    i++;
                    if (i >= count) break;
                }
                if (i < count) {
                    (&self->chosen)[self->panel.page] = i;
                    self->panel.progress = 0;
                    self->panel.state = PANEL_SWITCHING;
                    CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                    CALL(Sound_Play, 0x10000001, 0);
                }
            }
        }
    }

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 4) != 0)
        CALL(Panel_PointAtNextButton, self);
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 3) != 0)
        CALL(Panel_PointAtPrevButton, self);
    return CALL(Panel_Update, self);
}
