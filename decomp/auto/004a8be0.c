#include "../decomp.h"

/* Apply pending settings from a config object to the global state; returns 1 if nothing to do, else 0 */
GAME_FN(0x4a8be0, THISCALL, uint32_t, Display_FinishModeChange, (uint8_t *self)) {
    if (FIELD(uint32_t, self, 0x8) == 0) {
        return 1;
    }
    if (FIELD(uint8_t, self, 0x1c) != 0) {
        return 1;
    }
    if (FIELD(uint8_t, self, 0x1d) != 0) {
        WIN32(Sleep, 0x1f4);
    }
    CALL(Display_ReadColorDepth);
    {
        uint32_t o = CALL(ThreadTable_GetApp);
        uint32_t flag = (FIELD(uint8_t, self, 0xc) == 0) ? 1 : 0;
        CALL(Cursor_SetVisible, o + 0x14, flag);
    }
    {
        uint32_t o = CALL(ThreadTable_GetApp);
        uint32_t a = FIELD(uint32_t, self, 0x10);
        uint32_t b = FIELD(uint32_t, self, 0x14);
        CALL(Window_SetSize, o + 0x14, a, b);
    }
    CALL(ThreadTable_GetApp);
    Window_Fullscreen = FIELD(uint8_t, self, 0xc);
    {
        uint32_t o = CALL(ThreadTable_GetApp);
        CALL(Window_UpdateMode, o + 0x14);
    }
    CALL(Surface_RestoreAll);
    CALL(Palette_BuildNearest);
    return 0;
}
