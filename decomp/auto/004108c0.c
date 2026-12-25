#include "../types/game.h"

/* drops and rebuilds the display surfaces for the chosen mode, then updates the display menu */
GAME_FN(0x4108c0, THISCALL, uint32_t, Game_ApplyDisplayMode, (Game *self, uint32_t mode)) {
    Display *display = &self->display;

    CALL(Display_ReleaseSurfaces, display);

    switch (mode) {
    default:
        CALL(Display_CreateSurfaces, display, 0x320, 0x258, 1, 0x10);
        /* fall through */
    case 0x18:
        CALL(Display_CreateSurfaces, display, 0x320, 0x258, 1, 0x18);
        /* fall through */
    case 0x20:
        CALL(Display_CreateSurfaces, display, 0x320, 0x258, 1, 0x20);
        /* fall through */
    case 0:
        CALL(Display_CreateSurfaces, display, 0x320, 0x258, 0, 0);
        break;
    }

    CALL(Display_FinishModeChange, display);
    uint8_t fullscreen = (uint8_t)CALL(Display_IsFullscreen, display);
    uint32_t selection = CALL_THIS(0x4a8d80, display);
    if (fullscreen == 0) {
        selection = 0;
    }
    Config_DisplayMode = selection;
    return CALL_THIS(AT_MainWindow_CheckDisplayMenu, self->main_window, selection);
}
