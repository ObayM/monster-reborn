#include "../types/win_app.h"

/* the game keeps the table's ends as plain words; these reach them as slot pointers */
static ThreadSlot *Table_First(void) {
    return GAME_VAR(ThreadSlot *, ADDR(ThreadTable_First));
}

static ThreadSlot *Table_Last(void) {
    return GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last));
}

static void Table_SetLast(ThreadSlot *last) {
    GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last)) = last;
}

static WinApp *App_From_Key(uint32_t key) {
    return (WinApp *)key;
}

/* removes the record whose app is key from the locked table, shifting the later records down
 * and letting go of the vacated tail */
GAME_FN(0x4944d0, CDECLCALL, uint32_t, ThreadTable_RemoveApp, (uint32_t key)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    ThreadSlot *slot = Table_First();
    ThreadSlot *end = Table_Last();
    while (slot != end) {
        ThreadEntry *entry = slot->entry;
        if (entry->app != App_From_Key(key)) {
            slot++;
            continue;
        }
        if (entry->thread_id == tid) {
            entry->thread_id = 0;
        }
        end = Table_Last();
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
        end = Table_Last();
        if ((end - 1)->owns) CALL(Mem_Free, (end - 1)->entry);
        Table_SetLast(Table_Last() - 1);
        end = Table_Last();
    }
    return CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}
