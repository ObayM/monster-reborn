#include "../decomp.h"

/* Resets global state at 0xa3ee10, storing the high byte of this */
GAME_FN(0x548090, THISCALL, void, sub_548090, (void *self)) {
    GAME_VAR(uint8_t, 0xa3ee10) = (uint8_t)((uintptr_t)self >> 24);
    GAME_VAR(uint32_t, 0xa3ee14) = 0;
    GAME_VAR(uint32_t, 0xa3ee18) = 0;
    GAME_VAR(uint32_t, 0xa3ee1c) = 0;
}
