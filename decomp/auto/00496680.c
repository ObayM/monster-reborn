#include "../decomp.h"

/* releases the critical section embedded at offset 4 of the object */
GAME_FN(0x496680, THISCALL, uint32_t, CriticalSection_Leave, (uint32_t self)) {
    return WIN32(LeaveCriticalSection, self + 4);
}
