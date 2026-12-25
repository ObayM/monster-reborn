#include "../decomp.h"

/* returns a global value read under the critical section at ThreadTable_Lock */
GAME_FN(0x4942a0, CDECLCALL, uint32_t, WinApp_GetCount, (void)) {
    uint32_t count;
    CALL(Lockable_Enter, ThreadTable_Lock);
    count = WinApp_Count;
    CALL(Lockable_Leave, ThreadTable_Lock);
    return count;
}
