#include "../types/win_app.h"

/* The screen whose surfaces are canvases, not DirectDraw surfaces. */
GAME_FN(0x494620, CDECLCALL, uint32_t, ThreadTable_GetCanvasDisplay, (void)) {
    ThreadSlot *slot = (ThreadSlot *)(uintptr_t)ThreadTable_First;
    uint32_t tid = WIN32(GetCurrentThreadId);
    uint32_t result = 0;
    CALL(Lockable_Enter, (uint8_t *)ADDR(ThreadTable_Lock));
    ThreadSlot *end = (ThreadSlot *)(uintptr_t)ThreadTable_Last;
    while (slot != end) {
        ThreadEntry *entry = slot->entry;
        if (entry->thread_id == tid) {
            result = (uint32_t)entry->canvas_display;
            break;
        }
        slot += 1;
    }
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
    return result;
}
