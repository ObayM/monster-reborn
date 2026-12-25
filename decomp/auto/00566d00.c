#include "../decomp.h"

/* hides the mouse cursor while wanted; when wanted again, only shows it if a screen is there */
GAME_FN(0x566d00, THISCALL, void, Window_HideCursor, (uint8_t *self, uint32_t flag)) {
    uint8_t hide = (uint8_t)flag;
    if (hide == self[0x65]) {
        return;
    }
    self[0x65] = hide;
    if (hide != 0) {
        CALL(Cursor_SetVisible, self, 0);
        return;
    }
    if (Window_Fullscreen != 0 && (uint32_t)CALL(ThreadTable_GetCanvasDisplay) == 0 && (uint32_t)CALL(ThreadTable_GetDisplay) == 0) {
        return;
    }
    CALL(Cursor_SetVisible, self, 1);
}
