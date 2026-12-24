#include "../decomp.h"

/* leaves the critical section at index in the array at 0x5f0ef0 */
GAME_FN(0x5c64cf, CDECLCALL, uint32_t, LeaveCriticalSectionByIndex_5c64cf, (int32_t index)) {
    return CALL_STD(GAME_VAR(uint32_t, 0x5da1f8), *(uint32_t *)(0x5f0ef0 + (uint32_t)index * 4));
}
