#include "../decomp.h"

/* a task is alive while the flag byte at offset 4 is still zero */
GAME_FN(0x4940c0, THISCALL, uint32_t, PumpTasks_IsAlive, (uint8_t *self)) {
    return self[4] == 0;
}
