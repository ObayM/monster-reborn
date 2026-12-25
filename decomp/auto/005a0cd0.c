#include "../decomp.h"

/* the menu next to the card under the pointer, 1 while it's open */
GAME_FN(0x5a0cd0, CDECLCALL, uint32_t, Menu_RunAtCursor, (void)) {
    if (CALL(Cursor_IsOnCard) != 0 && (GAME_VAR(uint8_t, Input_Pressed) & 2) == 0) {
        if (CALL(Cursor_HasMoved) != 0 || (GAME_VAR(uint8_t, Menu_State) & 1) == 0) {
            GAME_VAR(uint16_t, Menu_Cursor) = GAME_VAR(uint16_t, Menu_Cursor) & 0xff00;
            CALL(Pointer_HideAction);
            CALL(Menu_Refresh);
        }
        CALL(Cursor_Remember);
        if ((GAME_VAR(uint8_t, Menu_State) & 1) != 0) {
            if (CALL(Menu_Step) != 0) {
                GAME_VAR(uint8_t, Menu_State) = GAME_VAR(uint8_t, Menu_State) | 4;
                return 1;
            }
        } else {
            GAME_VAR(uint16_t, Menu_Cursor) = GAME_VAR(uint16_t, Menu_Cursor) & 0xff00;
            CALL(Pointer_HideAction);
        }
        return 1;
    }
    GAME_VAR(uint16_t, Menu_State) = GAME_VAR(uint16_t, Menu_State) & 0xfffe;
    GAME_VAR(uint16_t, Menu_Cursor) = GAME_VAR(uint16_t, Menu_Cursor) & 0xff00;
    CALL(Pointer_HideAction);
    return 0;
}
