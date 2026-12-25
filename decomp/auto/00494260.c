#include "../types/win_app.h"

/* enters the global critical section, bumps a counter, then leaves (tail-calls the leave function) */
GAME_FN(0x494260, CDECLCALL, uint32_t, WinApp_CountUp, (void)) {
    Lockable *section = &GAME_VAR(Lockable, ADDR(ThreadTable_Lock));
    CALL(Lockable_Enter, section);
    WinApp_Count++;
    return CALL(Lockable_Leave, section);
}
