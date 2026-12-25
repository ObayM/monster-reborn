#include "../decomp.h"

/* decrements a global counter under the critical section at ThreadTable_Lock */
GAME_FN(0x494280, CDECLCALL, uint32_t, WinApp_CountDown, (void)) {
    CALL(Lockable_Enter, GAME_VAR(uint8_t, ADDR(ThreadTable_Lock)) ? (uint8_t *)ADDR(ThreadTable_Lock) : (uint8_t *)0x5f34a8);
    GAME_VAR(int32_t, ADDR(WinApp_Count)) = GAME_VAR(int32_t, ADDR(WinApp_Count)) - 1;
    return CALL(Lockable_Leave, (uint8_t *)0x5f34a8);
}
