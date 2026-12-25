#include "../decomp.h"

/* set the value at +0xc of the thread-table entry matching the current thread id */
GAME_FN(0x494350, CDECLCALL, uint32_t, ThreadTable_SetCurrentThreadValue, (uint32_t value)) {
    uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    CALL(CriticalSection_Enter, (uint8_t *)0x5f34a8);
    uint32_t *p = GAME_VAR(uint32_t *, 0x5f34cc);
    uint32_t *end = GAME_VAR(uint32_t *, 0x5f34d0);
    while (p != end) {
        uint8_t *entry = (uint8_t *)p[1];
        if (FIELD(uint32_t, entry, 0x10) == tid) {
            FIELD(uint32_t, entry, 0xc) = value;
            break;
        }
        p += 2;
    }
    return CALL(CriticalSection_Leave, 0x5f34a8);
}
