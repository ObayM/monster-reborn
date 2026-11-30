#include "../decomp.h"

/* enters the global critical section, bumps a counter, then leaves (tail-calls the leave function) */
GAME_FN(0x494260, CDECLCALL, uint32_t, CriticalSection_IncCounter_494260, (void)) {
    CALL_THIS(0x496670, (uint8_t *)0x5f34a8);
    GAME_VAR(uint32_t, 0x5f34d8) = GAME_VAR(uint32_t, 0x5f34d8) + 1;
    return CALL_THIS(0x496680, (uint8_t *)0x5f34a8);
}
