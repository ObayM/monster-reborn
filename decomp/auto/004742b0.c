#include "../types/deck_windows.h"

/* how many buttons the window's current kind and page shows, from a table of button counts */
static int32_t NoticeWindow_ButtonCount(NoticeWindow *self)
{
    uint32_t slot = self->panel.page + self->kind * 4u;
    return *(int32_t *)(uintptr_t)(ADDR(NoticeWindow_ButtonCounts) + slot * 4u);
}

/* per-frame update: refreshes timestamps, runs the "state 2" slot update pass, and invokes subsystem hooks */
GAME_FN(0x4742b0, THISCALL, uint32_t, NoticeWindow_Update, (NoticeWindow *self))
{
    uint32_t x = 0, y = 0;

    CALL(Panel_GetPosition, self, &x, &y);
    self->panel.y = y;
    self->panel.x = x;

    if (self->panel.state == PANEL_OPEN) {
        uint32_t confirmed;

        if ((CALL(Keys_IsPressed, (uint8_t *)Game_Instance + 0x410, 0x14) & 0xff) != 0) {
            confirmed = 1;
        } else {
            confirmed = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self->panel.mouse, 0), 0x28),
                                  self->panel.mouse) & 0xff;
        }

        if (confirmed != 0) {
            if (self->panel.unknown_c8 == 0) {
                if ((VCALL(self, PANEL_IS_ANIMATING) & 0xff) == 0) {
                    self->panel.progress = 0;
                    self->panel.state = PANEL_CLOSING;
                    CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                }
            }
            CALL(Sound_Play, 0x10000002, 0);
        }

        int32_t count = NoticeWindow_ButtonCount(self);
        if (count > 0) {
            Button *button = &self->ok;
            int32_t i = 0;
            do {
                int32_t packed = *(int32_t *)(uintptr_t)(button->pictures.list.names + 4);
                VCALL(button, BUTTON_SET_POS, packed / 1000 + self->panel.x, packed % 1000 + self->panel.y);
                VCALL(button, BUTTON_UPDATE);
                button++;
                i++;
                count = NoticeWindow_ButtonCount(self);
            } while (i < count);
        }

        count = NoticeWindow_ButtonCount(self);
        if (count > 0) {
            Button *button = &self->ok;
            int32_t i = 0;
            for (;;) {
                if (button->clicked) {
                    *(uint32_t *)(self->unknown_1b8 + self->panel.page * 4u) = i;
                    self->panel.progress = 0;
                    self->panel.state = PANEL_SWITCHING;
                    CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                    CALL(Sound_Play, 0x10000001, 0);
                    break;
                }
                i++;
                button++;
                if (i >= count) break;
            }
        }
    }

    if ((CALL(Keys_IsPressed, Keys_Object, 4) & 0xff) != 0)
        CALL(Panel_PointAtNextButton, self);
    if ((CALL(Keys_IsPressed, Keys_Object, 3) & 0xff) != 0)
        CALL(Panel_PointAtPrevButton, self);
    return CALL(Panel_Update, self);
}
