#include "../decomp.h"

/* look up the current thread's entry in the thread table (under lock) and return its first field, or 0 */
GAME_FN(0x494680, CDECLCALL, uint32_t, ThreadTable_GetApp, (void)) {
    uint32_t result = 0;
    CALL(Lockable_Enter, 0x5f34a8);
    uint32_t cur = ThreadTable_First;
    uint32_t tid = WIN32(GetCurrentThreadId);
    uint32_t end = ThreadTable_Last;
    if (cur != end) {
        for (;;) {
            uint32_t entry = FIELD(uint32_t, cur, 4);
            if (FIELD(uint32_t, entry, 0x10) == tid) {
                result = FIELD(uint32_t, FIELD(uint32_t, cur, 4), 0);
                break;
            }
            cur += 8;
            if (cur == end) {
                CALL(Lockable_Leave, 0x5f34a8);
                return 0;
            }
        }
    }
    CALL(Lockable_Leave, 0x5f34a8);
    return result;
}
