#include "../decomp.h"

/* clears the owner field of entries in the global list that belong to the current thread and match the given value */
GAME_FN(0x494410, CDECLCALL, uint32_t, ThreadTable_ClearDisplay, (uint32_t key)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, 0x5f34a8);
    uint32_t cur = ThreadTable_First;
    if (cur != ThreadTable_Last) {
        do {
            uint32_t obj = FIELD(uint32_t, cur, 4);
            if (FIELD(uint32_t, obj, 0x10) == tid && FIELD(uint32_t, obj, 4) == key) {
                FIELD(uint32_t, obj, 4) = 0;
            }
            cur += 8;
        } while (cur != ThreadTable_Last);
    }
    return CALL(Lockable_Leave, 0x5f34a8);
}
