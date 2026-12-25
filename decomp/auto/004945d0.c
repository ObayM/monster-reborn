#include "../types/win_app.h"

/* clears the object pointer of every registered entry that matches the given value, under the lock */
GAME_FN(0x4945d0, CDECLCALL, uint32_t, ThreadTable_ClearThreadObject, (uint32_t value)) {
    WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, (uint8_t *)ADDR(ThreadTable_Lock));
    for (ThreadSlot *slot = (ThreadSlot *)(uintptr_t)ThreadTable_First;
         slot != (ThreadSlot *)(uintptr_t)ThreadTable_Last; slot += 1) {
        ThreadEntry *entry = slot->entry;
        if (entry->object == (void *)(uintptr_t)value) {
            entry->object = NULL;
        }
    }
    return CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}
