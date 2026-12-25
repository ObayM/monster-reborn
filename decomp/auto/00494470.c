#include "../decomp.h"

/* looks up the entry for the current thread id in a locked table and returns its field at +4, or 0 if not found */
GAME_FN(0x494470, CDECLCALL, uint32_t, ThreadTable_GetDisplay, (void)) {
    uint32_t esi = ThreadTable_First;
    uint32_t tid = WIN32(GetCurrentThreadId);
    uint32_t result = 0;
    uint32_t end;
    CALL(Lockable_Enter, 0x5f34a8);
    end = ThreadTable_Last;
    if (esi != end) {
        for (;;) {
            uint32_t entry = FIELD(uint32_t, esi, 4);
            if (FIELD(uint32_t, entry, 0x10) == tid) {
                result = FIELD(uint32_t, FIELD(uint32_t, esi, 4), 4);
                break;
            }
            esi += 8;
            if (esi == end) {
                CALL(Lockable_Leave, 0x5f34a8);
                return 0;
            }
        }
    }
    CALL(Lockable_Leave, 0x5f34a8);
    return result;
}
