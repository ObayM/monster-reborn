#include "../types/win_app.h"

/* records the current thread id for an app in a registry list, creating the entry if it is missing */
GAME_FN(0x4942c0, CDECLCALL, void, ThreadTable_AddApp, (WinApp *app)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    ThreadSlot *slot = (ThreadSlot *)(uintptr_t)ThreadTable_First;
    ThreadSlot *end = (ThreadSlot *)(uintptr_t)ThreadTable_Last;
    while (slot != end) {
        ThreadEntry *entry = slot->entry;
        if (entry->app == app) {
            if (entry->thread_id == 0) {
                entry->thread_id = tid;
            }
            CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
            return;
        }
        slot++;
    }
    ThreadEntry *new_entry = (ThreadEntry *)(uintptr_t)CALL(Mem_Alloc, sizeof(ThreadEntry));
    new_entry->display = NULL;
    new_entry->canvas_display = NULL;
    new_entry->object = NULL;
    new_entry->app = app;
    new_entry->thread_id = tid;
    CALL(ThreadTable_PushEntry, ADDR(ThreadTable_Entries), new_entry);
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}
