#include "../decomp.h"

/* look up the current thread's entry in the thread table (under lock) and return its first field, or 0 */
GAME_FN(0x494680, CDECLCALL, uint32_t, ThreadTable_FindCurrent_494680, (void)) {
    uint32_t result = 0;
    CALL(CriticalSection_Enter, 0x5f34a8);
    uint32_t cur = GAME_VAR(uint32_t, 0x5f34cc);
    uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    uint32_t end = GAME_VAR(uint32_t, 0x5f34d0);
    if (cur != end) {
        for (;;) {
            uint32_t entry = FIELD(uint32_t, cur, 4);
            if (FIELD(uint32_t, entry, 0x10) == tid) {
                result = FIELD(uint32_t, FIELD(uint32_t, cur, 4), 0);
                break;
            }
            cur += 8;
            if (cur == end) {
                CALL(CriticalSection_Leave, 0x5f34a8);
                return 0;
            }
        }
    }
    CALL(CriticalSection_Leave, 0x5f34a8);
    return result;
}
