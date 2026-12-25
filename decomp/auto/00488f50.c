#include "../types/keys.h"
#include "../types/screen.h"

/* moves the title menu's cursor with the arrow keys, and acts on the confirm key */
static int key_pressed(TitleScreen *self, uint32_t key)
{
    return (uint8_t)CALL(Keys_IsPressed, self->screen.game + 0x410, key);
}

GAME_FN(0x488f50, THISCALL, void, TitleScreen_HandleArrowKeys, (TitleScreen *self)) {
    int32_t choice;
    uint32_t state;

    if (!key_pressed(self, KEY_UP) && !key_pressed(self, KEY_DOWN) &&
        !key_pressed(self, KEY_RIGHT) && !key_pressed(self, KEY_LEFT)) {
        if (self->choice >= 0) return;
        if (!key_pressed(self, KEY_CONFIRM)) return;
    }
    state = self->state;
    if (state == 2 || state == 3) {
        choice = self->choice;
        if (state != 2) choice -= 5;
        if (key_pressed(self, KEY_UP)) {
            choice--;
        } else if (key_pressed(self, KEY_DOWN)) {
            choice += (choice < 4);
        }
        if (choice < 0) choice = 0;
        CALL(TitleScreen_MoveCursorToItem, self, self->state, choice);
        return;
    }

    if (state == 8) {
        choice = self->choice;
        if (key_pressed(self, KEY_UP) || key_pressed(self, KEY_LEFT)) {
            choice -= (choice > 0);
            if (choice == 7) {
                if ((int32_t)CALL(Trunk_HasOlderCards) == 0) {
                    CALL(TitleScreen_MoveCursorToItem, self, self->state, 6);
                    return;
                }
                CALL(TitleScreen_MoveCursorToItem, self, self->state, choice);
                return;
            }
        } else if (key_pressed(self, KEY_DOWN) || key_pressed(self, KEY_RIGHT)) {
            choice += (choice < 9);
            if (choice == 7) {
                if ((int32_t)CALL(Trunk_HasOlderCards) == 0) choice++;
            }
        }
        if (choice < 0) {
            CALL(TitleScreen_MoveCursorToItem, self, self->state, 9);
            return;
        }
        CALL(TitleScreen_MoveCursorToItem, self, self->state, choice);
        return;
    }

    if (state == 4) {
        choice = self->choice;
        if (key_pressed(self, KEY_LEFT)) {
            CALL(TitleScreen_MoveCursorToItem, self, self->state, 0);
            return;
        }
        if (key_pressed(self, KEY_RIGHT)) {
            CALL(TitleScreen_MoveCursorToItem, self, self->state, 1);
            return;
        }
        if (choice < 0) choice = 10;
        CALL(TitleScreen_MoveCursorToItem, self, self->state, choice);
        return;
    }
}
