#include "../decomp.h"

/* leaves the critical section at index in the array at Crt_Locks */
GAME_FN(0x5c64cf, CDECLCALL, uint32_t, Crt_Unlock, (int32_t index)) {
    return WIN32(LeaveCriticalSection, *(uint32_t *)(ADDR(Crt_Locks) + (uint32_t)index * 4));
}
