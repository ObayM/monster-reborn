#include "../decomp.h"

/* releases the critical section embedded at offset 4 of the object */
GAME_FN(0x496680, THISCALL, void, CriticalSection_Leave_496680, (uint32_t self)) {
    CALL_STD(GAME_VAR(uint32_t, 0x5da1f8), self + 4);
}
