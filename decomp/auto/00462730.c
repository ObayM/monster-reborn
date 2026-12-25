#include "../types/panel.h"

/* clears the old button range and rebuilds the deck filter buttons for the current category */
GAME_FN(0x462730, THISCALL, void, SortPanel_BuildButtons, (SortPanel *self))
{
    uint8_t *begin = self->panel.buttons.first;
    uint8_t *end = self->panel.buttons.last;

    CALL(Vector_DestroyRefs, begin, end);
    self->panel.buttons.last = begin;

    for (int32_t i = 0; i < SortPanel_ButtonCounts[self->panel.page]; i++) {
        Button *button = &self->buttons[i];
        uint32_t mouse = CALL(Panel_GetMouse, self);

        uint32_t file = SortPanel_ButtonFiles[self->panel.page * 7 + i];
        CALL(Button_Load, button, file, ADDR(InputRef_Vtable), mouse, 0, 0);

        int32_t px = SortPanel_ButtonPositions[(self->panel.page * 7 + i) * 2] + self->panel.x;
        int32_t py = SortPanel_ButtonPositions[(self->panel.page * 7 + i) * 2 + 1] + self->panel.y;
        VCALL(button, BUTTON_SET_POS, px, py);

        ((ScreenObject *)button)->layer = 0xbba;
        button->enabled = 1;
        CALL(Panel_AddButton, self, button);
    }

    self->chosen = -1;
}
