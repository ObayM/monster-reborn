#include "../types/win_app.h"

/* set the value at +0xc of the thread-table entry matching the current thread id */
GAME_FN(0x494350, CDECLCALL, uint32_t, ThreadTable_SetThreadObject, (uint32_t value)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, (uint8_t *)ADDR(ThreadTable_Lock));
    ThreadSlot *slot = (ThreadSlot *)(uintptr_t)ThreadTable_First;
    ThreadSlot *end = (ThreadSlot *)(uintptr_t)ThreadTable_Last;
    for (; slot != end; slot++) {
        ThreadEntry *entry = slot->entry;
        if (entry->thread_id == tid) {
            entry->object = (void *)(uintptr_t)value;
            break;
        }
    }
    return CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}
