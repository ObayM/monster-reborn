#include "../decomp.h"

GAME_FN(0x566d00, THISCALL, void, Window_HideCursor, (uint8_t *self, uint32_t flag)) {
    uint8_t v = (uint8_t)flag;
    if (v == self[0x65]) {
        return;
    }
    self[0x65] = v;
    if (v != 0) {
        CALL(Cursor_SetVisible, self, 0);
        return;
    }
    if (GAME_VAR(uint8_t, Window_Fullscreen) != 0) {
        if ((uint32_t)CALL(ThreadTable_FindCurrent_494620) == 0) {
            if ((uint32_t)CALL(ThreadTable_FindCurrent_494470) == 0) {
                return;
            }
        }
    }
    CALL(Cursor_SetVisible, self, 1);
}
