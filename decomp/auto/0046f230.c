#include "../types/deck_card_info.h"
#include "../types/game_mouse.h"

/* Ticks the detail panel's scroll bar, turns wheel movement into page scrolling,
 * and starts the card turn animation when the shown card changes */
GAME_FN(0x46f230, THISCALL, uint32_t, DeckCardInfo_Update, (DeckCardInfo *self)) {
    ThinScrollBar *scroll = &self->scroll;
    CALL_THIS(*(uint32_t *)(scroll->control.vtbl + 0x34), scroll);

    GameMouse *mouse = Mouse_Object;
    int32_t values[2] = {0, 0};
    CALL_THIS(*(uint32_t *)(mouse->vtbl + 4), mouse, &values[0], &values[1]);

    if (values[0] < 0xe0 || FIELD(uint32_t, DeckTable_Current, 0xbf4) != 0) {
        mouse = Mouse_Object;
        int32_t direction = (int32_t)CALL_THIS(*(uint32_t *)(mouse->vtbl + 0x44), mouse);
        if (direction > 0) {
            if (scroll->enabled) {
                int32_t value = scroll->value - scroll->page;
                if (value <= scroll->min) value = scroll->min;
                scroll->value = value;
            }
        } else if (direction < 0) {
            if (scroll->enabled) {
                int32_t value = scroll->page + scroll->value;
                if (value >= scroll->max) value = scroll->max;
                scroll->value = value;
            }
        }
    }

    int32_t shown_card = self->info.shown_card;
    if (shown_card != self->info.card) {
        self->previous_card = shown_card;
        int32_t state = self->turn_state;
        switch (state) {
        case 0:
            self->turn_state = 1;
            self->turn_time = 0xf0;
            return 0;
        case 2:
            self->turn_state = 3;
            self->turn_time = 0x100;
            return 2;
        default:
            self->turn_state = 1;
            self->turn_time = 0;
            return state;
        }
    }
    return shown_card;
}
