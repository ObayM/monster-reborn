#include "../types/win_app.h"

/* clears the display of this thread's record when it shows the given one */
GAME_FN(0x494410, CDECLCALL, uint32_t, ThreadTable_ClearDisplay, (uint32_t key)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    for (ThreadSlot *slot = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_First));
         slot != GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last)); slot++) {
        ThreadEntry *entry = slot->entry;
        if (entry->thread_id == tid && entry->display == (void *)key) {
            entry->display = NULL;
        }
    }
    return CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}
