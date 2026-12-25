#include "../decomp.h"

/* returns true when the flag byte at offset 4 is zero */
GAME_FN(0x4940c0, THISCALL, uint32_t, PumpTasks_IsAlive, (uint8_t *self)) {
    return (uint32_t)(self[4] == 0);
}
