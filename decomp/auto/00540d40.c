#include "../decomp.h"

/* Stores the high byte of self to 0x5f6db0 and clears the following three dwords */
GAME_FN(0x540d40, THISCALL, void, sub_540d40, (void *self)) {
    GAME_VAR(uint8_t, 0x5f6db0) = (uint8_t)((uintptr_t)self >> 24);
    GAME_VAR(uint32_t, 0x5f6db4) = 0;
    GAME_VAR(uint32_t, 0x5f6db8) = 0;
    GAME_VAR(uint32_t, 0x5f6dbc) = 0;
}
