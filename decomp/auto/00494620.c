#include "../decomp.h"

/* look up the entry in the global thread table matching the current thread id; returns its field 0x8 or 0 */
GAME_FN(0x494620, CDECLCALL, uint32_t, ThreadTable_FindCurrent_494620, (void)) {
    uint32_t esi = GAME_VAR(uint32_t, 0x5f34cc);
    uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    uint32_t result = 0;
    CALL(CriticalSection_Enter, (uint8_t *)0x5f34a8);
    uint32_t end = GAME_VAR(uint32_t, 0x5f34d0);
    if (esi != end) {
        for (;;) {
            uint32_t entry = FIELD(uint32_t, esi, 4);
            if (FIELD(uint32_t, entry, 0x10) == tid) {
                result = FIELD(uint32_t, FIELD(uint32_t, esi, 4), 8);
                break;
            }
            esi += 8;
            if (esi == end) {
                break;
            }
        }
    }
    CALL(CriticalSection_Leave, 0x5f34a8);
    return result;
}
