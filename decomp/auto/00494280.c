#include "../decomp.h"

/* decrements a global counter under the critical section at 0x5f34a8 */
GAME_FN(0x494280, CDECLCALL, uint32_t, sub_494280, (void)) {
    CALL(CriticalSection_Enter, GAME_VAR(uint8_t, 0x5f34a8) ? (uint8_t *)0x5f34a8 : (uint8_t *)0x5f34a8);
    GAME_VAR(int32_t, 0x5f34d8) = GAME_VAR(int32_t, 0x5f34d8) - 1;
    return CALL(CriticalSection_Leave, (uint8_t *)0x5f34a8);
}
