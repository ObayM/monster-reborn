#include "../decomp.h"

/* records the current thread id for an object keyed by param in a registry list, creating the entry if it is missing */
GAME_FN(0x4942c0, CDECLCALL, void, sub_4942c0, (uint32_t key)) {
    uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    CALL(CriticalSection_Enter, 0x5f34a8);
    uint32_t cur = GAME_VAR(uint32_t, 0x5f34cc);
    uint32_t end = GAME_VAR(uint32_t, 0x5f34d0);
    while (cur != end) {
        uint32_t entry = FIELD(uint32_t, cur, 4);
        if (FIELD(uint32_t, entry, 0) == key) {
            if (FIELD(uint32_t, entry, 0x10) == 0) {
                FIELD(uint32_t, entry, 0x10) = tid;
            }
            CALL(CriticalSection_Leave, 0x5f34a8);
            return;
        }
        cur += 8;
    }
    uint32_t n = CALL(new_54a1d0, 0x14);
    FIELD(uint32_t, n, 4) = 0;
    FIELD(uint32_t, n, 8) = 0;
    FIELD(uint32_t, n, 0xc) = 0;
    FIELD(uint32_t, n, 0) = key;
    FIELD(uint32_t, n, 0x10) = tid;
    CALL(sub_4947a0, 0x5f34c8, n);
    CALL(CriticalSection_Leave, 0x5f34a8);
}
