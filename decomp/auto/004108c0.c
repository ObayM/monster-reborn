#include "../decomp.h"

/* resets the embedded object at +0xc, applies/advances the display mode sequence, then updates the selected menu item */
GAME_FN(0x4108c0, THISCALL, uint32_t, Game_ApplyDisplayMode, (uint8_t *self, uint32_t mode)) {
    uint8_t *sub = self + 0xc;
    uint8_t ok;
    uint32_t sel;

    CALL(Display_ReleaseSurfaces, sub);

    switch (mode) {
    default:
        CALL(Display_CreateSurfaces, sub, 0x320, 0x258, 1, 0x10);
        /* fall through */
    case 0x18:
        CALL(Display_CreateSurfaces, sub, 0x320, 0x258, 1, 0x18);
        /* fall through */
    case 0x20:
        CALL(Display_CreateSurfaces, sub, 0x320, 0x258, 1, 0x20);
        /* fall through */
    case 0:
        CALL(Display_CreateSurfaces, sub, 0x320, 0x258, 0, 0);
        break;
    }

    CALL(Display_FinishModeChange, sub);
    ok = (uint8_t)CALL(Display_IsFullscreen, sub);
    sel = CALL_THIS(0x4a8d80, sub);
    if (ok == 0) {
        sel = 0;
    }
    Config_DisplayMode = sel;
    return CALL_THIS(AT_MainWindow_CheckDisplayMenu, self + 0x240, sel);
}
