#include "../decomp.h"

/* records the current thread id for an object keyed by param in a registry list, creating the entry if it is missing */
GAME_FN(0x4942c0, CDECLCALL, void, ThreadTable_AddApp, (uint32_t key)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, 0x5f34a8);
    uint32_t cur = ThreadTable_First;
    uint32_t end = ThreadTable_Last;
    while (cur != end) {
        uint32_t entry = FIELD(uint32_t, cur, 4);
        if (FIELD(uint32_t, entry, 0) == key) {
            if (FIELD(uint32_t, entry, 0x10) == 0) {
                FIELD(uint32_t, entry, 0x10) = tid;
            }
            CALL(Lockable_Leave, 0x5f34a8);
            return;
        }
        cur += 8;
    }
    uint32_t n = CALL(Mem_Alloc, 0x14);
    FIELD(uint32_t, n, 4) = 0;
    FIELD(uint32_t, n, 8) = 0;
    FIELD(uint32_t, n, 0xc) = 0;
    FIELD(uint32_t, n, 0) = key;
    FIELD(uint32_t, n, 0x10) = tid;
    CALL(ThreadTable_PushEntry, 0x5f34c8, n);
    CALL(Lockable_Leave, 0x5f34a8);
}
