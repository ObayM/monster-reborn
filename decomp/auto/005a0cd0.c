#include "../types/cursor.h"

/* the menu next to the card under the pointer, 1 while it's open */
GAME_FN(0x5a0cd0, CDECLCALL, uint32_t, Menu_RunAtCursor, (void)) {
    if (CALL(Cursor_IsOnCard) != 0 && (Input_Pressed & INPUT_CANCEL_KEY) == 0) {
        if (CALL(Cursor_HasMoved) != 0 || (Menu_State & 1) == 0) {
            Menu_Cursor = Menu_Cursor & 0xff00;
            CALL(Pointer_HideAction);
            CALL(Menu_Refresh);
        }
        CALL(Cursor_Remember);
        if ((Menu_State & 1) != 0) {
            if (CALL(Menu_Step) != 0) {
                uint8_t *state = (uint8_t *)&Menu_State;
                *state = *state | 4;
                return 1;
            }
        } else {
            Menu_Cursor = Menu_Cursor & 0xff00;
            CALL(Pointer_HideAction);
        }
        return 1;
    }
    Menu_State = Menu_State & 0xfffe;
    Menu_Cursor = Menu_Cursor & 0xff00;
    CALL(Pointer_HideAction);
    return 0;
}
