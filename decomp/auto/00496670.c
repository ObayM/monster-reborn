#include "../decomp.h"

/* enters the critical section located at this+4 */
GAME_FN(0x496670, THISCALL, void, CriticalSection_Enter_496670, (uint8_t *self)) {
    CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), (uint32_t)(self + 4));
}
