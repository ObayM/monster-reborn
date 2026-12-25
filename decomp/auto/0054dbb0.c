#include "../decomp.h"

/* stores the high byte of this at SpareVector_Object and clears the three dwords after it */
GAME_FN(0x54dbb0, THISCALL, void, SpareVector_ConstructGlobal, (void *self)) {
    GAME_VAR(uint8_t, ADDR(SpareVector_Object)) = (uint8_t)((uintptr_t)self >> 24);
    SpareVector_Begin = 0;
    SpareVector_End = 0;
    SpareVector_CapEnd = 0;
}
