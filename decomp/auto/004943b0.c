#include "../decomp.h"

/* sets field at +4 of the per-thread record matching the current thread id, under a lock */
GAME_FN(0x4943b0, CDECLCALL, void, ThreadRecord_SetField, (uint32_t value)) {
    uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    CALL(CriticalSection_Enter, 0x5f34a8);
    uint32_t cur = GAME_VAR(uint32_t, 0x5f34cc);
    uint32_t end = GAME_VAR(uint32_t, 0x5f34d0);
    if (cur != end) {
        for (;;) {
            uint32_t rec = FIELD(uint32_t, cur, 4);
            if (FIELD(uint32_t, rec, 0x10) == tid) {
                FIELD(uint32_t, FIELD(uint32_t, cur, 4), 4) = value;
                break;
            }
            cur += 8;
            if (cur == end) {
                CALL(CriticalSection_Leave, 0x5f34a8);
                return;
            }
        }
    }
    CALL(CriticalSection_Leave, 0x5f34a8);
}
