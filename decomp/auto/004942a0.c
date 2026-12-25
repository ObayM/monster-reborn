#include "../decomp.h"

/* returns a global value read under the critical section at 0x5f34a8 */
GAME_FN(0x4942a0, CDECLCALL, uint32_t, sub_4942a0, (void)) {
    uint32_t v;
    CALL(CriticalSection_Enter, 0x5f34a8);
    v = GAME_VAR(uint32_t, 0x5f34d8);
    CALL(CriticalSection_Leave, 0x5f34a8);
    return v;
}
