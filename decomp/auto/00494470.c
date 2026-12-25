#include "../decomp.h"

/* looks up the entry for the current thread id in a locked table and returns its field at +4, or 0 if not found */
GAME_FN(0x494470, CDECLCALL, uint32_t, ThreadTable_FindCurrent_494470, (void)) {
    uint32_t esi = GAME_VAR(uint32_t, 0x5f34cc);
    uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    uint32_t result = 0;
    uint32_t end;
    CALL(CriticalSection_Enter, 0x5f34a8);
    end = GAME_VAR(uint32_t, 0x5f34d0);
    if (esi != end) {
        for (;;) {
            uint32_t entry = FIELD(uint32_t, esi, 4);
            if (FIELD(uint32_t, entry, 0x10) == tid) {
                result = FIELD(uint32_t, FIELD(uint32_t, esi, 4), 4);
                break;
            }
            esi += 8;
            if (esi == end) {
                CALL(CriticalSection_Leave, 0x5f34a8);
                return 0;
            }
        }
    }
    CALL(CriticalSection_Leave, 0x5f34a8);
    return result;
}
