#include "../types/win_app.h"

/* sets the display of the record for the current thread, under a lock */
GAME_FN(0x4943b0, CDECLCALL, void, ThreadTable_SetDisplay, (uint32_t value)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    ThreadSlot *slot = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_First));
    ThreadSlot *end = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last));
    for (; slot != end; slot++) {
        ThreadEntry *entry = slot->entry;
        if (entry->thread_id == tid) {
            entry->display = (void *)value;
            break;
        }
    }
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}
