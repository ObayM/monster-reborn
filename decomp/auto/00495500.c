#include "../decomp.h"

/* one-time init guard: sets bit 0 of a flag and tail-calls the initializer at 0x496650 */
GAME_FN(0x495500, THISCALL, void, InitOnce_495500, (void *self)) {
    uint8_t flag = GAME_VAR(uint8_t, 0x5f34f0);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f34f0) = (uint8_t)(flag | 1);
        CALL_THIS(0x496650, (void *)0x5f34f8);
    }
}
