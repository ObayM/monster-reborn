#include "../decomp.h"

/* one-time initializer: sets bit 0 of the flag byte and, the first time, tail-calls SharedRef_Dtor_54daa0 with this=0xa52ea0 */
GAME_FN(0x54d740, THISCALL, uint8_t, InitOnce_54d740, (void *self)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa52e98);
    if ((cl & 1) != 0) {
        return 1;
    }
    GAME_VAR(uint8_t, 0xa52e98) = cl | 1;
    return (uint8_t)CALL(SharedRef_Dtor_54daa0, (void *)0xa52ea0);
}
