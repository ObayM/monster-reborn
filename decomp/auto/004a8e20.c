#include "../decomp.h"

/* per-frame update step: clears flag 0x230, then either finishes a pending state or runs the normal update chain */
GAME_FN(0x4a8e20, THISCALL, void, Display_Update, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    uint32_t p;
    FIELD(uint8_t, self, 0x230) = 0;
    p = CALL(ThreadTable_GetApp);
    if (FIELD(uint8_t, p, 0x80) != 0) {
        return;
    }
    if (FIELD(uint8_t, self, 0x1e0) == 0) {
        if (CALL(Surface_GetDirectDraw, self + 0x20) == 0) {
            return;
        }
        if ((arg2 & 0xff) != 0) {
            uint32_t ebp, edi, r;
            CALL(HookList_Draw, self + 0x1bc, self);
            ebp = self + 0x1d4;
            if ((CALL(HookList_IsEmpty, ebp) & 0xff) == 0) {
                edi = self + 0x120;
                r = CALL(Surface_GetDC, edi);
                if (r != 0) {
                    CALL(HookList_DrawGdi, ebp, r);
                    CALL(Surface_ReleaseDC, edi);
                }
            }
            CALL(HookList_Draw, self + 0x1c8, self);
        }
        CALL(Display_ApplyFade, self, FIELD(uint32_t, self, 0x1a8));
        CALL(Display_ShowMenuBar, self);
        CALL(Display_Present, self, arg1);
    } else {
        p = CALL(ThreadTable_GetApp);
        if ((CALL(WinApp_PumpMessages, p) & 0xff) == 0) {
            return;
        }
        CALL(Display_RestoreIfLost, self);
        FIELD(uint8_t, self, 0x1e0) = 0;
    }
}
