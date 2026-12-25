#include "../decomp.h"

/* initializes global buffer at 0xa52ed8 with high byte of this and zeros remaining dwords */
GAME_FN(0x54dbb0, THISCALL, void, SpareVector_ConstructGlobal, (void *self)) {
    GAME_VAR(uint8_t, 0xa52ed8) = (uint8_t)((uintptr_t)self >> 24);
    GAME_VAR(uint32_t, 0xa52edc) = 0;
    GAME_VAR(uint32_t, 0xa52ee0) = 0;
    GAME_VAR(uint32_t, 0xa52ee4) = 0;
}
