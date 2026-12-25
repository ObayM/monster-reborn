#include "../types/display.h"

/* Commits a pending mode change: sets the cooperative level, remakes the primary, clipper and back buffer, and stores the new mode */
GAME_FN(0x4a8a70, THISCALL, void, Display_CreateSurfaces, (Display *display, uint32_t width, uint32_t height, uint32_t fullscreen, uint32_t depth)) {
    uint32_t *ddraw;
    uint32_t result;
    uint8_t go_fullscreen;
    uint8_t palette;
    Surface *primary;
    ComHolder *clipper;

    if (display->changing_mode == 0) return;
    ddraw = (uint32_t *)display->ddraw.com;
    if (ddraw == NULL) return;
    go_fullscreen = (uint8_t)fullscreen;
    if (go_fullscreen == 0) {
        result = CALL_STD(((uint32_t *)*ddraw)[0x50 / 4], ddraw, display->window, 8);
        if (result != 0) return;
    } else {
        result = CALL_STD(((uint32_t *)*ddraw)[0x50 / 4], ddraw, display->window, 0x11);
        if (result != 0) return;
        ddraw = (uint32_t *)display->ddraw.com;
        result = CALL_STD(((uint32_t *)*ddraw)[0x54 / 4], ddraw, width, height, depth);
        if (result != 0) return;
    }
    {
        uint8_t was_fullscreen = display->fullscreen;
        uint8_t changed = (was_fullscreen == go_fullscreen && was_fullscreen == 0) ? 0 : 1;
        display->mode_was_changed |= changed;
    }
    primary = &display->primary;
    display->fullscreen = go_fullscreen;
    /* go_fullscreen already holds the mode; the slot doubles as the create flag for the surfaces */
    *(uint8_t *)&fullscreen = 0;
    result = CALL(Surface_CreatePrimary, primary, &fullscreen, width, height);
    if (result != 0) return;
    clipper = &display->clipper;
    CALL(Clipper_Release, clipper);
    if (go_fullscreen == 0) {
        result = CALL(Clipper_Attach, clipper, primary, display->window);
        if (result != 0) return;
    }
    palette = (uint8_t)(display->primary.format == PIXELS_PALETTE);
    if (palette) display->back.use_dib = 1;
    result = CALL(Surface_CreateBackBuffer, &display->back, primary, &fullscreen);
    if (result != 0) return;
    if (palette) {
        Surface *staging = &display->staging;
        CALL_THIS(((uint32_t *)display->staging.vtbl)[0xe0 / 4], staging, width, height, 0, 1);
    }
    Window_Fullscreen = go_fullscreen;
    result = CALL(ThreadTable_GetApp);
    CALL(Window_UpdateMode, result + 0x14);
    display->changing_mode = 0;
    display->depth = depth;
    display->width = width;
    display->height = height;
}
