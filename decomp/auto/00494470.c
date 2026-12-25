#include "../types/win_app.h"

/* looks up the entry for the current thread in the locked table and returns its display, or 0 if not found */
GAME_FN(0x494470, CDECLCALL, uint32_t, ThreadTable_GetDisplay, (void)) {
    ThreadSlot *slot = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_First));
    uint32_t tid = WIN32(GetCurrentThreadId);
    uint32_t result = 0;
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    ThreadSlot *end = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last));
    if (slot != end) {
        for (;;) {
            ThreadEntry *entry = slot->entry;
            if (entry->thread_id == tid) {
                result = (uint32_t)entry->display;
                break;
            }
            slot++;
            if (slot == end) {
                CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
                return 0;
            }
        }
    }
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
    return result;
}
