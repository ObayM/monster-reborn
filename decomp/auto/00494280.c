#include "../decomp.h"

/* decrements a global counter under the critical section at ThreadTable_Lock */
GAME_FN(0x494280, CDECLCALL, uint32_t, WinApp_CountDown, (void)) {
    CALL(Lockable_Enter, (uint8_t *)&ThreadTable_Lock);
    WinApp_Count = WinApp_Count - 1;
    return CALL(Lockable_Leave, (uint8_t *)&ThreadTable_Lock);
}
