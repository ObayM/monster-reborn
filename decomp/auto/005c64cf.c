#include "../decomp.h"

/* leaves the critical section at index in the array at 0x5f0ef0 */
GAME_FN(0x5c64cf, CDECLCALL, uint32_t, LeaveCriticalSectionByIndex_5c64cf, (int32_t index)) {
    return WIN32(LeaveCriticalSection, *(uint32_t *)(0x5f0ef0 + (uint32_t)index * 4));
}
