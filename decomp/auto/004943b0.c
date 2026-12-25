#include "../decomp.h"

/* sets field at +4 of the per-thread record matching the current thread id, under a lock */
GAME_FN(0x4943b0, CDECLCALL, void, ThreadTable_SetDisplay, (uint32_t value)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, 0x5f34a8);
    uint32_t cur = ThreadTable_First;
    uint32_t end = ThreadTable_Last;
    if (cur != end) {
        for (;;) {
            uint32_t rec = FIELD(uint32_t, cur, 4);
            if (FIELD(uint32_t, rec, 0x10) == tid) {
                FIELD(uint32_t, FIELD(uint32_t, cur, 4), 4) = value;
                break;
            }
            cur += 8;
            if (cur == end) {
                CALL(Lockable_Leave, 0x5f34a8);
                return;
            }
        }
    }
    CALL(Lockable_Leave, 0x5f34a8);
}
