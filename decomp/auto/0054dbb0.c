#include "../decomp.h"

/* stores the high byte of this at 0xa52ed8 and clears the three dwords after it */
GAME_FN(0x54dbb0, THISCALL, void, SpareVector_ConstructGlobal, (void *self)) {
    GAME_VAR(uint8_t, 0xa52ed8) = (uint8_t)((uintptr_t)self >> 24);
    GAME_VAR(uint32_t, 0xa52edc) = 0;
    GAME_VAR(uint32_t, 0xa52ee0) = 0;
    GAME_VAR(uint32_t, 0xa52ee4) = 0;
}
