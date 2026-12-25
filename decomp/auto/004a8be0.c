#include "../types/display.h"

/* Applies a finished mode change to the window; returns 1 when there was nothing to do */
GAME_FN(0x4a8be0, THISCALL, uint32_t, Display_FinishModeChange, (Display *self)) {
    if (self->ddraw.com == 0) return 1;
    if (self->changing_mode != 0) return 1;
    if (self->mode_was_changed != 0) WIN32(Sleep, 0x1f4);
    CALL(Display_ReadColorDepth);

    uint32_t app = CALL(ThreadTable_GetApp);
    CALL(Cursor_SetVisible, app + 0x14, self->fullscreen == 0);

    app = CALL(ThreadTable_GetApp);
    CALL(Window_SetSize, app + 0x14, self->width, self->height);

    CALL(ThreadTable_GetApp);
    Window_Fullscreen = self->fullscreen;

    app = CALL(ThreadTable_GetApp);
    CALL(Window_UpdateMode, app + 0x14);

    CALL(Surface_RestoreAll);
    CALL(Palette_BuildNearest);
    return 0;
}
