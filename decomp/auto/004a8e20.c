#include "../types/display.h"
#include "../types/win_app.h"

/* Draws the frame through the hook lists and presents it, or waits while the screen is lost */
GAME_FN(0x4a8e20, THISCALL, void, Display_Update, (Display *self, int32_t *rects, uint32_t draw_hooks)) {
    self->menu_shown = 0;
    WinApp *app = (WinApp *)CALL(ThreadTable_GetApp);
    if (app->busy != 0) return;
    if (self->lost != 0) {
        app = (WinApp *)CALL(ThreadTable_GetApp);
        if ((uint8_t)CALL(WinApp_PumpMessages, app) == 0) return;
        CALL(Display_RestoreIfLost, self);
        self->lost = 0;
        return;
    }
    if (CALL(Surface_GetDirectDraw, &self->primary) == 0) return;
    if ((draw_hooks & 0xff) != 0) {
        CALL(HookList_Draw, &self->before_dc, self);
        if ((CALL(HookList_IsEmpty, &self->dc_painters) & 0xff) == 0) {
            uint32_t dc = CALL(Surface_GetDC, &self->back);
            if (dc != 0) {
                CALL(HookList_DrawGdi, &self->dc_painters, dc);
                CALL(Surface_ReleaseDC, &self->back);
            }
        }
        CALL(HookList_Draw, &self->after_dc, self);
    }
    CALL(Display_ApplyFade, self, self->fade_level);
    CALL(Display_ShowMenuBar, self);
    CALL(Display_Present, self, rects);
}
