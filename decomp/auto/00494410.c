#include "../decomp.h"

/* clears the owner field of entries in the global list that belong to the current thread and match the given value */
GAME_FN(0x494410, CDECLCALL, uint32_t, ClearThreadEntries_494410, (uint32_t key)) {
    uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    CALL(CriticalSection_Enter, 0x5f34a8);
    uint32_t cur = GAME_VAR(uint32_t, 0x5f34cc);
    if (cur != GAME_VAR(uint32_t, 0x5f34d0)) {
        do {
            uint32_t obj = FIELD(uint32_t, cur, 4);
            if (FIELD(uint32_t, obj, 0x10) == tid && FIELD(uint32_t, obj, 4) == key) {
                FIELD(uint32_t, obj, 4) = 0;
            }
            cur += 8;
        } while (cur != GAME_VAR(uint32_t, 0x5f34d0));
    }
    return CALL(CriticalSection_Leave, 0x5f34a8);
}
