#include "../types/display.h"
#include "../types/win_app.h"

/* Presents a set of rectangles when the subsystem is active; after activation first pumps messages and restores the surfaces */
GAME_FN(0x4a8d90, THISCALL, void, Display_PresentRects, (Display *self, RectList *rects, uint32_t unused)) {
    if (rects == NULL) return;
    WinApp *app = (WinApp *)CALL(ThreadTable_GetApp);
    if (app->busy != 0) return;

    if (self->lost != 0) {
        app = (WinApp *)CALL(ThreadTable_GetApp);
        if ((uint8_t)CALL(WinApp_PumpMessages, app) != 0) {
            CALL(Display_RestoreIfLost, self);
            self->lost = 0;
        }
        return;
    }
    if (CALL(Surface_GetDirectDraw, &self->primary) == 0) return;
    CALL(Display_ShowMenuBar, self);
    int32_t count = rects->count;
    for (int32_t i = 0; i < count; i++) {
        CALL(Display_Present, self, (int32_t *)(rects->work.data + i * 0x10));
    }
}
