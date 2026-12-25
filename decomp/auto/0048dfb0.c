#include "../types/keys.h"
#include "../types/tutorial.h"

/* direction keys step the cursor, confirm with nothing chosen yet steps onto the first item */
GAME_FN(0x48dfb0, THISCALL, void, TutorialMenu_HandleKeys, (TutorialMenu *self)) {
    int32_t count;
    int32_t item;

    if ((uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_UP)
        || (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_DOWN)
        || (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_RIGHT)
        || (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_LEFT)
        || (self->selected < 0
            && (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_CONFIRM))) {
        count = self->item_count + 1;
        item = self->selected;
        if ((uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_UP)
            || (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_LEFT)) {
            item -= (item > 0);
        } else if ((uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_DOWN)
            || (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_RIGHT)) {
            count--;
            item += (item < count);
        }
        if (item < 0)
            item = 0;
        CALL(TutorialMenu_MoveCursorToItem, self, item);
    }
}
