#include "../types/win_app.h"

/* removes the record whose app is key from the locked table, shifting the later records down
 * and letting go of the vacated tail */
GAME_FN(0x4944d0, CDECLCALL, uint32_t, ThreadTable_RemoveApp, (uint32_t key)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    ThreadSlot *slot = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_First));
    ThreadSlot *end = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last));
    while (slot != end) {
        ThreadEntry *entry = slot->entry;
        if (entry->app == (WinApp *)key) {
            if (entry->thread_id == tid) {
                entry->thread_id = 0;
            }
            end = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last));
            for (ThreadSlot *dst = slot + 1; dst != end; dst++) {
                ThreadSlot *prev = dst - 1;
                if (prev->entry == dst->entry) {
                    prev->owns = dst->owns;
                    dst->owns = 0;
                } else {
                    if (prev->owns) CALL(Mem_Free, prev->entry);
                    prev->owns = dst->owns;
                    dst->owns = 0;
                    prev->entry = dst->entry;
                }
            }
            end = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last));
            if ((end - 1)->owns) CALL(Mem_Free, (end - 1)->entry);
            end = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last)) - 1;
            GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last)) = end;
        } else {
            slot++;
        }
    }
    return CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}
