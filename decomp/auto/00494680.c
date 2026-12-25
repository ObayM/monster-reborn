#include "../decomp.h"

/* look up the current thread's entry in the thread table (under lock) and return its first field, or 0 */
GAME_FN(0x494680, CDECLCALL, uint32_t, ThreadTable_GetApp, (void)) {
    uint32_t result = 0;
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    uint32_t slot = ThreadTable_First;
    uint32_t thread_id = WIN32(GetCurrentThreadId);
    uint32_t last = ThreadTable_Last;
    if (slot != last) {
        for (;;) {
            uint32_t entry = FIELD(uint32_t, slot, 4);
            if (FIELD(uint32_t, entry, 0x10) == thread_id) {
                result = FIELD(uint32_t, entry, 0);
                break;
            }
            slot += 8;
            if (slot == last) {
                CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
                return 0;
            }
        }
    }
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
    return result;
}
