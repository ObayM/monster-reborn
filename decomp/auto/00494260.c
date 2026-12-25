#include "../decomp.h"

/* enters the global critical section, bumps a counter, then leaves (tail-calls the leave function) */
GAME_FN(0x494260, CDECLCALL, uint32_t, WinApp_CountUp, (void)) {
    CALL(Lockable_Enter, (uint8_t *)0x5f34a8);
    WinApp_Count = WinApp_Count + 1;
    return CALL(Lockable_Leave, (uint8_t *)0x5f34a8);
}
