#include "../decomp.h"

/* Update a game state flag word (Menu_State/Menu_Cursor) depending on the result of a status check; returns 1 if active, 0 otherwise */
GAME_FN(0x5a0cd0, CDECLCALL, uint32_t, sub_5a0cd0, (void)) {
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
