#include "../decomp.h"

/* resets state at Dialog_NextText with high byte of self and clears following dwords */
GAME_FN(0x5bf510, THISCALL, void, sub_5bf510, (void *self)) {
    GAME_VAR(uint8_t, Dialog_NextText) = (uint8_t)((uintptr_t)self >> 24);
    GAME_VAR(uint32_t, 0xa53764) = 0;
    GAME_VAR(uint32_t, 0xa53768) = 0;
    GAME_VAR(uint32_t, 0xa5376c) = 0;
}
