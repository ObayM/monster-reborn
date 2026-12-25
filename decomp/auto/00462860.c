#include "../types/game.h"
#include "../types/keys.h"
#include "../types/panel.h"

/* follows the panel, closes it or takes a sort button's click while it is open, then moves the pointer by keys */
GAME_FN(0x462860, THISCALL, uint32_t, SortPanel_Update, (SortPanel *self)) {
    uint32_t x = 0, y = 0;
    CALL(Panel_GetPosition, self, &x, &y);
    self->panel.y = y;
    int32_t state = self->panel.state;
    self->panel.x = x;

    if (state == PANEL_OPEN) {
        Game *game = (Game *)Game_Instance;
        uint32_t close = (uint8_t)CALL(Keys_IsPressed, game->keys, KEY_CANCEL) != 0;
        if (!close) {
            close = (uint8_t)VCALL(self->panel.mouse, MOUSE_IS_PRESSED1) != 0;
        }
        if (close) {
            if (!self->panel.unknown_c8 && !(uint8_t)VCALL(self, PANEL_IS_ANIMATING)) {
                self->panel.progress = 0;
                self->panel.state = PANEL_CLOSING;
                CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
            }
            CALL(Sound_Play, 0x10000002, 0);
        }

        uint32_t page = self->panel.page;
        for (int32_t i = 0; i < SortPanel_ButtonCounts[page]; i++) {
            Button *button = &self->buttons[i];
            const int32_t *spot = &SortPanel_ButtonPositions[(page * 7 + i) * 2];
            VCALL(button, BUTTON_SET_POS, spot[0] + self->panel.x, spot[1] + self->panel.y);
            VCALL(button, BUTTON_UPDATE);
            page = self->panel.page;
        }

        page = self->panel.page;
        int32_t count = SortPanel_ButtonCounts[page];
        for (int32_t i = 0; i < count; i++) {
            if (self->buttons[i].clicked) {
                FIELD(uint32_t, self, 0x668 + page * 4) = i;
                self->panel.progress = 0;
                self->panel.state = PANEL_SWITCHING;
                CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                CALL(Sound_Play, 0x10000001, 0);
                break;
            }
        }
    }

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_DOWN)) {
        CALL(Panel_PointAtNextButton, self);
    } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT)) {
        CALL(Panel_PointAtNextButton, self);
    }
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_UP)) {
        CALL(Panel_PointAtPrevButton, self);
    } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT)) {
        CALL(Panel_PointAtPrevButton, self);
    }

    CALL(Panel_Update, self);
    return CALL(DeckTable_ApplySort, DeckTable_Current);
}
