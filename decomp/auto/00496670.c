#include "../decomp.h"

/* enters the critical section located at this+4 */
GAME_FN(0x496670, THISCALL, uint32_t, CriticalSection_Enter, (uint8_t *self)) {
    return WIN32(EnterCriticalSection, (uint32_t)(self + 4));
}
