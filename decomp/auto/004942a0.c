#include "../decomp.h"

/* returns a global value read under the critical section at ThreadTable_Lock */
GAME_FN(0x4942a0, CDECLCALL, uint32_t, WinApp_GetCount, (void)) {
    uint32_t v;
    CALL(Lockable_Enter, 0x5f34a8);
    v = WinApp_Count;
    CALL(Lockable_Leave, 0x5f34a8);
    return v;
}
