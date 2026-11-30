#include "../decomp.h"

/* Resets state at 0x5f3300..0x5f330c, storing the high byte of this */
GAME_FN(0x45cf10, THISCALL, void, sub_45cf10, (void *self)) {
    GAME_VAR(uint8_t, 0x5f3300) = (uint8_t)((uintptr_t)self >> 24);
    GAME_VAR(uint32_t, 0x5f3304) = 0;
    GAME_VAR(uint32_t, 0x5f3308) = 0;
    GAME_VAR(uint32_t, 0x5f330c) = 0;
}
